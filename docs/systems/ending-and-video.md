# Ending sequence, credits, and MDEC video streaming

`GTEND.EXE` reads `GtosSpuState` from SPU RAM (`0x2000`) on startup and exits straight back to `GTOS.EXE` if the ending trigger byte at `+0x6BF4` is zero. When triggered, it drives an interlaced `640×480` credits roll timed off Root Counter 2 alongside a custom GTE `LZCS`/`LZCR` MDEC movie stream arbitrated against CD sector interrupts, then hands control back to `GTOS.EXE`.

## Entry guard and return handoff

`main()` (`src/GTEND/ending/main.c`) initializes callbacks, CD-ROM, the SGI IDO C 7.1 sound driver core (`sound_init`, omitting `"SEQG"`), controllers (`pad_init`), GPU (`ResetGraph(3)`), and GTE (`InitGeom`), installs `sound_update` on the VSync chain, and reads `GtosSpuState` from SPU RAM `[0x2000, 0xD3BF]` inclusive via `gtosInit` (zeroing the block and reinstating regional magic on invalid magic or EDC):

```timing
v1
title "GTEND startup paths selected by GtosSpuState[+0x6BF4] after gtosInit()"
unit=stage
lane "Cold start (state[+0x6BF4] == 0)"
lane "Triggered ending (state[+0x6BF4] != 0)"
span "Cold start (state[+0x6BF4] == 0)" range=0..1 label="gtosInit() SpuRead" fill=light
span "Cold start (state[+0x6BF4] == 0)" range=1..2 label="Skip SYSTEM.DAT -> exec_gtos()" fill=solid
span "Triggered ending (state[+0x6BF4] != 0)" range=0..1 label="gtosInit() SpuRead" fill=light
span "Triggered ending (state[+0x6BF4] != 0)" range=1..2 label="Load SYSTEM.DAT, locate STREAM/MUSIC, load INST" fill=white
span "Triggered ending (state[+0x6BF4] != 0)" range=2..5 label="ending_run(): MDEC movie + RCnt2 credits roll" fill=solid
span "Triggered ending (state[+0x6BF4] != 0)" range=5..6 label="exec_gtos() -> GTOS.EXE" fill=hatch
```

When exiting (`exec_gtos` in `src/GTEND/ending/exec_gtos.c`, `gtos_state_save` in `src/GTEND/ending/gtos_state_save.c`, and `psx_exe_launch` in `src/common/cd/exec_image.c`), `GTEND` resets the CRT heap (`heap_init`), loads `"gtos.exe"` with `cd_file_load_retry`, adds elapsed playtime (`g_gtend_session_vsync_ticks / 50` in Europe, `/ 60` in Japan and North America) to record offset `+0x40` (`state->data[0x3C]`), stamps `GTOS_STATE_MAGIC`, recomputes the 32-bit EDC over `[0, offsetof(checksum))`, zeroes all 24 hardware SPU voice volumes, and DMAs `0xB3C0` bytes back to SPU RAM `0x2000`. It then tears down pads, `sound_quit`, VSync hooks, and `StopCallback`, enters a critical section, flushes caches, copies 256 bytes starting at `exec_image` onto the stack, copies the staged `GTOS.EXE` body onto `head.exec.t_addr`, and invokes BIOS `A(0x43)` (`Exec`) with `k_gtend_exec_stack_addr`.

## Interlaced frame loop and Root Counter 2 draw scheduling

`ending_run` (`src/GTEND/ending/ending.c`) sets up a 32-entry ordering table (`g_gtend_ot_buffer`), double-buffered 16 KiB primitive pools (`g_gtend_gpu_packet_pool`), and `640×480` interlaced output through `disp_set_mode` (`src/GTEND/graphics/disp_init.c`): mode 13 (`0x08 | 5`, NTSC) in Japan, mode 14 (`0x08 | 6`, NTSC, shifted +1 by the Western `640×256` table entry) in North America, and mode 46 (`0x20 | 0x08 | 6`, PAL `SetVideoMode(1)` with `screen.y = 24`) in Europe.

`frame_loop_run` ticks `ending_update`, `ending_is_done`, and `ending_draw` at half vertical refresh (30 Hz NTSC / 25 Hz PAL, waiting `while (g_gtend_frame_vblank_count < 2)`). Before entering the loop, it spins on `GPUSTAT` (`0x1F801814`) bit 31 to lock onto one interlace field parity: Japan locks on `0 -> 1`, while North America and Europe invert the wait to lock on `1 -> 0`. On each VBlank, `frame_loop_vsync_handler` arms Root Counter 2 only when `s_gtend_draw_timer_pending != 0`, decrementing the counter and calling `draw_timer_start`. (`0xF2000002` passed to `SetRCnt`/`ResetRCnt`/`StartRCnt` is Sony's SDK counter specifier `RCntCNT2` at sysclk/8, not the hardware register base `0x1F801120`.) Target counts are `0x1838` (6,200 ticks, ~1.46 ms) in Japan and North America and `0x4E20` (20,000 ticks, ~4.72 ms) in Europe, firing `draw_timer_handler` -> `disp_draw_ot(1)` after vertical blanking.

## Pipelined CD-to-MDEC movie ring and deferred-sector protocol

```timing
v1
title "GTEND deferred-sector CD / MDEC arbitration across a 16-column macroblock decode"
unit=stage
lane "CD-ROM IRQ (movie_cd_ready_hook)"
lane "MDEC DMA (DecDCToutCallback)"
lane "VRAM Upload (LoadImage)"
span "MDEC DMA (DecDCToutCallback)" range=0..2 label="Slice 15 decode (state=0)" fill=light
event "CD-ROM IRQ (movie_cd_ready_hook)" at=1 label="CdlDataReady: state==0 -> flags|=8 (defer)" fill=solid
span "VRAM Upload (LoadImage)" range=2..3 label="Upload col 15 (0x1400 B)" fill=white
span "CD-ROM IRQ (movie_cd_ready_hook)" range=2..3 label="mdec_slice_next() drains held sector" fill=hatch
span "MDEC DMA (DecDCToutCallback)" range=3..5 label="Slice 14 decode (state=0)" fill=light
span "VRAM Upload (LoadImage)" range=5..6 label="Upload col 14 (0x1400 B)" fill=white
```

The movie pipeline works across four distinct buffer sizes: a CD Form 1 video chunk (2,016 B), a completed ring frame (up to 15 chunks = 30,240 B), a decoded MDEC run-level buffer (128 KiB), and a 16-pixel output column slice (`0x1400` = 5,120 B).

Before calling `ending_movie_init` and `ending_movie_open(9)` (`src/GTEND/ending/ending_movie.c`, `stream_dat_select_movie` in `src/GTEND/ending/credits_layout_build.c`), `ending_run` allocates three regions from the CRT heap: four 30,240-byte CD frame slots (`g_gtend_movie_ring_bufs[0..3]`), two alternating 128 KiB MDEC run-level buffers (`g_gtend_movie_rl_buf`, `0x40000` bytes total, alternated per frame in `movie_decode_frame_gtend` in `src/GTEND/movie/movie.c`), and an 80 KiB (`0x14000` B) 16-slice VRAM upload staging area (`g_gtend_movie_slice_buf`). Unlike `GTOS`'s 2-slice ping-pong decoder (`src/GTOS/graphics/movie_ring.c`, which calls `DrawSync(0)` in 16-bit mode), `GTEND`'s `movie_decode_start` (`src/GTEND/movie/movie_decode.c`) and `mdec_slice_next` (`src/GTEND/movie/mdec_slice_stop.c`) step backward across dedicated `0x1400`-byte column slots (`(left - 1) * 0x1400 + g_gtend_movie_slice_buf`) so `LoadImage` uploads each finished 16-pixel column while MDEC decodes the next.

Video chunks arrive in Mode 2 Form 1 sectors (submode `0x48`, interleaved with Form 2 XA audio sectors). `movie_ring_read_sector` (`src/GTEND/movie/movie_ring.c`, `MovieRing` in `include/movie/movie_ring.h`) pulls 10 words (8-byte XA subheader plus 32-byte `StrHdr`, validating `0x0160` and `0x5349` `"IS"`, `chunk`, `total_chunks`, `frame`, and `end_frame & 0x3FFFFFFF`), then pulls 504 words (2,016 B) of custom MDEC frame data. On ring overflow or sequence mismatch, the ring sets `MOVIE_RING_SKIP` (2) to drop sectors until the next `chunk == 0`; once `frame >= end_frame`, it sets `MOVIE_RING_END` (4).

To prevent CD sector reads from colliding with active MDEC DMA, `movie_cd_ready_hook` (`src/GTEND/movie/movie.c`) checks `MdecSlice.state` (`rec + 0x24`, `include/movie/mdec_slice.h`) on every `CdlDataReady` interrupt. When MDEC is idle (`state != 0`), it pulls the sector immediately via `movie_ring_read_sector`; when MDEC is busy (`state == 0`), it sets bit 3 (`flags |= 8`) and returns. When `DecDCToutCallback` invokes `mdec_slice_next`, the slice callback uploads the completed column with `LoadImage`, tests `if (*stream & 8)`, clears bit 3, and drains the deferred sector between slices.

`movie_set_sectors` configures double-speed CD-XA streaming (`xa_set_cd_mode(0x80)`, `xa_set_filter(1, 7)`, `xa_set_loop(0)`, sector range from `STREAM.DAT` entry 9). `cd_ready_callback` (`src/GTEND/audio/xa_callbacks.c`) calls `movie_cd_ready_hook` on every `CdlDataReady` sector and `xa_check_end` on non-hooked sectors (`(buf[1] & 0x80) == 0`) to pause at the end sector, while `movie_poll_status` gates decoding on both XA status (`cd_check_xa_status(0)`) and ring/MDEC readiness. After a 15-tick startup countdown (`g_gtend_movie_play[1] = 0xF`) and 2-tick display prime (`g_gtend_movie_show_delay = 2`), `ending_movie_update` alternates decoding into right-hand VRAM `(640, 0)` (`tpage = 0x0A`) and `(640, 256)` (`tpage = 0x1A`) (`k_gtend_movie_vram_coords` in `src/GTEND/ending/gtend_data_0.c`), and `ending_draw` composites the ready frame as a 15-bit textured quad (`tpage | 0x320`), fading in over 16 frames (`frame * 8`) and out over the final 64 scroll pixels (`level * 2`) or during `CREDITS_FADE`.

## GTE-accelerated MDEC bitstream decoder

`mdec_decode_bitstream` unpacks custom video frames into PlayStation MDEC run-level words using GTE `LZCS` and `LZCR` (`mtc2 $30`, `mfc2 $31`) instead of software bit-scan loops:

1. Copies the 2-word MDEC header (`out[0..1]`), computes `blocks = ((w + 15) >> 4) * ((h + 15) >> 4) * 6`, and reserves `blocks * 2` bytes on the stack via `__builtin_alloca`.
2. Decompresses the planar DC coefficient stream via `gtzip_decompress` (`src/common/cd/gtzip_decompress.c`) into `blocks` high bytes followed by `blocks` low bytes, interleaving `(*dc_hi++ << 8) | *dc_lo++` at the start of each 8×8 block.
3. Decodes AC coefficients from a 32-bit bit buffer: a leading `1` (`(int)buf < 0`) emits `0xFE00` end-of-block (2 bits) when the top 3 bits are `< 6`, `+1` (`0x0001`, 3 bits) on 6, or `-1` (`0x03FF`, 3 bits) on 7. A leading `0` passes through GTE `LZCS`/`LZCR` to obtain `lz`: `lz == 5` reads a raw 16-bit escaped RLE word after 6 prefix bits; `(buf >> 23) == 0` consumes 9 zero bits into the extended table; otherwise it indexes 64-word-per-`lz` table `k_gtend_mdec_vlc_table` with a `-0x100` bias (`val >> 26` gives bit length, low 16 bits give the MDEC word).
4. Pads remaining output up to `out[0] << 2` bytes with `0xFE00`.

## Staff credits layout, scroll timing, and regional pacing

`credits_layout_build`, `credits_reset`, `credits_draw_text`, and `credits_roll` advance the three-phase (`CREDITS_SCROLL` -> `CREDITS_HOLD` -> `CREDITS_FADE`) roll at 2 pixels per ending tick (`credits_scroll += 2`), drawing black backing rectangles (`add_flat_rect`) and color-coded text lines (pressing Start in `ending_update` jumps straight to `CREDITS_FADE`). Because Western builds added 26 credit entries (296 vs 270) and Europe runs at 25 Hz instead of 30 Hz, vertical spacing, hold length, fade threshold, and exit pause differ across all three regions:

| Parameter | Japan (30 Hz ticks) | North America (30 Hz ticks) | Europe (25 Hz PAL ticks) |
| --- | ---: | ---: | ---: |
| Source credit items (`g_gtend_credits_source_count`) | 270 | 296 | 296 |
| Spacer height (`type == 8`) | 104 px | 82 px | 62 px |
| Title / section top gap (`type == 0` / `type == 1`) | 500 / 104 px | 240 / 76 px | 210 / 58 px |
| Font 2 line box height (`h`) | 19 px | 20 px | 20 px |
| Post-roll hold (`credits_hold`) | `0x96` (150 ticks = 5.0 s) | `0x5A` (90 ticks = 3.0 s) | `0x4B` (75 ticks = 3.0 s) |
| Fade-out threshold (`credits_fade`, +3/tick) | 300 (100 ticks = 3.33 s) | 300 (100 ticks = 3.33 s) | 250 (84 ticks = 3.36 s) |
| Post-movie exit pause (`wait_one_second`, `src/GTEND/ending/ending.c`) | `0x3C` (60 VBlanks) | `0x3C` (60 VBlanks) | `0x32` (50 VBlanks) |
| Root Counter 2 draw delay (`src/GTEND/ending/ending.c`) | `0x1838` (6,200 ticks) | `0x1838` (6,200 ticks) | `0x4E20` (20,000 ticks) |

## Regional library split in `GTEND`

Japanese `GTEND.EXE` is the only executable among all fifteen that links Sony's 3.7 Unix `LIBGPU` (`sys.c` v1.129 with a 64-entry command queue, `src/lib/gpu/sys_37.c`) instead of the custom 4-entry `LIBGPU:SYS` linked by North American and European `GTEND.EXE` and all twelve other executables ([../findings.md](../findings.md#custom-4-entry-libgpusys-queue-and-split-gtend-library-version)). All three `GTEND` builds also link a 16-byte `LIBSND:VM_VIB` stub (`src/lib/snd/vm/vm_vib.c`).

Proof: `src/GTEND/ending/main.c`, `src/GTEND/ending/exec_gtos.c`, `src/GTEND/ending/gtos_state_save.c`, `src/GTEND/ending/ending.c`, `src/GTEND/ending/credits_layout_build.c`, `src/GTEND/movie/movie.c`, `src/GTEND/movie/movie_ring.c`, `src/GTEND/movie/movie_decode.c`, `src/GTEND/movie/mdec_slice_stop.c`, `src/GTEND/movie/mdec_decode_bitstream.c`, `src/lib/gpu/sys_37.c`.
