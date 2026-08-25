# msalamon 1.8″ TFT SD slot + Black Pill — FatFs via SPI

Wire the module’s **SPI SD** (not Black Pill SDIO — no slot on the MCU board).

| Line | Black Pill |
|---|---|
| SD SPI shared with LCD | SPI1 PA5/PA6/PA7 |
| `SD_CS` | e.g. PB15 (idle HIGH when using LCD/touch) |
| LCD CS / touch CS | idle HIGH while talking to the card |

Packages:

```sh
klin get github/klin-lang/klin_sd_spi@v0.1.0
klin get github/klin-lang/klin_fatfs@v0.1.0
klin get github/klin-lang/klin_st7735@v0.3.0
klin get github/klin-lang/klin_xpt2046@v0.1.0
```

Flow on device:

1. Build a `klin_sd_spi.Wire` (same CS discipline as G-176).
2. `sd.attach(wire)`.
3. `ff.bind(…)` with sector `read`/`write`/`init`/`status`/`ioctl` that call
   the SD card (return `0` on success). Map LBA + 512-byte buffers to
   `read_block` / `write_block`.
4. Caller-owned `FATFS` / `FIL` buffers (`fatfs_bytes()` / `fil_bytes()`).
5. `ff.mkfs` once (or use a pre-formatted card) → `ff.mount` → `open`/`read`/`write`.

Host proof without hardware: [`../host_ram/`](../host_ram/).

Issue: [150](https://github.com/klin-lang/klin/blob/main/issues/150-sd-spi-fatfs.md).
