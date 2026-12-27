/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" {
int atexit(void (*f)(void));
void *_Znaj(unsigned int n);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nvti_atapi_trace_tcf(void) __asm__("FUN_0817e080");

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nvti_atapi_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_sense_no_sense[] __asm__("s_082b7b3c");
extern const char s_sense_recovered[] __asm__("s_082b7b58");
extern const char s_sense_not_present[] __asm__("s_082b7b84");
extern const char s_sense_becoming_ready[] __asm__("s_082b7ba8");
extern const char s_sense_manual[] __asm__("s_082b7bcc");
extern const char s_sense_format[] __asm__("s_082b7bfc");
extern const char s_sense_init_required[] __asm__("s_082b7c2c");
extern const char s_sense_medium[] __asm__("s_082b7c54");
extern const char s_sense_hardware[] __asm__("s_082b7c7c");
extern const char s_sense_command[] __asm__("s_082b7ca4");
extern const char s_sense_data[] __asm__("s_082b7cac");
extern const char s_sense_illegal[] __asm__("s_082b7cb4");
extern const char s_sense_field_pointer[] __asm__("s_082b7ce4");
extern const char s_sense_medium_changed[] __asm__("s_082b7d08");
extern const char s_sense_insufficient_time[] __asm__("s_082b7d28");
extern const char s_sense_bus_reset[] __asm__("s_082b7d5c");
extern const char s_sense_data_prot[] __asm__("s_082b7d78");
extern const char s_sense_blank_check[] __asm__("s_082b7d94");
extern const char s_sense_vendor[] __asm__("s_082b7db0");
extern const char s_sense_copy_abort[] __asm__("s_082b7dc8");
extern const char s_sense_cmd_abort[] __asm__("s_082b7de4");
extern const char s_sense_equal[] __asm__("s_082b7e00");
extern const char s_sense_vol_overflow[] __asm__("s_082b7e18");
extern const char s_sense_miscompare[] __asm__("s_082b7e30");
extern const char s_sense_reserved[] __asm__("s_082b7e48");

struct NvtiCamPassThru {
    unsigned char cam_func;
    unsigned char pad1[6];
    unsigned char cam_status;
    unsigned char pad8[36 - 8];
    unsigned char cam_cdb[16];
};

struct NvtiSense {
    unsigned char error;
    unsigned char segment;
    unsigned char key;
    unsigned char info[4];
    unsigned char len;
    unsigned char cmd_info[4];
    unsigned char asc;
    unsigned char ascq;
    unsigned char fruc;
    unsigned char sks[3];
};

struct NvtiAtapiQnx {
    int Check(NvtiCamPassThru *cpt, NvtiSense *sense, int *err, int *retry, int c) __asm__("FUN_0817d440");
};

int NvtiAtapiQnx::Check(NvtiCamPassThru *cpt, NvtiSense *sense, int *err, int *retry, int c)
{
    *retry = 0;
    if (cpt->cam_status & 0x80) {
        switch (sense->key & 15) {
        case 0:
            nv_trace_print(nv_trace_get(), 3, s_sense_no_sense);
            break;
        case 1:
            nv_trace_print(nv_trace_get(), 3, s_sense_recovered, (sense->sks[0] & 0x80) ? sense->sks[1] : 0);
            *retry = 0;
            *err = 0;
            break;
        case 2:
            *err = 11;
            switch (sense->asc) {
            case 4:
                switch (sense->ascq) {
                case 1:
                    nv_trace_print(nv_trace_get(), 3, s_sense_becoming_ready);
                    *retry = 1;
                    break;
                case 3:
                    nv_trace_print(nv_trace_get(), 3, s_sense_manual);
                    *retry = 0;
                    break;
                case 4:
                    nv_trace_print(nv_trace_get(), 3, s_sense_format, (sense->sks[0] & 0x80) ? sense->sks[1] : 0);
                    *retry = 0;
                    break;
                case 0:
                case 2:
                    *retry = 0;
                    break;
                default:
                    nv_trace_print(nv_trace_get(), 3, s_sense_init_required);
                    break;
                }
                break;
            case 58:
                nv_trace_print(nv_trace_get(), 3, s_sense_not_present);
                *err = 6;
                *retry = 0;
                break;
            }
            break;
        case 3:
            nv_trace_print(nv_trace_get(), 3, s_sense_medium, (sense->sks[0] & 0x80) ? sense->sks[1] : 0);
            *retry = 0;
            *err = 5;
            break;
        case 4:
            nv_trace_print(nv_trace_get(), 3, s_sense_hardware, (sense->sks[0] & 0x80) ? sense->sks[1] : 0);
            if (sense->asc == 0 && sense->ascq == 0)
                *retry = 1;
            *err = 5;
            break;
        case 5:
            nv_trace_print(nv_trace_get(), 3, s_sense_illegal, cpt->cam_cdb[0], (sense->sks[0] & 0x40) ? s_sense_command : s_sense_data);
            if ((sense->sks[0] & 7) != 0)
                nv_trace_print(nv_trace_get(), 3, s_sense_field_pointer, sense->sks[1], sense->sks[0] & 7);
            *retry = 0;
            if (sense->asc == 0x6f && sense->ascq == 3) {
                *retry = 1;
                *err = 13;
            } else
                *err = 22;
            break;
        case 6:
            switch (sense->asc) {
            case 40:
                nv_trace_print(nv_trace_get(), 3, s_sense_medium_changed);
                if (sense->ascq == 0xff)
                    *err = 89;
                else
                    *err = 122;
                if (sense->ascq == 0)
                    *retry = 1;
                break;
            case 41:
                nv_trace_print(nv_trace_get(), 3, s_sense_bus_reset);
                if (sense->ascq == 0 || sense->ascq == 2 || sense->ascq == 4)
                    *retry = 1;
                break;
            case 46:
                nv_trace_print(nv_trace_get(), 3, s_sense_insufficient_time);
                *retry = 1;
                *err = 5;
                break;
            }
            break;
        case 7:
            nv_trace_print(nv_trace_get(), 3, s_sense_data_prot);
            *retry = 0;
            *err = 30;
            break;
        case 8:
            nv_trace_print(nv_trace_get(), 3, s_sense_blank_check);
            *retry = 0;
            if (sense->asc == 98 && sense->ascq == 0)
                *retry = 1;
            *err = 5;
            break;
        case 9:
            nv_trace_print(nv_trace_get(), 3, s_sense_vendor);
            break;
        case 10:
            nv_trace_print(nv_trace_get(), 3, s_sense_copy_abort);
            break;
        case 11:
            nv_trace_print(nv_trace_get(), 3, s_sense_cmd_abort);
            break;
        case 12:
            nv_trace_print(nv_trace_get(), 3, s_sense_equal);
            break;
        case 13:
            nv_trace_print(nv_trace_get(), 3, s_sense_vol_overflow);
            break;
        case 14:
            nv_trace_print(nv_trace_get(), 3, s_sense_miscompare);
            break;
        case 15:
            nv_trace_print(nv_trace_get(), 3, s_sense_reserved);
            break;
        }
    } else
        *retry = 1;
    return 0;
}
