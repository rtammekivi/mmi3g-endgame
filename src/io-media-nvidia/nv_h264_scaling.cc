/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
struct hf_scl_src {
    int present;
    int list_present[8];
    unsigned char list4[6][16];
    int use_default4[6];
    unsigned char list8[2][64];
    int use_default8[2];
};

extern const unsigned char hf_flat4[16];
extern const unsigned char hf_def4_intra[16];
extern const unsigned char hf_def4_inter[16];
extern const unsigned char hf_flat8[64];
extern const unsigned char hf_def8_intra[64];
extern const unsigned char hf_def8_inter[64];
__asm__(".set hf_flat4, d_0837a4c5 + 0xff\n\t.set hf_def4_intra, d_0837a4c5 + 0x10f\n\t"
        ".set hf_def4_inter, d_0837a4c5 + 0x11f\n\t.set hf_flat8, d_0837a4c5 + 0x12f\n\t"
        ".set hf_def8_intra, d_0837a4c5 + 0x16f\n\t.set hf_def8_inter, d_0837a4c5 + 0x1af");

struct hf_scl {
    int present;
    unsigned char sps4[6][16];
    unsigned char sps8[2][64];
    unsigned char pps4[6][16];
    unsigned char pps8[2][64];

    void sps_lists(hf_scl_src *s);
    void pps_lists(hf_scl_src *p);
    void copy16(unsigned char *d, const unsigned char *s);
    void copy64(unsigned char *d, const unsigned char *s);
    void zigzag16(unsigned char *d, const unsigned char *s);
    void zigzag64(unsigned char *d, const unsigned char *s);
    void get_lists(unsigned char *d4, unsigned char *d8, int inter);
};

struct hf_zz {
    int row;
    int col;
};

extern "C" void *memcpy(void *, const void *, unsigned) throw();
extern const hf_zz hf_zz4[16];
extern const hf_zz hf_zz8[64];
__asm__(".set hf_zz4, d_082bfb02 + 2\n\t.set hf_zz8, d_082bfb02 + 0x82");

void hf_scl::sps_lists(hf_scl_src *s)
{
    int i;

    present = s->present;
    if (!s->present) {
        for (i = 0; i < 6; i++)
            copy16(sps4[i], hf_flat4);
        for (i = 0; i < 2; i++)
            copy64(sps8[i], hf_flat8);
    } else {
        for (i = 0; i < 6; i++) {
            if (s->list_present[i]) {
                if (s->use_default4[i])
                    copy16(sps4[i], i < 3 ? hf_def4_intra : hf_def4_inter);
                else
                    zigzag16(sps4[i], s->list4[i]);
            } else {
                if (i == 0 || i == 3)
                    copy16(sps4[i], i < 3 ? hf_def4_intra : hf_def4_inter);
                else
                    copy16(sps4[i], sps4[i - 1]);
            }
        }
        for (i = 6; i < 8; i++) {
            if (s->list_present[i]) {
                if (s->use_default8[i - 6])
                    copy64(sps8[i - 6], i < 7 ? hf_def8_intra : hf_def8_inter);
                else
                    zigzag64(sps8[i - 6], s->list8[i - 6]);
            } else {
                copy64(sps8[i - 6], i < 7 ? hf_def8_intra : hf_def8_inter);
            }
        }
    }
}

void hf_scl::pps_lists(hf_scl_src *p)
{
    int i;

    if (!p->present) {
        for (i = 0; i < 6; i++)
            copy16(pps4[i], sps4[i]);
        for (i = 0; i < 2; i++)
            copy64(pps8[i], sps8[i]);
    } else {
        for (i = 0; i < 6; i++) {
            if (p->list_present[i]) {
                if (p->use_default4[i])
                    copy16(pps4[i], i < 3 ? hf_def4_intra : hf_def4_inter);
                else
                    zigzag16(pps4[i], p->list4[i]);
            } else if (!present) {
                if (i == 0 || i == 3)
                    copy16(pps4[i], i < 3 ? hf_def4_intra : hf_def4_inter);
                else
                    copy16(pps4[i], pps4[i - 1]);
            } else {
                if (i == 0 || i == 3)
                    copy16(pps4[i], sps4[i]);
                else
                    copy16(pps4[i], pps4[i - 1]);
            }
        }
        for (i = 6; i < 8; i++) {
            if (p->list_present[i]) {
                if (p->use_default8[i - 6])
                    copy64(pps8[i - 6], i < 7 ? hf_def8_intra : hf_def8_inter);
                else
                    zigzag64(pps8[i - 6], p->list8[i - 6]);
            } else if (!present) {
                copy64(pps8[i - 6], i < 7 ? hf_def8_intra : hf_def8_inter);
            } else {
                copy64(pps8[i - 6], sps8[i - 6]);
            }
        }
    }
}

void hf_scl::get_lists(unsigned char *d4, unsigned char *d8, int inter)
{
    if (!inter) {
        memcpy(d4, pps4[0], 48);
        memcpy(d8, pps8[0], 64);
    } else {
        memcpy(d4, pps4[3], 48);
        memcpy(d8, pps8[1], 64);
    }
}

void hf_scl::copy16(unsigned char *d, const unsigned char *s)
{
    memcpy(d, s, 16);
}

void hf_scl::copy64(unsigned char *d, const unsigned char *s)
{
    memcpy(d, s, 64);
}

void hf_scl::zigzag16(unsigned char *d, const unsigned char *s)
{
    for (int i = 0; i < 16; i++)
        ((unsigned char (*)[4])d)[hf_zz4[i].row][hf_zz4[i].col] = s[i];
}

void hf_scl::zigzag64(unsigned char *d, const unsigned char *s)
{
    for (int i = 0; i < 64; i++)
        ((unsigned char (*)[8])d)[hf_zz8[i].row][hf_zz8[i].col] = s[i];
}

extern "C" void FUN_08259900(void) __attribute__((alias("_ZN6hf_scl9get_listsEPhS0_i")));
extern "C" void FUN_08259960(void) __attribute__((alias("_ZN6hf_scl6copy16EPhPKh")));
extern "C" void FUN_08259980(void) __attribute__((alias("_ZN6hf_scl6copy64EPhPKh")));
extern "C" void FUN_082599a0(void) __attribute__((alias("_ZN6hf_scl8zigzag16EPhPKh")));
extern "C" void FUN_082599e0(void) __attribute__((alias("_ZN6hf_scl8zigzag64EPhPKh")));
extern "C" void FUN_08259640(void) __attribute__((alias("_ZN6hf_scl9pps_listsEP10hf_scl_src")));
extern "C" void FUN_08259420(void) __attribute__((alias("_ZN6hf_scl9sps_listsEP10hf_scl_src")));
