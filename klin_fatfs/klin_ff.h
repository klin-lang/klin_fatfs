/* Thin Klin surface over ChaN FatFs R0.16. Caller owns FATFS/FIL buffers. */
#ifndef KLIN_FF_H
#define KLIN_FF_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int klin_ff_version(void);
int klin_ff_fatfs_bytes(void);
int klin_ff_fil_bytes(void);
int klin_ff_sector_size(void);

/* FA_* open mode bits (subset). */
int klin_ff_mode_read(void);
int klin_ff_mode_write(void);
int klin_ff_mode_create_always(void);

typedef int (*klin_ff_disk_init_fn)(void *ctx);
typedef int (*klin_ff_disk_status_fn)(void *ctx);
typedef int (*klin_ff_disk_read_fn)(void *ctx, unsigned char *buff, unsigned long sector, unsigned count);
typedef int (*klin_ff_disk_write_fn)(void *ctx, const unsigned char *buff, unsigned long sector, unsigned count);
typedef int (*klin_ff_disk_ioctl_fn)(void *ctx, unsigned char cmd, void *buff);

void klin_ff_bind(void *ctx,
                  klin_ff_disk_init_fn init,
                  klin_ff_disk_status_fn status,
                  klin_ff_disk_read_fn read,
                  klin_ff_disk_write_fn write,
                  klin_ff_disk_ioctl_fn ioctl);

/* Host / bring-up: RAM disk. `buf` must hold `sectors * 512` bytes. */
int klin_ff_use_ram(unsigned char *buf, unsigned long sectors);

/* fs/fil are caller-owned byte buffers of fatfs_bytes()/fil_bytes(). */
int klin_ff_mount(void *fs);
int klin_ff_mkfs(void *work, unsigned work_bytes);
int klin_ff_open(void *fil, const char *path, int mode);
int klin_ff_read(void *fil, void *buf, int want, int *got);
int klin_ff_write(void *fil, const void *buf, int len, int *did);
int klin_ff_close(void *fil);
int klin_ff_sync(void *fil);

#ifdef __cplusplus
}
#endif
#endif
