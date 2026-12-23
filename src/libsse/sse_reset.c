#include "sse.h"

typedef struct {
    char pad0[0xe];
    unsigned short fe;
    char pad10[0xe4 - 0x10];
    unsigned short fe4;
    char pade6[2];
    unsigned short fe8;
    char padea[2];
    unsigned short fec;
    char padee[0x10e - 0xee];
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    char pad112[2];
    int f114;
    short f118;
    short f11a;
    char pad11c[8];
    int f124;
    int f128;
    int f12c;
    int f130;
    char msg[200];
    char name[20];
    int f210;
    char pad214[8];
    void **f21c;
    void **f220;
    char pad224[8];
    void *f22c;
    char pad230[4];
    void **f234;
    char pad238[4];
    void **f23c;
    char pad240[4];
    void *f244;
    char pad248[12];
    void *f254;
    char pad258[4];
    void *f25c;
    char pad260[4];
    void *f264;
    char pad268[4];
    void *f26c;
    char pad270[4];
    void *f274;
    char pad278[4];
    void *f27c;
    char pad280[4];
    void *f284;
    char pad288[4];
    void *f28c;
    char pad290[8];
    void *f298;
    void **f29c;
    char pad2a0[8];
    void **f2a8;
    void *f2ac;
    char pad2b0[4];
    void *f2b4;
} SseHandle;

extern const char g_empty[] __attribute__((visibility("hidden")));
extern void FUN_00005770(SseHandle *h);
extern int FUN_00011344(void *o);
extern int clear_rows(void *o);
extern int reset_levels(void *o);
extern int beam_reset(void *o);
extern int reset_limits(void *o);
extern int FUN_0000cf08(void *o);
extern int reset_filter(void *o);
extern int deref_call(void *o);
extern int clear_buf60(void *o);
extern int clear_bufs(void *o);
extern int null_check(void *o);
extern int clear_pair(void *o);
extern int init_adapt(void *o);
extern int FUN_0002b520(void *o);
extern int reset_gains(void *o);
extern int reset_ramps(void *o);

int sseReset(SseHandle *h)
{
    int ret = 0;
    int err;
    int i;
    SseConfig *cfg;

    if (h == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f)
        ret = 0x105;
    else {
        cfg = &h->cfg;
        StarRec_PAL_strncpy(h->msg, g_empty, 200);
        h->f124 = 2;
        h->f114 = 0;
        h->f128 = 1;
        h->f12c = 1;
        h->f130 = 1;
        h->f118 = h->f11a;
        h->name[0] = 0;
        h->f210 = 0;
        FUN_00005770(h);
        for (i = 0; i < cfg->fe; i++) {
            err = FUN_00011344(h->f21c[i]);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting signal analysis module", 200);
                ret = err;
            }
        }
        for (i = 0; i < cfg->fe4; i++) {
            err = FUN_00011344(h->f220[i]);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting signal analysis module", 200);
                ret = err;
            }
        }
        if (h->f254 != 0) {
            err = clear_rows(h->f254);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting joint beamformer module", 200);
                ret = err;
            }
        }
        if (h->f25c != 0) {
            err = reset_levels(h->f25c);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting fixed beamformer module", 200);
                ret = err;
            }
            if (h->f26c != 0) {
                err = beam_reset(h->f26c);
                if (err != 0) {
                    StarRec_PAL_strncpy(h->msg, "error resetting adaptive beamformer module", 200);
                    ret = err;
                }
            }
        }
        if (h->f264 != 0) {
            err = reset_levels(h->f264);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting fixed beamformer module", 200);
                ret = err;
            }
            if (h->f274 != 0) {
                err = beam_reset(h->f274);
                if (err != 0) {
                    StarRec_PAL_strncpy(h->msg, "error resetting adaptive beamformer module", 200);
                    ret = err;
                }
            }
        }
        if (h->f27c != 0) {
            err = reset_limits(h->f27c);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting mixer module", 200);
                ret = err;
            }
        }
        if (h->f28c != 0) {
            err = FUN_0000cf08(h->f28c);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting AEC module", 200);
                ret = err;
            }
        }
        if (h->f29c != 0) {
            for (i = 0; i < cfg->fe8; i++) {
                err = reset_filter(h->f29c[i]);
                if (err != 0) {
                    StarRec_PAL_strncpy(h->msg, "error resetting Receive module", 200);
                    ret = err;
                }
            }
        }
        if (h->f2a8 != 0) {
            for (i = 0; i < cfg->fe8; i++) {
                err = deref_call(h->f2a8[i]);
                if (err != 0) {
                    StarRec_PAL_strncpy(h->msg, "error resetting receive resampler", 200);
                    ret = err;
                }
            }
        }
        if (h->f2b4 != 0) {
            err = clear_buf60(h->f2b4);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting frequency high frequency module", 200);
                ret = err;
            }
        }
        if (h->f2ac != 0) {
            err = clear_bufs(h->f2ac);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting diagnostics module", 200);
                ret = err;
            }
        }
        for (i = 0; i < cfg->fec; i++) {
            err = null_check(h->f23c[i]);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting power est. module", 200);
                ret = err;
            }
        }
        for (i = 0; i < cfg->fec; i++) {
            err = clear_pair(h->f234[i]);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting bg noise est. module", 200);
                ret = err;
            }
        }
        err = init_adapt(h->f244);
        if (err != 0) {
            StarRec_PAL_strncpy(h->msg, "error resetting SpecInfo module", 200);
            ret = err;
        }
        if (h->f298 != 0) {
            err = FUN_0002b520(h->f298);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting pitch est. module", 200);
                ret = err;
            }
        }
        if (h->f284 != 0) {
            err = reset_gains(h->f284);
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error resetting NR and RAE module", 200);
                ret = err;
            }
        }
        err = reset_ramps(h->f22c);
        if (err != 0) {
            StarRec_PAL_strncpy(h->msg, "error resetting signal synthesis module", 200);
            ret = err;
        }
    }
    return ret;
}
