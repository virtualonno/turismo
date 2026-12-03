# Disc I/O, Archives, and Streaming

**Question answered:** How does Gran Turismo locate files on the PlayStation CD-ROM without blocking in `CdSearchFile`, unpack `@(#)GT-ARC` archives (including Western nested `MENU_IMG.ARC`), and stream CD-XA music and `STREAM.DAT` movies?  
**Inputs:** ISO 9660 volume sectors, `SYSTEM.DAT` (`@(#)GTENV`) environment strings, and `@(#)GT-ARC` / XA sector headers.  
**Observable result:** Loaded RAM buffers, on-the-fly LZSS-decompressed assets, CD-XA playback, and framed MDEC movie chunks.

## Asynchronous ISO 9660 Directory Lookup (`src/GTMENU/cd_dir_read.c`)

Rather than blocking in BIOS/`LIBCD` search calls, Gran Turismo walks ISO 9660 sectors inside its CD ready callback (`cd_dir_begin_read` -> `cd_dir_sector_cb` in `src/GTMENU/cd_dir_read.c`, `src/GTMENU/cd_directory.h`):

1. **`CD_DIR_SCAN_VOLUME`:** Starts reading at ISO 9660 sector `16` (`ISO_FIRST_VOLUME_SECTOR`), validating the `"CD001"` signature on each `CdVolumeDescriptor`. Stops on `ISO_VOLUME_TERMINATOR` (`255`) and, upon finding `ISO_VOLUME_PRIMARY` (`1`), extracts the root directory extent LBA (`p->root.lba`) and transitions to `CD_DIR_WALK_PATH`.
2. **`CD_DIR_WALK_PATH`:** Splits the requested path on `'/'`, scans the loaded directory sector for each component via `cd_dir_find_entry`, and advances `g_gtmenu_cd_cur_sector_lba` to the matched extent's LBA until the path terminates.
3. **Sector Verification & Retry (`src/GTMENU/cd_read_async.c`, `cd_seek_current_sector.c`, `cd_pause_stream.c`):** On every arriving data sector (`cd_read_ready_cb_gtmenu`), the CD driver reads the first 3 words (`CdGetSector(buf, 3)`) to verify `CdPosToInt(buf) == g_gtmenu_cd_cur_sector_lba`. Any sector mismatch sets error code `3` and calls `cd_stop_for_retry()` (`src/GTMENU/cd_seek_current_sector.c`, pausing and re-seeking `g_gtmenu_cd_cur_sector_lba`). On `CdlDiskError` (`5`), `cd_handle_error_boot` (`src/GTMENU/cd_pause_stream.c`, `src/BOOT/cd_set_idle.c`) checks `CdlStatShellOpen` (`0x10`) to trigger `cd_on_lid_open()` / `cd_reset_disc_state()` (error `4`) versus transient read error (`2`).

## Executable Preloading and `PSLZ` Chain-Loading

- **Overlapped Boot Preload (`src/BOOT/cd_load_start.c`, `cd_load_poll.c`):** `BOOT` initiates an asynchronous `LIBCD` transfer of `"gtos.exe"` directly into free main RAM above `end` while decompressing and displaying its embedded `@(#)GT-ZIP` splash screens (`src/common/gtzip_unpack.c` / `include/common_gtzip_unpack.inl`), spinning on the completion barrier only before saving `GtosSpuState` to SPU RAM and jumping to the stack `Exec` trampoline.
- **Runtime Chain-Loading (`cd_load_file_retry`):** `GTOS` (`src/GTOS/exec_program.c`), `GTMENU` (`src/GTMENU/main.c`, `gtmenu_exit_to_exe_west.c`), `GTMAIN` (`src/GTMAIN/gtmain_exec_next.c`), and `GTEND` (`src/GTEND/exec_gtos.c`) load the next `PSLZ`-packed executable via `cd_load_file_retry`, save `GtosSpuState`, tear down `LIBCARD`/`LIBPAD`/sound/VSync callbacks, and invoke the BIOS `Exec` trampoline; the loaded executable's 92-word `PSLZ` stub then unpacks itself backward in place to `0x80010000` (see [../formats.md](../formats.md)).

## `SYSTEM.DAT` (`@(#)GTENV`) Path Indirection

`GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` load `"system.dat"` into a 16 KiB buffer (`g_system_dat_buf`) via `load_system_dat` / `system_dat_load` (`src/GTMENU/load_system_dat.c`, `src/GTMAIN/load_system_dat.c`, `src/GTEND/system_dat_load.c`), fixing up the 12 internal `SystemDat` pointers (`course_codes` through `env_strings`; [../formats.md](../formats.md#system-environment-file-systemdat--gtenv)) in place. Not every program invocation loads `SYSTEM.DAT`: `GTEND` returns immediately to `GTOS` before reading `"system.dat"` whenever `GtosSpuState[0x6BF4] == 0` (including on a cold/invalid handoff). When loaded, asset loaders query disc filenames dynamically through `crt_getenv` (`src/GTMAIN/crt_getenv.c`) and `crt_getenv_csv_field` (`crt_getenv_csv_field.c`) against `env_strings` — including `"car.file"`, `"arcade.car"`, `"course.file"`, `"sky.file"`, `"pitmenu.file"`, `"arcade2.file"`, `"sound"`, `"music.file"`, `"menu.cursor"`, and `"menu.shortcut"`.

## Universal `@(#)GT-ARC` Archive & Streaming LZSS Layer

`CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `ARCADE.DAT`, and `ARCADE2.DAT` share Polyphony's `@(#)GT-ARC` archive reader (`cd_open_archive_header` in `src/GTMENU/cd_open_archive_header.c`, `cd_load_archive_entry` in `src/GTMENU/cd_load_archive_entry.c`):

- **Header Discovery:** `cd_open_archive_header` reads the first 2,048-byte sector at the archive's base LBA, computes `size = *(short *)(sector + 14) * 12 + 16`, allocates and copies the full directory table, and streams any overflow sectors beyond 2 KiB.
- **Raw vs Compressed Member Dispatch (`src/GTMENU/cd_load_archive_entry.c:30-46`):** `cd_load_archive_entry` inspects `header->flags & ARCHIVE_COMPRESSED` (`0x8000`):
  - **Bit 15 clear (raw member):** Uses the sector-aligned offset `base_sector + (entry.offset / 2048)` and output length `size` via `cd_read_sectors_sync`.
  - **Bit 15 set (compressed member):** Uses the byte offset `(base_sector * 2048) + entry.offset` together with **both** stored `comp_size` and output `size`, streaming through `cd_read_lz_stream` (`src/GTMENU/cd_read_lz_stream.c`, matching `src/GTEND/cd_lzss_decompress.c`) across a **32 KiB stack ring buffer (`unsigned char ring[16][2048]`, 16 sectors of compressed input)** while already-written destination bytes supply LZ77 match history.
- **Producer Pause & Consumer Restart (`src/GTMENU/cd_read_sectors_sync.c`):**
  - **Who pauses the producer:** Inside the CD interrupt callback (`cd_lz_sector_cb`), when buffered sectors reach `16` (`ring` full), the callback pauses the CD stream so arriving sectors cannot overwrite unread ring slots.
  - **Who restarts the producer:** On the consumer side, `cd_lz_wait_sector` blocks until a sector is ready. In **Japan**, if the stream has stopped with zero queued sectors (`g_gtmenu_cd_ring_buffered_count == 0`), `cd_lz_wait_sector` aborts with `-1`. In **North America and Europe**, `cd_lz_wait_sector` loops, returning `-1` only on lid-open (`g_gtmenu_cd_status_code_west == 4`) and otherwise re-installing `cd_lz_sector_cb` and restarting CD streaming at `g_gtmenu_cd_cur_sector_lba` via `cd_read_start_sector`.

## Per-Archive Streaming Patterns and Worked Nested Lookup

- **`CAR.DAT` (`load_car_slots`, `src/GTMENU/load_car_slots.c`):** Deduplicates the active car list, **insertion-sorts distinct car IDs in ascending LBA order** to avoid backward CD seeks, and loads each car as an adjacent pair of archive entries: `2 * (id + car_file_base)` (texture image at `+0x60` uploaded to VRAM + per-color 512-byte CLUTs at `+0x8060`) followed by `2 * (id + car_file_base) + 1` (3D mesh). `car_file_set_base` (`src/GTMENU/car_file_set_base.c`) switches `car_file_base` between `0` (stock bodies) and `car_count` (Racing Modification bodies).
- **`CARCADE.DAT` (`src/GTOS/carcade.h`, `carcade_read_maker_step.c`):** Opened in `GTOS` Arcade Mode car selection; streams manufacturer car slots asynchronously per VBlank (`carcade_poll_player_load`, `carcade_abort_read`) so scrolling stays responsive.
- **`COURSE.DAT` (`src/GTMAIN/course_data.h`, `course_data.c`):** Loaded in `GTMAIN` and fixed up in place by `course_set_pointers`, resolving `nodes` (`TrackNodes`), `models` (`ModelTable`), meshes, and `camera_events` (`CameraEventList`).
- **Two Separate Catalogs in `MENU_RAW.ARC` and `MENU_IMG.ARC` (`src/GTMENU/init_menu_resource_archive.c`, `load_menu_resource_by_name.c`, `menu_img_open.c`, `menu_img_load.c`):**
  1. **HTML pages:** `init_menu_resource_archive` reads `MENU_RAW.ARC` directory `+0x10` (entry 0, newline list of `1,045` JP / `1,043` US & EU page names) to index `+0x4C` (entry 5, the **compressed** binary HTML page archive inside `MENU_RAW.ARC`). `LOADSAVE.HTM` resolves here, never in `MENU_IMG.ARC`.
  2. **Images/resources:** `menu_img_open` reads `MENU_RAW.ARC` directory `+0x1C` (entry 1, newline image/resource list beginning with `gt.ins`) to index `MENU_IMG.ARC` on disc.
     - **Japan (`25.07 MB`):** Flat `@(#)GT-ARC` (`flags = 0x8001`, `1,148` members).
     - **North America & Europe (`121.24 MB`):** Two-level nested `@(#)GT-ARC` (`flags = 0x0001`, **`6` inner `@(#)GT-ARC` archives** of `1,043` members each: index `0` for US, indices `1..5` for EU languages).
     - **Worked numerical lookup (US `MENU_IMG.ARC`):** Outer entry `1` carries byte offset **`19,894,272`** (`0x012F9000`); `menu_img_open` computes `(offset >> 11) + base_lba = 9,714 + base_lba` and reads the inner `@(#)GT-ARC` header from that sector (US gameplay normally passes `index = 0`, whereas Europe selects `1..5`).

## CD-XA Music Streaming (`MUSIC.DAT`)

Interleaved CD-XA Form 2 audio tracks (`struct XaTrack { int offset; int sectors; }` in `include/xa_track.h`, relative to `MUSIC.DAT`'s base LBA; submode `0x64`, `2,324` B user data per Mode 2 Form 2 sector) run on an asynchronous interrupt-driven state machine (`src/GTMAIN/xa_stream.h`, `xa_sync.c`, `xa_set_cd_callbacks.c`, `xa_check_end.c`, `xa_disc_error.c`; mirrored in `src/GTOS/xa_stream_set_mode.c`..`xa_stream_finish.c`):

1. **Startup Sequence (`xa_sync_callback`, `src/GTMAIN/xa_sync.c`):** Chains non-blocking `CdControlF` commands across `CdlComplete` interrupts:
   `xa_send_filter` (`CdlSetfilter` with file `g_gtmain_xa_filter_file` and channel `g_gtmain_xa_filter_channel`, `XA_WAIT_FILTER`) -> `CdlSetmode` (`XA_WAIT_MODE`) -> `CdlSetloc` (`XA_WAIT_SETLOC`) -> `CdlReadS` (`XA_WAIT_READ`) -> polls `CdlNop` until `CdlStatRead` is set, then issues `CdlGetlocL` (`XA_WAIT_GETLOC`).
2. **Interleave-Aware Loop Detection (`gtmain_xa_check_end`, `src/GTMAIN/xa_check_end.c`):** Converts the `CdlGetlocL` position with `CdPosToInt`, masks out intra-interleave sector bits (`pos = (pos & ~mask) | (start & mask)`), and compares against `end` (`g_gtmain_xa_end_sector`). When `pos >= end`, resets `g_gtmain_xa_cur_sector = start` and either stops (`xa_pause_for_stop`, `xa_repeat == 0`) or pauses and restarts playback at the configured start sector (`xa_pause_for_restart` -> `XA_WAIT_RESTART_PAUSE` -> `xa_send_filter`, `xa_repeat != 0`).
3. **Disc Error Recovery (`xa_handle_disc_error`, `src/GTMAIN/xa_disc_error.c`):** On `CdlDiskError`, if `CdlStatShellOpen` is set it calls `cd_reset_disc_state()` and restores normal CD callbacks (`xa_restore_cd_callbacks`). On a transient `CdlStatError`, if the error occurred during a `CdlGetlocL` poll (`XA_WAIT_GETLOC`), it ignores the missed position query and resumes `XA_READING`; otherwise it pauses via `xa_pause_for_stop()`.

## FMV Streaming (`STREAM.DAT`, `src/GTOS/play_opening_movie.c`, `movie_ring_push_sector.c`)

Opening and ending FMVs stream from `STREAM.DAT` (located once by `stream_file_locate` in `src/GTOS/stream_file_locate.c` / `src/GTEND/stream_dat_locate.c`; clips indexed by `movie_select_clip` in `src/GTOS/stream_file_locate.c` adding `STREAM.DAT`'s base LBA to the `(offset, sectors)` pair in `SYSTEM.DAT.movie_clips`):

- **Movie Ring Buffer (`MovieRing`, `include/movie_ring.h`):** `play_opening_movie` (`src/GTOS/play_opening_movie.c`) allocates **`77` frame buffers in Japan (`76` in US/EU)** of **`8,064` bytes** (`4 × 2,016` B) each (whereas `GTEND` allocates 4 × `30,240`-byte ring slots).
- **Mode 2 Form 1 Video Sector Framing (`movie_ring_push_sector`, `src/GTOS/movie_ring_push_sector.c`):** Video chunks sit in **Form 1** data sectors (submode `0x48`, Form 2 bit `0x20` clear), interleaved with Form 2 XA audio sectors. For each Form 1 video sector, the driver reads `10` words (`8`-byte XA subheader + `32`-byte `MovieSectorHeader`), validates magic `0x0160` and type `0x5349` (`"IS"`), skips out-of-order or overrun frames using `MOVIE_RING_SKIP` (`2`), reads `504` words (`2,016` B) of custom MDEC frame payload (`32 + 2,016 = 2,048` B Form 1 user data), and sets `MOVIE_RING_END` (`4`) once `incoming >= (last_frame & 0x3FFFFFFF)`.
