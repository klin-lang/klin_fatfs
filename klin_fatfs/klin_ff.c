#include "klin_ff.h"
#include "ff.h"
#include "diskio.h"

#include <string.h>

enum { KLIN_FF_VER = 1 };

static void *g_ctx;
static klin_ff_disk_init_fn g_init;
static klin_ff_disk_status_fn g_status;
static klin_ff_disk_read_fn g_read;
static klin_ff_disk_write_fn g_write;
static klin_ff_disk_ioctl_fn g_ioctl;

static unsigned char *g_ram;
static unsigned long g_ram_sectors;

int klin_ff_version(void) { return KLIN_FF_VER; }
int klin_ff_fatfs_bytes(void) { return (int)sizeof(FATFS); }
int klin_ff_fil_bytes(void) { return (int)sizeof(FIL); }
int klin_ff_sector_size(void) { return 512; }
int klin_ff_mode_read(void) { return FA_READ; }
int klin_ff_mode_write(void) { return FA_WRITE; }
int klin_ff_mode_create_always(void) { return FA_CREATE_ALWAYS | FA_WRITE | FA_READ; }

void klin_ff_bind(void *ctx,
                  klin_ff_disk_init_fn init,
                  klin_ff_disk_status_fn status,
                  klin_ff_disk_read_fn read,
                  klin_ff_disk_write_fn write,
                  klin_ff_disk_ioctl_fn ioctl) {
    g_ram = 0;
    g_ram_sectors = 0;
    g_ctx = ctx;
    g_init = init;
    g_status = status;
    g_read = read;
    g_write = write;
    g_ioctl = ioctl;
}

int klin_ff_use_ram(unsigned char *buf, unsigned long sectors) {
    if (!buf || sectors < 64) return 1;
    g_ctx = 0;
    g_init = 0;
    g_status = 0;
    g_read = 0;
    g_write = 0;
    g_ioctl = 0;
    g_ram = buf;
    g_ram_sectors = sectors;
    memset(buf, 0, (size_t)sectors * 512u);
    return 0;
}

DSTATUS disk_status(BYTE pdrv) {
    (void)pdrv;
    if (g_ram) return 0;
    if (g_status) return (DSTATUS)g_status(g_ctx);
    return STA_NOINIT;
}

DSTATUS disk_initialize(BYTE pdrv) {
    (void)pdrv;
    if (g_ram) return 0;
    if (g_init) return (DSTATUS)g_init(g_ctx);
    return STA_NOINIT;
}

DRESULT disk_read(BYTE pdrv, BYTE *buff, LBA_t sector, UINT count) {
    (void)pdrv;
    if (g_ram) {
        if (sector + count > g_ram_sectors) return RES_PARERR;
        memcpy(buff, g_ram + (size_t)sector * 512u, (size_t)count * 512u);
        return RES_OK;
    }
    if (!g_read) return RES_NOTRDY;
    return g_read(g_ctx, buff, (unsigned long)sector, (unsigned)count) == 0 ? RES_OK : RES_ERROR;
}

DRESULT disk_write(BYTE pdrv, const BYTE *buff, LBA_t sector, UINT count) {
    (void)pdrv;
    if (g_ram) {
        if (sector + count > g_ram_sectors) return RES_PARERR;
        memcpy(g_ram + (size_t)sector * 512u, buff, (size_t)count * 512u);
        return RES_OK;
    }
    if (!g_write) return RES_NOTRDY;
    return g_write(g_ctx, buff, (unsigned long)sector, (unsigned)count) == 0 ? RES_OK : RES_ERROR;
}

DRESULT disk_ioctl(BYTE pdrv, BYTE cmd, void *buff) {
    (void)pdrv;
    if (g_ram) {
        switch (cmd) {
        case CTRL_SYNC:
            return RES_OK;
        case GET_SECTOR_COUNT:
            if (!buff) return RES_PARERR;
            *(LBA_t *)buff = (LBA_t)g_ram_sectors;
            return RES_OK;
        case GET_SECTOR_SIZE:
            if (!buff) return RES_PARERR;
            *(WORD *)buff = 512;
            return RES_OK;
        case GET_BLOCK_SIZE:
            if (!buff) return RES_PARERR;
            *(DWORD *)buff = 1;
            return RES_OK;
        default:
            return RES_PARERR;
        }
    }
    if (!g_ioctl) return RES_PARERR;
    return g_ioctl(g_ctx, cmd, buff) == 0 ? RES_OK : RES_ERROR;
}

int klin_ff_mount(void *fs) {
    if (!fs) return (int)FR_INVALID_OBJECT;
    return (int)f_mount((FATFS *)fs, "", 1);
}

int klin_ff_mkfs(void *work, unsigned work_bytes) {
    MKFS_PARM opt;
    memset(&opt, 0, sizeof(opt));
    opt.fmt = FM_FAT | FM_SFD;
    opt.n_fat = 1;
    opt.align = 0;
    opt.n_root = 128;
    opt.au_size = 0;
    if (!work || work_bytes < 512) return (int)FR_NOT_ENOUGH_CORE;
    return (int)f_mkfs("", &opt, work, work_bytes);
}

int klin_ff_open(void *fil, const char *path, int mode) {
    if (!fil || !path) return (int)FR_INVALID_OBJECT;
    return (int)f_open((FIL *)fil, path, (BYTE)mode);
}

int klin_ff_read(void *fil, void *buf, int want, int *got) {
    UINT br = 0;
    FRESULT r;
    if (!fil || !buf || want < 0) return (int)FR_INVALID_PARAMETER;
    r = f_read((FIL *)fil, buf, (UINT)want, &br);
    if (got) *got = (int)br;
    return (int)r;
}

int klin_ff_write(void *fil, const void *buf, int len, int *did) {
    UINT bw = 0;
    FRESULT r;
    if (!fil || !buf || len < 0) return (int)FR_INVALID_PARAMETER;
    r = f_write((FIL *)fil, buf, (UINT)len, &bw);
    if (did) *did = (int)bw;
    return (int)r;
}

int klin_ff_close(void *fil) {
    if (!fil) return (int)FR_INVALID_OBJECT;
    return (int)f_close((FIL *)fil);
}

int klin_ff_sync(void *fil) {
    if (!fil) return (int)FR_INVALID_OBJECT;
    return (int)f_sync((FIL *)fil);
}
