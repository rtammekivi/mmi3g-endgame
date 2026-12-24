#include "sse.h"

unsigned StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned n);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);

extern const char g_sse_prefix[] __attribute__((visibility("hidden")));
extern const char g_sse_main[] __attribute__((visibility("hidden")));
extern const char g_anal_mic[] __attribute__((visibility("hidden")));
extern const char g_anal_ref[] __attribute__((visibility("hidden")));
extern const char g_synth[] __attribute__((visibility("hidden")));
extern const char g_power[] __attribute__((visibility("hidden")));
extern const char g_spec[] __attribute__((visibility("hidden")));
extern const char g_noise[] __attribute__((visibility("hidden")));
extern const char g_aec[] __attribute__((visibility("hidden")));
extern const char g_nr[] __attribute__((visibility("hidden")));
extern const char g_jbf[] __attribute__((visibility("hidden")));
extern const char g_abf_driver[] __attribute__((visibility("hidden")));
extern const char g_abf_codriver[] __attribute__((visibility("hidden")));
extern const char g_fbf_driver[] __attribute__((visibility("hidden")));
extern const char g_fbf_codriver[] __attribute__((visibility("hidden")));
extern const char g_mixer[] __attribute__((visibility("hidden")));
extern const char g_pest[] __attribute__((visibility("hidden")));
extern const char g_agc[] __attribute__((visibility("hidden")));
extern const char g_wndb[] __attribute__((visibility("hidden")));
extern const char g_recv[] __attribute__((visibility("hidden")));
extern const char g_hfef[] __attribute__((visibility("hidden")));
extern const char g_phone[] __attribute__((visibility("hidden")));
extern const char g_phone_cfg[] __attribute__((visibility("hidden")));
extern const char g_phone_eq[] __attribute__((visibility("hidden")));
extern const char g_bsd_bad_ver[] __attribute__((visibility("hidden")));
extern const char g_bsd_bad_parse[] __attribute__((visibility("hidden")));

typedef struct {
    char pad0[14];
    unsigned short mics;
    char pad16[48];
    int f64;
    char pad68[12];
    int f80;
    char pad84[16];
    int f100;
    char pad104[16];
    int f120;
    char pad124[8];
    int f132;
    int f136;
    int f140;
    int f144;
    char pad148[20];
    int f168;
    char pad172[60];
    short recv;
    char pad234[6];
    short nr;
} Config;

typedef struct {
    char anal_mic[32];
    char anal_ref[32];
    char synth[60];
    char power[12];
    char spec[92];
    char noise[96];
    char nr[100];
    char aec[184];
    char jbf[24];
    char fbf_driver[152];
    char fbf_codriver[152];
    char abf_driver[72];
    char abf_codriver[72];
    char mixer[72];
    char pest[64];
    char agc[32];
    char wndb[44];
    char recv[96];
    char hfef[4];
} Params;

typedef struct {
    char *buf[4];
    int len[3];
    int configs;
    int eqs;
    char pad36[8];
    void *reader;
} Source;

typedef struct {
    char data[22];
} PhoneConfig;

typedef struct {
    char data[8];
} SendEq;

typedef struct {
    int nconfig;
    PhoneConfig **config;
    int neq;
    SendEq **eq;
} Phone;

typedef struct {
    short f0;
    short unknown;
    short skipped;
    char pad6[14];
    Phone phone;
} Stats;

typedef struct {
    int f0;
    int f4;
    int type;
    int pad12[3];
    int count;
    int pad28[2];
} Header;

typedef struct {
    Header hdr;
    void *reader;
    SseMem *mem;
} Record;

typedef int Handler(void *dst, char *name, int type, int count, Record *rec);

extern Handler init_types4;
extern Handler init_types5;
extern Handler init_types;
extern Handler init_types22;
extern Handler init_types20;
extern Handler init_types76;
extern Handler init_types28;
extern Handler init_types3;
extern Handler init_types10;
extern Handler init_types_dispatch;
extern Handler init_types16;
extern Handler init_types12;
extern Handler init_types14;
extern Handler init_types15;
extern Handler init_types_multi;
extern Handler init_types6;

static int mem_ptrs(SseMem *m, int n, void *out);
static int reader_open(void *r, char *buf, int len, int mode, char *name, int namelen);
static void reader_reset(void *r);
static int read_header(void *r, Header *hdr, char *buf, int size);
static int skip_data(void *r);
static void set_type(int i, int type, int val, char *types, int *vals);
static void set_type_ext(int i, int type, int val, char *types, int *vals);
static int call_1f85c(void *out, int n, char *types, int *vals, int size, Record *rec);

static __inline__ int has_prefix(char *s, const char *tag)
{
    return StarRec_PAL_strncmp(s, tag, StarRec_PAL_strlen(tag)) == 0;
}

static __inline__ int load_phone(Phone *t, int *nconfig, int *neq, char *name, int type, unsigned count, Record *rec)
{
    int ret = 0;

    if (t == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_phone_cfg) == 0) {
        if (t->config == 0)
            ret = 0x101;
        else if (type == 1) {
            char types[9];
            int vals[9];
            PhoneConfig *p = 0;

            set_type_ext(0, 25, 0, types, vals);
            types[1] = -10;
            set_type(2, 1, 11, types, vals);
            set_type(3, 0, 12, types, vals);
            set_type(4, 3, 14, types, vals);
            set_type(5, 1, 16, types, vals);
            set_type(6, 0, 17, types, vals);
            set_type(7, 3, 18, types, vals);
            set_type(8, 3, 20, types, vals);
            ret = call_1f85c(&p, 9, types, vals, 22, rec);
            if (ret == 0) {
                PhoneConfig *q = p;
                unsigned i;

                for (i = 0; i < count; i++) {
                    t->config[*nconfig] = q++;
                    (*nconfig)++;
                }
            }
        } else
            ret = 0x302;
    } else if (StarRec_PAL_strcmp(name, g_phone_eq) == 0) {
        SendEq *p = 0;

        if (t->eq == 0)
            ret = 0x101;
        else {
            switch (type) {
            case 2: {
                char types[3];
                int vals[3];

                set_type(0, 1, 0, types, vals);
                set_type_ext(1, 0, 1, types, vals);
                types[2] = -7;
                ret = call_1f85c(&p, 3, types, vals, 8, rec);
                break;
            }
            case 1: {
                char types[3];
                int vals[3];

                set_type(0, 1, 0, types, vals);
                set_type_ext(1, 1, 1, types, vals);
                types[2] = -7;
                ret = call_1f85c(&p, 3, types, vals, 8, rec);
                break;
            }
            default:
                ret = 0x302;
                break;
            }
            if (ret == 0) {
                SendEq *q = p;
                unsigned i;

                for (i = 0; i < count; i++) {
                    t->eq[*neq] = q++;
                    (*neq)++;
                }
            }
        }
    } else
        ret = 0x118;
    return ret;
}

int load_params(Config *cfg, Params *obj, char *msg, SseMem *mem, Source *src, Stats *st)
{
    int ret = 0;
    int rc = 0x30b;

    if (src == 0 || st == 0)
        ret = 0x102;
    else if (obj == 0 || msg == 0)
        ret = 0x101;
    else {
        if (src->configs > 0) {
            ret = mem_ptrs(mem, src->configs, &st->phone.config);
            st->phone.nconfig = src->configs;
        }
        if (ret == 0) {
            if (src->eqs > 0) {
                ret = mem_ptrs(mem, src->eqs, &st->phone.eq);
                st->phone.neq = src->eqs;
            }
            if (ret == 0) {
                Record rec;
                char stream[64];
                char name[200];
                int nconfig;
                int neq;
                int prefix;
                int prefix_main;
                char **buf;
                int *len;
                int done;
                Header *hdr;
                Phone *phone;

                prefix = StarRec_PAL_strlen(g_sse_prefix);
                prefix_main = StarRec_PAL_strlen(g_sse_main);
                buf = src->buf;
                len = src->len;
                done = 0;
                hdr = &rec.hdr;
                phone = &st->phone;
                nconfig = 0;
                neq = 0;
                rec.reader = src->reader;
                rec.mem = mem;
                while (*buf != 0 && !done) {
                    char *data = *buf;
                    int size = *len;

                    if (ret == 0) {
                        ret = reader_open(rec.reader, data, size, 0, stream, 64);
                        if (ret == 0) {
                            while (!done) {
                                rc = read_header(rec.reader, hdr, name, 171);
                                if (rc == 0) {
                                    Handler *handler = 0;
                                    int type = hdr->type;
                                    int count = hdr->count;
                                    void *dst = 0;

                                    if (StarRec_PAL_strncmp(name, g_sse_main, prefix_main) != 0) {
                                        if (StarRec_PAL_strncmp(name, g_sse_prefix, prefix) == 0) {
                                            char *tag = name + prefix;

                                            ret = 0x102;
                                            if (has_prefix(tag, g_anal_mic)) {
                                                handler = init_types4;
                                                dst = obj->anal_mic;
                                            } else if (has_prefix(tag, g_anal_ref)) {
                                                if (cfg->f64 != 1) {
                                                    handler = init_types4;
                                                    dst = obj->anal_ref;
                                                }
                                            } else if (has_prefix(tag, g_synth)) {
                                                handler = init_types5;
                                                dst = obj->synth;
                                            } else if (has_prefix(tag, g_power)) {
                                                handler = init_types;
                                                dst = obj->power;
                                            } else if (has_prefix(tag, g_spec)) {
                                                handler = init_types22;
                                                dst = obj->spec;
                                            } else if (has_prefix(tag, g_noise)) {
                                                handler = init_types20;
                                                dst = obj->noise;
                                            } else if (has_prefix(tag, g_aec)) {
                                                if (cfg->f64 != 1) {
                                                    handler = init_types76;
                                                    dst = obj->aec;
                                                }
                                            } else if (has_prefix(tag, g_nr)) {
                                                if (cfg->nr != 0) {
                                                    handler = init_types28;
                                                    dst = obj->nr;
                                                }
                                            } else if (has_prefix(tag, g_jbf)) {
                                                if (cfg->mics > 1) {
                                                    handler = init_types3;
                                                    dst = obj->jbf;
                                                }
                                            } else if (has_prefix(tag, g_abf_driver)) {
                                                if (cfg->mics > 1 && cfg->f80 != 1) {
                                                    handler = init_types10;
                                                    dst = obj->abf_driver;
                                                }
                                            } else if (has_prefix(tag, g_abf_codriver)) {
                                                if (cfg->mics > 1 && cfg->f100 != 1) {
                                                    handler = init_types10;
                                                    dst = obj->abf_codriver;
                                                }
                                            } else if (has_prefix(tag, g_fbf_driver)) {
                                                if (cfg->mics > 1 && cfg->f80 != 1) {
                                                    handler = init_types_dispatch;
                                                    dst = obj->fbf_driver;
                                                }
                                            } else if (has_prefix(tag, g_fbf_codriver)) {
                                                if (cfg->mics > 1 && cfg->f100 != 1) {
                                                    handler = init_types_dispatch;
                                                    dst = obj->fbf_codriver;
                                                }
                                            } else if (has_prefix(tag, g_mixer)) {
                                                if (cfg->mics > 1 && cfg->f120 != 1) {
                                                    handler = init_types16;
                                                    dst = obj->mixer;
                                                }
                                            } else if (has_prefix(tag, g_pest)) {
                                                if (cfg->f132 != 1) {
                                                    handler = init_types12;
                                                    dst = obj->pest;
                                                }
                                            } else if (has_prefix(tag, g_agc)) {
                                                if (cfg->f144 != 1) {
                                                    handler = init_types14;
                                                    dst = obj->agc;
                                                }
                                            } else if (has_prefix(tag, g_wndb)) {
                                                if (cfg->f136 != 1 && cfg->f140 != 2) {
                                                    handler = init_types15;
                                                    dst = obj->wndb;
                                                }
                                            } else if (has_prefix(tag, g_recv)) {
                                                if (cfg->recv != 0) {
                                                    handler = init_types_multi;
                                                    dst = obj->recv;
                                                }
                                            } else if (has_prefix(tag, g_hfef)) {
                                                if (cfg->f168 != 1) {
                                                    handler = init_types6;
                                                    dst = obj->hfef;
                                                }
                                            } else if (has_prefix(tag, g_phone))
                                                ret = load_phone(phone, &nconfig, &neq, name, type, count, &rec);
                                            else
                                                ret = 0x118;
                                            if (handler != 0)
                                                ret = handler(dst, name, type, count, &rec);
                                            if (ret == 0x118)
                                                st->unknown++;
                                            if (ret == 0x102)
                                                st->skipped++;
                                        } else {
                                            ret = 0x118;
                                            st->unknown++;
                                        }
                                    } else
                                        ret = 0x118;
                                    switch (ret) {
                                    case 0:
                                        break;
                                    case 0x102:
                                    case 0x118:
                                        rc = skip_data(rec.reader);
                                        if (rc != 0)
                                            done = 1;
                                        ret = 0;
                                        break;
                                    case 0x302:
                                        StarRec_PAL_strcpy(msg, g_bsd_bad_ver);
                                        StarRec_PAL_strcat(msg, name);
                                        done = 1;
                                        break;
                                    default:
                                        StarRec_PAL_strcpy(msg, g_bsd_bad_parse);
                                        StarRec_PAL_strcat(msg, name);
                                        done = 1;
                                        break;
                                    }
                                } else
                                    done = 1;
                            }
                        }
                    }
                    reader_reset(rec.reader);
                    if (rc == 0x30b && ret == 0) {
                        buf++;
                        len++;
                        done = 0;
                    } else
                        done = 1;
                }
            }
        }
    }
    if (rc != 0x30b && rc != 0)
        ret = rc;
    if (ret != 0 && StarRec_PAL_strlen(msg) == 0)
        StarRec_PAL_strcpy(msg, "Error processing submodule bsd parameters");
    return ret;
}
