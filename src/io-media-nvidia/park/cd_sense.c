/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
void *memset(void *d, int c, unsigned int n);
void cd_trace_tcf(void) __asm__("FUN_080ac220");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_no_sense[] __asm__("s_082a6494");
extern const char s_recovered[] __asm__("s_082a64b0");
extern const char s_not_present[] __asm__("s_082a64dc");
extern const char s_becoming_ready[] __asm__("s_082a6500");
extern const char s_manual[] __asm__("s_082a6524");
extern const char s_format[] __asm__("s_082a6554");
extern const char s_init_required[] __asm__("s_082a6584");
extern const char s_medium[] __asm__("s_082a65ac");
extern const char s_hardware[] __asm__("s_082a65d4");
extern const char s_command[] __asm__("s_082a65fc");
extern const char s_data[] __asm__("s_082a6604");
extern const char s_illegal[] __asm__("s_082a660c");
extern const char s_field[] __asm__("s_082a663c");
extern const char s_medium_changed[] __asm__("s_082a6660");
extern const char s_insufficient_time[] __asm__("s_082a6680");
extern const char s_bus_reset[] __asm__("s_082a66b4");
extern const char s_data_prot[] __asm__("s_082a66d0");
extern const char s_blank_check[] __asm__("s_082a66ec");
extern const char s_vendor[] __asm__("s_082a6708");
extern const char s_copy_abort[] __asm__("s_082a6720");
extern const char s_cmd_abort[] __asm__("s_082a673c");
extern const char s_equal[] __asm__("s_082a6758");
extern const char s_vol_ofl[] __asm__("s_082a6770");
extern const char s_miscompare[] __asm__("s_082a6788");
extern const char s_reserved[] __asm__("s_082a67a0");

static __inline__ struct nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        struct nv_trace *t = NV_TRACE;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = _Znaj(0x2000);
        *NV_TRACE_GUARD = 1;
        atexit(cd_trace_tcf);
    }
    return NV_TRACE;
}

struct drive_err_cb;
struct drive_err_cb_vt {
    void (*on_err)(struct drive_err_cb *cb, int read, int key, int asc, int ascq, int *res);
};
struct drive_err_cb {
    struct drive_err_cb_vt *vt;
};
struct drive_err_holder {
    struct drive_err_cb *cb;
};

struct cd_drive;
struct cd_drive_vt {
    void *fn[9];
    int (*reset_cache)(struct cd_drive *d);
};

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
    struct cd_drive_vt *vt;
    int x4;
    int x8;
    int fd;
    int cache2048;
    int x20;
    unsigned int raw_lba;
    int raw_idx;
    int cache;
    unsigned int raw_avail;
    unsigned int raw_end;
    int raw_cache;
    unsigned int lba;
    unsigned int start;
    unsigned int end;
    struct cd_pt pt;
    unsigned char sense[14];
    char x126[6];
    char *pt_data;
    int x136;
    int retries;
    int single;
    int x148;
    int x152;
    struct drive_err_holder *err_cb;
    int x160;
    int x164;
    int x168;
    int x172;
    int x176;
    int retry_once;
};

#define TRACE(...) nv_trace_print(nv_trace_get(), 3, __VA_ARGS__)
#define SENSE_U16(s, i) (*(unsigned short *)((s) + (i)))
#define SKS(s) ((s)[15] & 0x80 ? SENSE_U16(s, 16) : 0)

int cd_sense(struct cd_drive *d, int unused, unsigned char *s, int *err, int *retry) __asm__("FUN_080ab280");
int cd_set_raw_end(struct cd_drive *d, unsigned int v) __asm__("FUN_080abe80");
int cd_set_raw_cache(struct cd_drive *d, int v) __asm__("FUN_080abea0");
int cd_cmd_ea(struct cd_drive *d, int a) __asm__("FUN_080abec0");
int cd_send(struct cd_drive *d) __asm__("FUN_080aae40");

int cd_sense(struct cd_drive *d, int unused, unsigned char *s, int *err, int *retry)
{
    *retry = 0;
    if (!(d->pt.x4[3] & 0x80)) {
        *retry = 1;
        return 0;
    }
    switch (s[2] & 15) {
    case 0:
        TRACE(s_no_sense);
        break;
    case 1:
        TRACE(s_recovered, SKS(s));
        *retry = 0;
        *err = 0;
        break;
    case 2:
        *err = 11;
        switch (s[12]) {
        case 4:
            switch (s[13]) {
            case 0:
            case 2:
                *retry = 0;
                break;
            case 1:
                TRACE(s_becoming_ready);
                *retry = 1;
                break;
            case 3:
                TRACE(s_manual);
                *retry = 0;
                break;
            case 4:
                TRACE(s_format, SKS(s));
                *retry = 0;
                break;
            default:
                TRACE(s_init_required);
                break;
            }
            break;
        case 0x3a:
            TRACE(s_not_present);
            *err = 6;
            *retry = 0;
            break;
        }
        break;
    case 3:
        TRACE(s_medium, SKS(s));
        *retry = 0;
        *err = 5;
        break;
    case 4:
        TRACE(s_hardware, SKS(s));
        if (SENSE_U16(s, 12) == 0)
            *retry = 1;
        *err = 5;
        break;
    case 5:
        TRACE(s_illegal, d->pt.cdb[0], s[15] & 0x40 ? s_command : s_data);
        if (s[15] & 7)
            TRACE(s_field, SENSE_U16(s, 16), s[15] & 7);
        *retry = 0;
        if (SENSE_U16(s, 12) == 0x36f) {
            *retry = 1;
            *err = 13;
        } else
            *err = 22;
        break;
    case 6:
        switch (s[12]) {
        case 0x28:
            TRACE(s_medium_changed);
            *err = s[13] == 0xff ? 89 : 122;
            if (s[13] == 0)
                *retry = 1;
            break;
        case 0x29:
            TRACE(s_bus_reset);
            if (s[13] == 0 || s[13] == 2 || s[13] == 4)
                *retry = 1;
            break;
        case 0x2e:
            TRACE(s_insufficient_time);
            *retry = 1;
            *err = 5;
            break;
        }
        break;
    case 7:
        TRACE(s_data_prot);
        *retry = 0;
        *err = 30;
        break;
    case 8:
        TRACE(s_blank_check);
        *retry = 0;
        if (SENSE_U16(s, 12) == 98)
            *retry = 1;
        *err = 5;
        break;
    case 9:
        TRACE(s_vendor);
        break;
    case 10:
        TRACE(s_copy_abort);
        break;
    case 11:
        TRACE(s_cmd_abort);
        break;
    case 12:
        TRACE(s_equal);
        break;
    case 13:
        TRACE(s_vol_ofl);
        break;
    case 14:
        TRACE(s_miscompare);
        break;
    case 15:
        TRACE(s_reserved);
        break;
    }
    return 0;
}

int cd_set_raw_end(struct cd_drive *d, unsigned int v)
{
    d->raw_end = v;
    return 0;
}

int cd_set_raw_cache(struct cd_drive *d, int v)
{
    d->raw_cache = v;
    return 0;
}

int cd_cmd_ea(struct cd_drive *d, int a)
{
    memset(&d->pt, 0, sizeof(d->pt));
    d->pt.cdb_len = 12;
    d->pt.flags = 0xc0;
    d->pt.cdb[0] = 0xea;
    d->pt.cdb[1] = a;
    return cd_send(d);
}
