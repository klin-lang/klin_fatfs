# klin_fatfs

Thin **ChaN FatFs R0.16** client for [Klin](https://github.com/klin-lang/klin).

Not Arduino `SD` / `File`. The app owns `FATFS` / `FIL` workspaces (byte
buffers sized by `fatfs_bytes()` / `fil_bytes()`). Disk I/O is either:

- **`use_ram`** — host / bring-up RAM disk, or
- **`bind`** — sector callbacks (wire to [`klin_sd_spi`](https://github.com/klin-lang/klin_sd_spi) or SDIO later)

C engine = vendored `ff.c` + `klin_ff.c` (`@[link]` + `@[cimport]`). No Klin
heap inside FatFs; mkfs work buffer is caller-owned.

## Install

```sh
klin get github/klin-lang/klin_fatfs@v0.1.0
```

## API (`@v0.1.0`)

| Symbol | Meaning |
|---|---|
| `version(): i32` | `1` |
| `fatfs_bytes()` / `fil_bytes()` / `sector_size()` | `560` / `56` / `512` with current `ffconf.h` |
| `mode_read` / `mode_write` / `mode_create_always` | FA_* bits |
| `use_ram(buf, sectors)` | RAM disk (`sectors ≥ 64`, `buf` ≥ `sectors*512`) |
| `bind(ctx, init, status, read, write, ioctl)` | external disk (return `0` = OK) |
| `mkfs` / `mount` / `open` / `read` / `write` / `sync` / `close` | FatFs; `0` = `FR_OK` |

`ffconf.h`: LFN off, TINY FIL, NORTC, 1 volume, MKFS on, code page 437.

## Host check

```sh
klin test klin_fatfs
klin run -I. examples/host_ram/main.kl
```

## License

- Klin glue / examples: MIT (see `LICENSE`)
- ChaN FatFs (`ff.c` / `ff.h` / …): FatFs license (retain ChaN notice in those files)
