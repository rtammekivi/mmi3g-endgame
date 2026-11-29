/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fdelayed-branch */
/* asmtree-syms: memcpy=0x08047040 */
#include "a2dpconn.h"

struct a2dp_slot {
    void *active;
    void *fn;
    void *ctx;
};

struct a2dp_ep {
    char seid;
    int len;
    void *data;
    int f12;
};

extern int a2dp_sinkActive __asm__("d_083b6c68");
extern int a2dp_count[2] __asm__("d_083b6c70");
extern void *a2dp_sinkList __asm__("d_083b8b64");
extern void *a2dp_sinkItems __asm__("d_083b8b6c");
extern struct a2dp_slot *a2dp_sinkStreams __asm__("d_083b8b74");
extern void *a2dpconf_current __asm__("d_083b6c80");
extern void *a2dp_sinkCtrl __asm__("d_083b8b5c");

extern const char sec_a2dp[] __asm__("s_08385da4");
extern const char key_maxSource[] __asm__("s_08385db0");
extern const char fmt_audioSource[] __asm__("s_08385dc8");
extern const char str_sample[] __asm__("s_08385dd8");
extern const char str_frame[] __asm__("s_08385de0");
extern const char str_stream[] __asm__("s_08385de8");
extern const char str_direct[] __asm__("s_08385df0");
extern const char key_useInternal[] __asm__("s_08385df8");
extern const char key_features[] __asm__("s_08385e10");
extern const char key_additional[] __asm__("s_08385e2c");
extern const char str_yes[] __asm__("d_08385d7f+1");
extern const char str_defFeatures[] __asm__("s_08385d74");

int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out) __asm__("FUN_080484d0");
int StarRec_LL_init(void *list) __asm__("FUN_0804801c");
int StarRec_LL_deInit(void *list) __asm__("FUN_08046be0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int ConfigMgr_GetIntArrayItem(void *cfg, const char *sec, const char *key, unsigned int idx, int *val) __asm__("FUN_08047e78");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned i, char **s, unsigned int *len) __asm__("FUN_08048070");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
int ConfigMgr_GetValueString(void *cfg, const char *section, const char *key, char **value, unsigned int *len) __asm__("FUN_08048054");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
char *a2dp_strndup(const char *src, unsigned int n) __asm__("FUN_08203578");
int a2dp_freePtr(void *p) __asm__("FUN_082035c0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int a2dp_readFrequencies(void *cfg, const char *sec, struct a2dp_audioCfg *ep, const char *key) __asm__("FUN_081d9360");
int a2dp_sinkInit(struct a2dp_audioCfg *cfg, int count) __asm__("FUN_08204104");
int btaudio_decodeHex(const char *str, void **out, int *outLen) __asm__("FUN_082053e4");
int a2dp_addEndpoint(int type, struct a2dp_ep ep) __asm__("FUN_081d945c");

int a2dp_sinkProfileInit(void *ctrl) __asm__("FUN_081d95a4");

int a2dp_sinkProfileInit(void *ctrl)
{
    int ret = 0;
    int rv;
    struct a2dp_ep ep;
    char *useStr = 0;
    unsigned int len = 0;
    char *feat = 0;
    unsigned int count;
    int id;
    char *s;
    unsigned int l;
    char *dup = 0;
    int internal = 0;
    int r;
    int k;

    if (a2dp_sinkActive != 1) {
        if (a2dpconf_current == 0
                || Config_GetInt(a2dpconf_current, sec_a2dp, key_maxSource, 0, 0, 4, 0, &a2dp_count[1]) != 0) {
            ret = 5;
        } else if (a2dp_count[1] > 0) {
            if (ctrl == 0) {
                ret = 3;
            } else {
                a2dp_sinkCtrl = ctrl;
                if (StarRec_LL_init(&a2dp_sinkList) != 0 || StarRec_LL_init(&a2dp_sinkItems) != 0) {
                    ret = 5;
                } else {
                    {
                        void *cfg = a2dpconf_current;
                        const char *sec = sec_a2dp;
                        int n = a2dp_count[1];
                        char *s1;
                        unsigned int l1;
                        char *s2;
                        unsigned int l2;
                        char *s3;
                        unsigned int l3;
                        char *freq;
                        char *mode;
                        char *out;
                        struct a2dp_audioCfg *cfgs;
                        struct a2dp_audioCfg *c;
                        int i;
                        int ok;
                        int z;
                        unsigned int idx;

                        ok = 1;
                        s1 = 0;
                        l1 = 0;
                        mode = 0;
                        s2 = 0;
                        l2 = 0;
                        out = 0;
                        s3 = 0;
                        l3 = 0;
                        freq = 0;
                        cfgs = internStarRec_PAL_calloc(n + 1, sizeof(struct a2dp_audioCfg));
                again:
                        z = 0;
                        if (*(char *)&z != 0)
                            goto again;
                        c = cfgs;

                        for (i = ret; i < n; i++) {
                            idx = 0;
                            if (StarRec_PAL_sprintf(c->name, fmt_audioSource, i + 1) == 0)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f04) != 0)
                                ok = 0;
                            else if ((unsigned int)c->f04 > 15)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f08) != 0)
                                ok = 0;
                            else if ((unsigned int)c->f08 > 1)
                                ok = 0;
                            else if (ConfigMgr_GetValueStringElem(cfg, sec, c->name, idx++, &s1, &l1) != 0)
                                ok = 0;
                            else if (s1 == 0)
                                ok = 0;
                            else if ((mode = a2dp_strndup(s1, l1)) == 0)
                                ok = 0;
                            else if (StarRec_PAL_strncmp(mode, str_sample, 6) != 0 && StarRec_PAL_strncmp(mode, str_frame, 5) != 0)
                                ok = 0;
                            else if (StarRec_PAL_strcpy(c->f0c, mode) == 0)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f10) != 0)
                                ok = 0;
                            else if (c->f10 < -3 || c->f10 > 3)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f14) != 0)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f18) != 0)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f1c) != 0)
                                ok = 0;
                            else if (ConfigMgr_GetIntArrayItem(cfg, sec, c->name, idx++, &c->f20) != 0)
                                ok = 0;
                            else if (ConfigMgr_GetValueStringElem(cfg, sec, c->name, idx++, &s2, &l2) != 0)
                                ok = 0;
                            else if (s2 == 0)
                                ok = 0;
                            else if ((out = a2dp_strndup(s2, l2)) == 0)
                                ok = 0;
                            else if (StarRec_PAL_strncmp(out, str_stream, 7) != 0 && StarRec_PAL_strncmp(out, str_direct, 7) != 0)
                                ok = 0;
                            else if (StarRec_PAL_strncmp(out, str_stream, 7) == 0)
                                c->outMode = 1;
                            else if (StarRec_PAL_strncmp(out, str_direct, 7) == 0)
                                c->outMode = 0;
                            if (ConfigMgr_GetValueStringElem(cfg, sec, c->name, idx, &s3, &l3) != 0)
                                c->rates[0] = 0;
                            else if (s3 == 0 || (freq = a2dp_strndup(s3, l3)) == 0)
                                ok = 0;
                            else if (a2dp_readFrequencies(cfg, sec, c, freq) != 1)
                                ok = 0;
                            a2dp_freePtr(&freq);
                            a2dp_freePtr(&mode);
                            a2dp_freePtr(&out);
                            c++;
                        }
                        if (ok != 0 && a2dp_sinkInit(cfgs, n) != 0)
                            ok = 0;
                        rv = ok;
                    }
                    if (rv != 1) {
                        ret = 5;
                    } else {
                        a2dp_sinkStreams = internStarRec_PAL_calloc(a2dp_count[1], sizeof(struct a2dp_slot));
                        if (a2dp_sinkStreams == 0) {
                            ret = 4;
                            a2dp_count[1] = -1;
                        } else {
                            for (k = 0; k < a2dp_count[1]; k++) {
                                a2dp_sinkStreams[k].active = 0;
                                a2dp_sinkStreams[k].ctx = 0;
                                a2dp_sinkStreams[k].fn = 0;
                            }
                        }
                        if (ret == 0) {
                            if (ConfigMgr_GetValueStringDef(a2dpconf_current, sec_a2dp, key_useInternal, str_yes,
                                                            &useStr, &len) != 0) {
                                ret = 5;
                            } else {
                                dup = a2dp_strndup(useStr, len);
                                if (dup == 0) {
                                    ret = 5;
                                } else if (StarRec_PAL_strcmp(dup, str_yes) == 0) {
                                    internStarRec_PAL_free(dup);
                                    dup = 0;
                                    r = ConfigMgr_GetValueString(a2dpconf_current, sec_a2dp, key_features, &feat, &len);
                                    if (r != 0) {
                                        if (r == 9) {
                                            feat = (char *)str_defFeatures;
                                            len = StarRec_PAL_strlen(str_defFeatures);
                                            r = 0;
                                        }
                                    }
                                    if (r != 0) {
                                        ret = 5;
                                    } else {
                                        ep.seid = 0;
                                        ep.f12 = 1;
                                        dup = a2dp_strndup(feat, len);
                                        if (dup == 0)
                                            ret = 5;
                                        else if (btaudio_decodeHex(dup, &ep.data, &ep.len) == 0) {
                                            if (a2dp_addEndpoint(1, ep) != 0)
                                                ret = 5;
                                            else
                                                internal = 1;
                                        }
                                        if (dup != 0) {
                                            internStarRec_PAL_free(dup);
                                            dup = 0;
                                        }
                                    }
                                }
                                if (dup != 0) {
                                    internStarRec_PAL_free(dup);
                                    dup = 0;
                                }
                        if (ret == 0) {
                            count = 0;
                            r = ConfigMgr_GetArrayCount(a2dpconf_current, sec_a2dp, key_additional, &count);
                            if (r != 0) {
                                if (r == 9) {
                                    if (internal != 1)
                                        ret = 5;
                                } else {
                                    ret = 5;
                                }
                            } else if (count == 0) {
                                if (internal != 1)
                                    ret = 5;
                            } else if ((r = count & 1) != 1) {
                                int half = count >> 1;
                                for (k = 0; k < half; k++) {
                                    if (ConfigMgr_GetIntArrayItem(a2dpconf_current, sec_a2dp, key_additional, k * 2, &id) != 0
                                        || ConfigMgr_GetValueStringElem(a2dpconf_current, sec_a2dp, key_additional, k * 2 + 1, &s, &l) != 0) {
                                        ret = 5;
                                    } else {
                                        dup = a2dp_strndup(s, l);
                                        if (btaudio_decodeHex(dup, &ep.data, &ep.len) == 0) {
                                            ep.seid = id;
                                            ep.f12 = 0;
                                            if (a2dp_addEndpoint(1, ep) != 0)
                                                ret = 5;
                                        }
                                        if (dup != 0) {
                                            internStarRec_PAL_free(dup);
                                            dup = 0;
                                        }
                                    }
                                }
                            } else {
                                ret = 5;
                            }
                        }
                            }
                        }
                    }
                }
            }
        }
    } else {
        ret = 8;
    }
    if (ret == 0) {
        a2dp_sinkActive = 1;
    } else {
        a2dp_sinkActive = 0;
        if (dup != 0)
            internStarRec_PAL_free(dup);
        if (a2dp_sinkItems != 0)
            StarRec_LL_deInit(&a2dp_sinkItems);
        if (a2dp_sinkList != 0)
            StarRec_LL_deInit(&a2dp_sinkList);
    }
    return ret;
}
