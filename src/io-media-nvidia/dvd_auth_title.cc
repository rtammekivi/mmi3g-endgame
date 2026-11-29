/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c memcmp=0x08045828 */
extern "C" {
void *memcpy(void *d, const void *s, unsigned int n);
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

int dvd_report_agid(DvdDrive *d, int *agid) __asm__("FUN_080c89a0");
int dvd_send_challenge(DvdDrive *d, int agid, unsigned char *chal) __asm__("FUN_080c8ac0");
int dvd_report_key1(DvdDrive *d, int agid, unsigned char *key1) __asm__("FUN_080c8c20");
int dvd_report_challenge(DvdDrive *d, int agid, unsigned char *chal) __asm__("FUN_080c8d40");
int dvd_send_key2(DvdDrive *d, int agid, unsigned char *key2) __asm__("FUN_080c8ea0");
int dvd_report_disc_key(DvdDrive *d, int agid, DvdKey *bus_key, char *disc_key) __asm__("FUN_080c9000");
int dvd_report_title_key(DvdDrive *d, int agid, int lba, DvdKey *bus_key, char *title_key) __asm__("FUN_080c9140");
int css_title_key(DvdCss *c, char *title_key, char *disc_key) __asm__("FUN_080ca600");
int css_key1(DvdCss *c, int variant, unsigned char *chal, DvdKey *key) __asm__("FUN_080ca820");
int css_key2(DvdCss *c, int variant, unsigned char *chal, unsigned char *key) __asm__("FUN_080ca860");
int css_bus_key(DvdCss *c, int variant, unsigned char *keys, DvdKey *bus_key) __asm__("FUN_080ca8a0");
int dvd_find_variant(DvdDrive *d, unsigned char *chal, unsigned char *key1, int *variant) __asm__("FUN_080c9b20");

int dvd_auth_title(DvdDrive *d) __asm__("FUN_080c9920");
int dvd_auth_title(DvdDrive *const d)
{
    unsigned char chal[10];
    unsigned char key1[5];
    unsigned char key2[5];
    unsigned char keys[10];
    int variant;
    int r;

    r = dvd_report_agid(d, &d->agid);
    if (r < 0)
        return r;
    for (unsigned int i = 0; i < 10; i++)
        chal[i] = i;
    r = dvd_send_challenge(d, d->agid, chal);
    if ((unsigned int)r >> 31)
        return r;
    r = dvd_report_key1(d, d->agid, key1);
    if ((unsigned int)r >> 31)
        return r;
    r = dvd_find_variant(d, chal, key1, &variant);
    if ((unsigned int)r >> 31)
        return r;
    r = dvd_report_challenge(d, d->agid, chal);
    if ((unsigned int)r >> 31)
        return r;
    css_key2(&d->css, variant, chal, key2);
    r = dvd_send_key2(d, d->agid, key2);
    if ((unsigned int)r >> 31)
        return r;
    memcpy(keys, key1, 5);
    memcpy(keys + 5, key2, 5);
    css_bus_key(&d->css, variant, keys, &d->bus_key);
    return 0;
}
