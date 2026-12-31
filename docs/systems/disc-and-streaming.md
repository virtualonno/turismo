# Disc I/O, archives, and streaming

Gran Turismo avoids blocking `CdSearchFile` calls by walking ISO 9660 directories inside its CD-ready interrupt callbacks, resolving logical file names through `SYSTEM.DAT` environment strings, decompressing `@(#)GT-ARC` entries on the fly through a 32 KiB stack ring buffer, and streaming interleaved CD-XA music and Form 1 MDEC video from `MUSIC.DAT` and `STREAM.DAT`.

## Asynchronous ISO 9660 directory lookup

`cd_dir_begin_read` and `cd_dir_sector_cb` (`src/GTMENU/cd/cd_dir.c`, `src/GTMENU/cd_directory.h`) implement a two-state asynchronous path resolver driven by arriving CD sectors:

1. `CD_DIR_SCAN_VOLUME`: reads starting at ISO 9660 sector 16 (`ISO_FIRST_VOLUME_SECTOR`), validating `"CD001"` on each `CdVolumeDescriptor`. It stops on `ISO_VOLUME_TERMINATOR` (255) and, on `ISO_VOLUME_PRIMARY` (1), extracts the root directory extent LBA (`p->root.lba`) and transitions to `CD_DIR_WALK_PATH`.
2. `CD_DIR_WALK_PATH`: splits the requested path on `'/'`, scans each directory sector via `cd_dir_find_entry`, and advances `g_gtmenu_cd_cur_sector_lba` to the matched extent's LBA until the path finishes.

On every arriving data sector (`cd_read_ready_cb_gtmenu` in `src/GTMENU/cd/cd_pause_stream.c`), the driver reads the first 3 words (`CdGetSector(buf, 3)`) and checks `CdPosToInt(buf) == g_gtmenu_cd_cur_sector_lba`. Any mismatch sets error code 3 and calls `cd_stop_for_retry`, pausing and re-seeking `g_gtmenu_cd_cur_sector_lba`. On `CdlDiskError` (5), `cd_handle_error_boot` (`src/GTMENU/cd/cd_pause_stream.c`, `src/BOOT/cd/cd_io.c`) tests `CdlStatShellOpen` (`0x10`) to distinguish a lid-open reset (`cd_on_lid_open` / `cd_reset_disc_state`, error 4) from a transient read error (2).

## Executable preloading and `PSLZ` chain-loading

During boot, `BOOT` (`src/BOOT/system/shuffle.c`, `src/BOOT/cd/cd_load_store.c`) queues an asynchronous `LIBCD` transfer of `"gtos.exe"` into free main RAM above `end` while decompressing and displaying its embedded `@(#)GT-ZIP` splash screens (`src/common/cd/gtzip_unpack.c`), waiting on the completion barrier only before saving `GtosSpuState` to SPU RAM and invoking the stack `Exec` trampoline. At runtime, `GTOS` (`src/GTOS/system/stop_system.c`), `GTMENU` (`src/GTMENU/system/main.c`, `gtmenu_exit_to_exe_west.c`), `GTMAIN` (`src/GTMAIN/system/gtmain_shutdown.c`), and `GTEND` (`src/GTEND/ending/exec_gtos.c`) stage the next `PSLZ`-packed executable with `cd_load_file_retry`, save `GtosSpuState`, tear down `LIBCARD`, `LIBPAD`, sound, and VSync callbacks, and jump to the BIOS `Exec` trampoline; the loaded file's 92-word `PSLZ` stub then unpacks itself backward onto `0x80010000` ([../formats.md](../formats.md#self-extracting-executable-wrapper-pslz)).

## `SYSTEM.DAT` (`@(#)GTENV`) path indirection

`GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` load `"system.dat"` into a 16 KiB buffer (`g_system_dat_buf`) via `load_system_dat` or `system_dat_load` (`src/common/cd/load_system_dat.c`, `src/GTEND/ending/credits_layout_build.c`), fixing up the 12 internal `SystemDat` pointers (`course_codes` through `env_strings`; [../formats.md](../formats.md#system-environment-file-systemdat--gtenv)) in place. `GTEND` skips loading `SYSTEM.DAT` whenever `GtosSpuState[0x6BF4] == 0` (returning straight to `GTOS`). Once loaded, asset loaders query disc filenames dynamically through `crt_getenv` (`src/GTMAIN/crt/crt_getenv.c`) and `crt_getenv_csv_field` (`src/GTMAIN/crt/crt_getenv_csv_field.c`) against `env_strings`, including `"car.file"`, `"arcade.car"`, `"course.file"`, `"sky.file"`, `"pitmenu.file"`, `"arcade2.file"`, `"sound"`, `"music.file"`, `"menu.cursor"`, and `"menu.shortcut"`.

## Universal `@(#)GT-ARC` archive and streaming LZSS layer

`CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `ARCADE.DAT`, and `ARCADE2.DAT` share `archive_read_header` (`src/common/cd/archive_read_header.c`) and `archive_read_entry` (`src/common/cd/archive_read_entry.c`).

`archive_read_header` reads the first 2,048-byte sector at the archive's base LBA, computes `size = *(short *)(sector + 14) * 12 + 16`, allocates and copies the directory table, and reads any remaining directory sectors beyond 2 KiB. `archive_read_entry` then branches on `header->flags & ARCHIVE_COMPRESSED` (`0x8000`):

- Bit 15 clear (raw member): reads `size` bytes from sector `base_sector + (entry.offset / 2048)` through `cd_read_sync`.
- Bit 15 set (compressed member): streams from byte offset `(base_sector * 2048) + entry.offset` using both `comp_size` and `size` through `cd_read_lz_stream` (`src/common/cd/cd_read_lz_stream.c`), buffering 16 sectors of compressed input in a 32 KiB stack ring (`unsigned char ring[16][2048]`) while previously written destination RAM supplies LZ77 match history.

Producer/consumer flow control lives in `src/GTMENU/cd/cd_search_file.c`. Inside the CD interrupt callback (`cd_lz_sector_cb`), once buffered sectors reach 16 (ring full), the callback pauses CD streaming so arriving sectors cannot overwrite unread slots. On the consumer side, `cd_lz_wait_sector` waits until a sector is available: in Japan, if streaming stops with zero queued sectors (`g_gtmenu_cd_ring_buffered_count == 0`), it returns `-1`; in North America and Europe, it loops, returning `-1` only on lid-open (`g_gtmenu_cd_status_code_west == 4`) and otherwise reinstalling `cd_lz_sector_cb` and restarting CD streaming at `g_gtmenu_cd_cur_sector_lba` via `cd_read_start_lba`.

## Per-archive streaming patterns and nested `MENU_IMG.ARC` lookup

- `CAR.DAT` (`load_car_slots` in `src/GTMENU/cars/car_file_slots.c`): deduplicates the active car list, insertion-sorts distinct car IDs into ascending LBA order to avoid backward CD seeks, and loads each car as an adjacent entry pair: `2 * (id + car_file_base)` holds textures at `+0x60` and per-color 512-byte CLUTs at `+0x8060`, followed by `2 * (id + car_file_base) + 1` holding the 3D mesh. `car_file_set_base` (`src/GTMENU/cars/car_file_set_base.c`) switches `car_file_base` between 0 (stock) and `car_count` (Racing Modification).
- `CARCADE.DAT` (`src/GTOS/carcade.h`, `src/GTOS/arcade/carcade_read_maker_step.c`): streams manufacturer car slots asynchronously per VBlank during `GTOS` Arcade car selection (`carcade_poll_player_load`, `carcade_abort_read`) so scrolling stays responsive.
- `COURSE.DAT` (`src/GTMAIN/course_data.h`, `src/GTMAIN/course/course_sectors.c`): loaded in `GTMAIN` and fixed up in place by `course_set_pointers`, resolving `nodes`, `models`, meshes, and `camera_events`.
- `MENU_RAW.ARC` and `MENU_IMG.ARC` (`src/GTMENU/ui/menu_resource_archive.c`, `src/GTMENU/ui/menu_img_open.c`): `init_menu_resource_archive` uses `MENU_RAW.ARC` entry 0 (`+0x10`, 1,045 JP / 1,043 US and EU page names) to index entry 5 (`+0x4C`, the compressed binary HTML page archive; `LOADSAVE.HTM` resolves here, never in `MENU_IMG.ARC`). `menu_img_open` separately uses entry 1 (`+0x1C`, starting with `gt.ins`) to index `MENU_IMG.ARC`. In Japan (25.07 MB), `MENU_IMG.ARC` is a flat `@(#)GT-ARC` (`flags = 0x8001`, 1,148 members); in North America and Europe (121.24 MB), it is a two-level `@(#)GT-ARC` (`flags = 0x0001`, 6 inner archives of 1,043 members: index 0 for US, indices 1–5 for EU languages). For example, in US `MENU_IMG.ARC`, outer entry 1 has byte offset 19,894,272 (`0x012F9000`); `menu_img_open` computes `(offset >> 11) + base_lba = 9,714 + base_lba` and reads the inner `@(#)GT-ARC` header from that sector.

## CD-XA music streaming (`MUSIC.DAT`)

```mermaid
stateDiagram-v2
    [*] --> XA_WAIT_FILTER : xa_send_filter() -> CdlSetfilter(file, channel)
    XA_WAIT_FILTER --> XA_WAIT_MODE : CdlComplete -> CdlSetmode
    XA_WAIT_MODE --> XA_WAIT_SETLOC : CdlComplete -> CdlSetloc(start_lba)
    XA_WAIT_SETLOC --> XA_WAIT_READ : CdlComplete -> CdlReadS
    XA_WAIT_READ --> XA_READING : CdlNop sees CdlStatRead
    XA_READING --> XA_WAIT_GETLOC : CdlGetlocL position poll
    XA_WAIT_GETLOC --> XA_READING : pos < end_sector (or transient CdlStatError)
    XA_WAIT_GETLOC --> XA_WAIT_RESTART_PAUSE : pos >= end_sector & repeat != 0
    XA_WAIT_RESTART_PAUSE --> XA_WAIT_FILTER : pause done -> restart loop
    XA_WAIT_GETLOC --> [*] : pos >= end_sector & repeat == 0 -> xa_pause_for_stop()
```

Interleaved CD-XA Form 2 audio tracks (`struct XaTrack { int offset; int sectors; }` in `include/audio/xa_track.h`, relative to `MUSIC.DAT`'s base LBA; submode `0x64`, 2,324 B user data per sector) run on an interrupt-driven state machine (`src/GTMAIN/audio/xa_stream.h`, `src/GTMAIN/audio/xa_stream_callbacks.c`, mirrored in `src/GTOS/audio/xa_stream_set_mode.c` and `src/GTOS/audio/xa_stream_callbacks.c`).

`xa_sync_callback` chains non-blocking `CdControlF` commands across `CdlComplete` interrupts: `xa_send_filter` (`CdlSetfilter` with `g_gtmain_xa_filter_file` and `g_gtmain_xa_filter_channel`, `XA_WAIT_FILTER`) -> `CdlSetmode` (`XA_WAIT_MODE`) -> `CdlSetloc` (`XA_WAIT_SETLOC`) -> `CdlReadS` (`XA_WAIT_READ`) -> polls `CdlNop` until `CdlStatRead` is set -> issues `CdlGetlocL` (`XA_WAIT_GETLOC`). On each position response, `gtmain_xa_check_end` converts the position with `CdPosToInt`, masks out intra-interleave bits (`pos = (pos & ~mask) | (start & mask)`), and compares against `g_gtmain_xa_end_sector`. Once `pos >= end`, it resets `g_gtmain_xa_cur_sector = start` and either stops (`xa_pause_for_stop` when `xa_repeat == 0`) or pauses and restarts (`xa_pause_for_restart` -> `XA_WAIT_RESTART_PAUSE` -> `xa_send_filter`). On `CdlDiskError`, `xa_handle_disc_error` resets disc state and restores callbacks (`xa_restore_cd_callbacks`) if `CdlStatShellOpen` is set; on a transient `CdlStatError` during `XA_WAIT_GETLOC`, it ignores the missed position poll and resumes `XA_READING`, otherwise pausing via `xa_pause_for_stop`.

## FMV streaming (`STREAM.DAT`)

Opening and ending movies stream from `STREAM.DAT`, located once by `stream_file_locate` (`src/GTOS/cd/stream_file_locate.c`, `src/GTEND/ending/credits_layout_build.c`) and indexed via `movie_select_clip` adding `STREAM.DAT`'s base LBA to `SYSTEM.DAT.movie_clips`. `play_opening_movie` (`src/GTOS/graphics/opening_movie.c`) allocates a `MovieRing` (`include/movie/movie_ring.h`) of 77 frame buffers in Japan (76 in US/EU) at 8,064 bytes (`4 × 2,016` B) each, whereas `GTEND` allocates 4 × 30,240-byte slots.

Video chunks sit in Mode 2 Form 1 sectors (submode `0x48`, Form 2 bit `0x20` clear) interleaved with Form 2 XA audio sectors. For each Form 1 video sector, `movie_ring_push_sector` (`src/GTOS/graphics/movie_ring.c`) pulls 10 words (8-byte XA subheader plus 32-byte `MovieSectorHeader`), validates magic `0x0160` and type `0x5349` (`"IS"`), sets `MOVIE_RING_SKIP` (2) on out-of-order or overrun frames, reads 504 words (2,016 B) of custom MDEC frame payload, and sets `MOVIE_RING_END` (4) once `incoming >= (last_frame & 0x3FFFFFFF)`.

For the full LZ77 token specification (`PSLZ`, `@(#)GT-ZIP`, streaming ring LZSS) and disc volume comparison across Japan, North America, and Europe, see [compression-and-volume-layout.md](compression-and-volume-layout.md); for `GTEND`'s deferred-sector MDEC arbitration, see [ending-and-video.md](ending-and-video.md).

Proof: `src/GTMENU/cd/cd_dir.c` (`cd_dir_begin_read`, `cd_dir_sector_cb`), `src/GTMENU/cd/cd_pause_stream.c` (`cd_read_ready_cb_gtmenu`), `src/common/cd/load_system_dat.c` (`load_system_dat`), `src/common/cd/archive_read_header.c`, `src/common/cd/archive_read_entry.c`, `src/GTMENU/cars/car_file_slots.c` (`load_car_slots`), `src/GTMAIN/audio/xa_stream_callbacks.c` (`xa_sync_callback`, `gtmain_xa_check_end`), `src/GTOS/graphics/opening_movie.c` (`play_opening_movie`), `src/GTOS/graphics/movie_ring.c` (`movie_ring_push_sector`).
