/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct cd_pt {
    unsigned int flags;
    char x4[17];
    unsigned char cdb_len;
    char x16[10];
    unsigned int dlen;
    unsigned char cdb[12];
    int x48;
};

struct cd_drive {
    void *vt;
    int x4[14];
    struct cd_pt pt;
};

int cd_send_passthru(struct cd_drive *d) __asm__("FUN_080aae40");
int cd_cmd_ea(struct cd_drive *d, int x) __asm__("FUN_080abec0");

int cd_cmd_ea(struct cd_drive *d, int x)
{
    register int z __asm__("r3");
    __builtin_memset(&d->pt, 0, sizeof(d->pt));
    d->pt.cdb_len = 12;
    d->pt.flags = 0xc0;
    __asm__ ("" : "=r" (z));
    ((unsigned char *)d)[96] = 0xea;
    ((unsigned char *)d)[97] = x;
    __asm__ ("" : : "r" (z));
    return cd_send_passthru(d);
}
