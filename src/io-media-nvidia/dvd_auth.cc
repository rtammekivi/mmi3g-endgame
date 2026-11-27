/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 */
extern "C" {
int memcmp(const void *a, const void *b, unsigned int n);
}

struct DvdKey {
    unsigned char b[5];
};

struct DvdCss {
    char x[1];
};

struct DvdDrive {
    void *vt;
    char pad4[4];
    DvdKey bus_key;
    char disc_key[0x800];
    char title_key[5];
    char pad812[2];
    int agid;
    char pad818[12];
    DvdCss css;
};

int dvd_report_disc_key(DvdDrive *d, int agid, DvdKey *bus_key, char *disc_key) __asm__("FUN_080c9000");
int dvd_report_title_key(DvdDrive *d, int agid, int lba, DvdKey *bus_key, char *title_key) __asm__("FUN_080c9140");
int css_title_key(DvdCss *c, char *title_key, char *disc_key) __asm__("FUN_080ca600");
int css_key1(DvdCss *c, int variant, unsigned char *chal, DvdKey *key) __asm__("FUN_080ca820");
int dvd_find_variant(DvdDrive *d, unsigned char *chal, unsigned char *key1, int *variant) __asm__("FUN_080c9b20");

int dvd_auth_disc(DvdDrive *d) __asm__("FUN_080c9a60");
int dvd_auth_disc(DvdDrive *d)
{
    int r = dvd_report_disc_key(d, d->agid, &d->bus_key, d->disc_key);
    if (r < 0)
        return r;
    return 0;
}

int dvd_read_title_key(DvdDrive *d, int x, int lba) __asm__("FUN_080c9aa0");
int dvd_read_title_key(DvdDrive *d, int x, int lba)
{
    int r = dvd_report_title_key(d, d->agid, lba, &d->bus_key, d->title_key);
    if ((unsigned int)r >> 31)
        return r;
    char *dk = d->disc_key;
    r = css_title_key(&d->css, d->title_key, dk);
    if ((unsigned int)r >> 31)
        return r;
    return 0;
}

int dvd_find_variant(DvdDrive *d, unsigned char *chal, unsigned char *key1, int *variant)
{
    DvdKey k;
    for (unsigned int i = 0; i < 32; i++) {
        css_key1(&d->css, i, chal, &k);
        if (memcmp(&k, key1, 5) == 0) {
            *variant = i;
            return 0;
        }
    }
    return 0x8000000a;
}

unsigned int dvd_be32(DvdDrive *d, unsigned char *buf, int off) __asm__("FUN_080c9ba0");
unsigned int dvd_be32(DvdDrive *d, unsigned char *buf, int off)
{
    return (buf[off] << 24) | (buf[off + 1] << 16) | (buf[off + 2] << 8) | buf[off + 3];
}
