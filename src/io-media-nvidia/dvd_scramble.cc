/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct DvdDrive;
struct DvdDriveVt {
    void *v[8];
    int (*read_sector)(DvdDrive *d, unsigned int lba, unsigned char *buf);
};
struct DvdDrive {
    DvdDriveVt *vt;
};

int dvd_is_scrambled(DvdDrive *d, unsigned char *buf) __asm__("FUN_080c9880");
unsigned int dvd_be32(DvdDrive *d, unsigned char *buf, int off) __asm__("FUN_080c9ba0");

int dvd_find_scrambled(DvdDrive *d, unsigned int start, unsigned int count, unsigned int *out) __asm__("FUN_080c97e0");
int dvd_find_scrambled(DvdDrive *d, unsigned int start, unsigned int count, unsigned int *out)
{
    unsigned char buf[0x800];
    if (count > 50)
        count = 50;
    unsigned int end = start + count;
    for (unsigned int i = start; i < end; i++) {
        int r = d->vt->read_sector(d, i, buf);
        if ((unsigned int)r >> 31)
            return r;
        if (dvd_is_scrambled(d, buf)) {
            *out = i;
            return 0;
        }
    }
    return 1;
}

int dvd_is_scrambled(DvdDrive *d, unsigned char *buf)
{
    if (dvd_be32(d, buf, 0) != 0x1ba)
        return 0;
    unsigned int id = dvd_be32(d, buf, 14);
    int off;
    if (id == 0x1e0)
        off = 20;
    else if (id == 0x1bd)
        off = 20;
    else if ((id & ~0x1f) == 0x1c0)
        off = 20;
    else
        return 0;
    return ((buf[off] >> 4) & 3) == 1;
}
