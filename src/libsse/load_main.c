#include "sse.h"
#include "config.h"

unsigned StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned n);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);

extern const char g_sse_main[] __attribute__((visibility("hidden")));
extern const char g_phone_cfg[] __attribute__((visibility("hidden")));
extern const char g_phone_eq[] __attribute__((visibility("hidden")));
extern const char g_bsd_bad_ver[] __attribute__((visibility("hidden")));
extern const char g_bsd_bad_parse[] __attribute__((visibility("hidden")));

typedef struct {
    char *buf[4];
    int len[3];
    int configs;
    int eqs;
    char pad36[8];
    void *reader;
} Source;

typedef struct {
    short f0;
    short unknown;
    short skipped;
    char pad6[2];
    char *names[4];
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

extern int reader_open(void *r, char *buf, int len, int mode, char *name, int namelen);
extern void reader_reset(void *r);
extern int read_header(void *r, Header *hdr, char *buf, int size);
extern int skip_data(void *r);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *out, int n, char *types, int *vals, Record *rec);
extern int check_match(Config *tmp, Config *cfg, char *msg);
extern int read_table(void **out, unsigned type, unsigned d, int check, Record *rec);

#define OFF(base, f) ((int)((char *)&(tmp.f) - (char *)(base)))

static __inline__ __attribute__((always_inline)) int load_config(Config *cfg, char *name, int type, int count, char *msg, Record *rec)
{
    int ret = 0;
    void *tbl = 0;

    if (cfg == 0 || name == 0 || rec == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, "SSE_MAIN_Config") == 0) {
        Config tmp;
        Config *base = &tmp;
        char types[41];
        int vals[41];
        int n = 41;

        StarRec_PAL_memset(base, 0, sizeof(Config));
        switch (type) {
        case 5:
            n = 41;
            break;
        case 4:
            n = 38;
            break;
        case 3:
            n = 37;
            break;
        case 2:
            n = 36;
            break;
        case 1:
            n = 29;
            break;
        }
        switch (type) {
        case 5:
            set_type(38, 4, OFF(base, recvEq), types, vals);
            set_type(39, 4, OFF(base, recvEqMode), types, vals);
            set_type(40, 4, OFF(base, diag), types, vals);
        case 4:
            set_type(37, 4, OFF(base, recvBwe), types, vals);
        case 3:
            set_type(0, 3, OFF(base, f12), types, vals);
            set_type(1, 3, OFF(base, mics), types, vals);
            set_type(2, 3, OFF(base, rate), types, vals);
            set_type(3, 3, OFF(base, shift), types, vals);
            set_type(4, 3, OFF(base, highBand), types, vals);
            set_type(5, 4, OFF(base, mode), types, vals);
            set_type(6, 5, OFF(base, recvMask), types, vals);
            set_type(7, 4, OFF(base, recvLimiter), types, vals);
            set_type(8, 4, OFF(base, recvFilter), types, vals);
            set_type(9, 4, OFF(base, recvAgc), types, vals);
            set_type(10, 4, OFF(base, nr), types, vals);
            set_type(11, 4, OFF(base, aec), types, vals);
            set_type(12, 4, OFF(base, aecPos), types, vals);
            set_type(13, 4, OFF(base, res), types, vals);
            set_type(14, 4, OFF(base, lec), types, vals);
            set_type(15, 4, OFF(base, bf0), types, vals);
            set_type(16, 4, OFF(base, bf0Mode), types, vals);
            set_type(17, 4, OFF(base, cal0), types, vals);
            set_type(18, 4, OFF(base, cal0Mode), types, vals);
            set_type(19, 5, OFF(base, bf0Mask), types, vals);
            set_type(20, 4, OFF(base, bf1), types, vals);
            set_type(21, 4, OFF(base, bf1Mode), types, vals);
            set_type(22, 4, OFF(base, cal1), types, vals);
            set_type(23, 4, OFF(base, cal1Mode), types, vals);
            set_type(24, 5, OFF(base, bf1Mask), types, vals);
            set_type(25, 4, OFF(base, mixer), types, vals);
            set_type(26, 4, OFF(base, mixerMode), types, vals);
            set_type(27, 4, OFF(base, pitch), types, vals);
            set_type(28, 4, OFF(base, wind), types, vals);
            set_type(29, 4, OFF(base, windMode), types, vals);
            set_type(30, 4, OFF(base, agc), types, vals);
            set_type(31, 4, OFF(base, inFilter), types, vals);
            set_type(32, 4, OFF(base, outFilter), types, vals);
            set_type(33, 4, OFF(base, limiterMode), types, vals);
            set_type(34, 4, OFF(base, micNorm), types, vals);
            set_type(35, 4, OFF(base, hfe), types, vals);
            set_type(36, 4, OFF(base, hfeMode), types, vals);
            break;
        case 2:
            set_type(0, 3, OFF(base, f12), types, vals);
            set_type(1, 3, OFF(base, mics), types, vals);
            set_type(2, 3, OFF(base, rate), types, vals);
            set_type(3, 3, OFF(base, shift), types, vals);
            set_type(4, 3, -1, types, vals);
            set_type(5, 3, OFF(base, highBand), types, vals);
            set_type(6, 4, OFF(base, mode), types, vals);
            set_type(7, 5, OFF(base, recvMask), types, vals);
            set_type(8, 4, OFF(base, recvLimiter), types, vals);
            set_type(9, 4, OFF(base, recvFilter), types, vals);
            set_type(10, 4, OFF(base, recvAgc), types, vals);
            set_type(11, 4, OFF(base, nr), types, vals);
            set_type(12, 4, OFF(base, aec), types, vals);
            set_type(13, 4, OFF(base, aecPos), types, vals);
            set_type(14, 4, OFF(base, res), types, vals);
            set_type(15, 4, OFF(base, lec), types, vals);
            set_type(16, 4, OFF(base, bf0), types, vals);
            set_type(17, 4, OFF(base, bf0Mode), types, vals);
            set_type(18, 4, OFF(base, cal0), types, vals);
            set_type(19, 4, OFF(base, cal0Mode), types, vals);
            set_type(20, 5, OFF(base, bf0Mask), types, vals);
            set_type(21, 4, OFF(base, bf1), types, vals);
            set_type(22, 4, OFF(base, bf1Mode), types, vals);
            set_type(23, 4, OFF(base, cal1), types, vals);
            set_type(24, 4, OFF(base, cal1Mode), types, vals);
            set_type(25, 5, OFF(base, bf1Mask), types, vals);
            set_type(26, 4, OFF(base, mixer), types, vals);
            set_type(27, 4, OFF(base, mixerMode), types, vals);
            set_type(28, 4, OFF(base, pitch), types, vals);
            set_type(29, 4, OFF(base, wind), types, vals);
            set_type(30, 4, OFF(base, windMode), types, vals);
            set_type(31, 4, OFF(base, agc), types, vals);
            set_type(32, 4, OFF(base, inFilter), types, vals);
            set_type(33, 4, OFF(base, outFilter), types, vals);
            set_type(34, 4, OFF(base, limiterMode), types, vals);
            set_type(35, 4, OFF(base, micNorm), types, vals);
            break;
        case 1:
            set_type(0, 3, OFF(base, f12), types, vals);
            set_type(1, 3, OFF(base, mics), types, vals);
            set_type(2, 3, -1, types, vals);
            set_type(3, 3, OFF(base, rate), types, vals);
            set_type(4, 3, OFF(base, shift), types, vals);
            set_type(5, 3, -1, types, vals);
            set_type(6, 3, OFF(base, highBand), types, vals);
            set_type(7, 4, OFF(base, mode), types, vals);
            set_type(8, 4, -1, types, vals);
            set_type(9, 4, -1, types, vals);
            set_type(10, 4, OFF(base, nr), types, vals);
            set_type(11, 4, OFF(base, aec), types, vals);
            set_type(12, 4, OFF(base, aecPos), types, vals);
            set_type(13, 4, OFF(base, res), types, vals);
            set_type(14, 4, OFF(base, lec), types, vals);
            set_type(15, 4, OFF(base, bf0), types, vals);
            set_type(16, 4, OFF(base, bf0Mode), types, vals);
            set_type(17, 4, OFF(base, cal0), types, vals);
            set_type(18, 4, OFF(base, cal0Mode), types, vals);
            set_type(19, 4, OFF(base, bf1), types, vals);
            set_type(20, 4, OFF(base, bf1Mode), types, vals);
            set_type(21, 4, OFF(base, cal1), types, vals);
            set_type(22, 4, OFF(base, cal1Mode), types, vals);
            set_type(23, 4, OFF(base, mixer), types, vals);
            set_type(24, 4, OFF(base, pitch), types, vals);
            set_type(25, 4, OFF(base, wind), types, vals);
            set_type(26, 4, OFF(base, agc), types, vals);
            set_type(27, 4, OFF(base, inFilter), types, vals);
            set_type(28, 4, OFF(base, outFilter), types, vals);
            break;
        default:
            ret = 0x302;
            break;
        }
        if (ret == 0) {
            ret = call_1f750(&tmp, n, types, vals, rec);
            if (ret == 0) {
                ret = check_match(&tmp, cfg, msg);
                if (tmp.f12 != 0) cfg->f12 = tmp.f12;
                if (tmp.mics != 0) cfg->mics = tmp.mics;
                if (tmp.rate != 0) cfg->rate = tmp.rate;
                if (tmp.shift != 0) cfg->shift = tmp.shift;
                if (tmp.highBand != 0) cfg->highBand = tmp.highBand;
                if (tmp.mode != 0) cfg->mode = tmp.mode;
                if (tmp.recvMask != 0) cfg->recvMask = tmp.recvMask;
                if (tmp.recvLimiter != 0) cfg->recvLimiter = tmp.recvLimiter;
                if (tmp.recvFilter != 0) cfg->recvFilter = tmp.recvFilter;
                if (tmp.recvAgc != 0) cfg->recvAgc = tmp.recvAgc;
                if (tmp.nr != 0) cfg->nr = tmp.nr;
                if (tmp.aec != 0) cfg->aec = tmp.aec;
                if (tmp.aecPos != 0) cfg->aecPos = tmp.aecPos;
                if (tmp.res != 0) cfg->res = tmp.res;
                if (tmp.lec != 0) cfg->lec = tmp.lec;
                if (tmp.bf0 != 0) cfg->bf0 = tmp.bf0;
                if (tmp.bf0Mode != 0) cfg->bf0Mode = tmp.bf0Mode;
                if (tmp.cal0 != 0) cfg->cal0 = tmp.cal0;
                if (tmp.cal0Mode != 0) cfg->cal0Mode = tmp.cal0Mode;
                if (tmp.bf0Mask != 0) cfg->bf0Mask = tmp.bf0Mask;
                if (tmp.bf1 != 0) cfg->bf1 = tmp.bf1;
                if (tmp.bf1Mode != 0) cfg->bf1Mode = tmp.bf1Mode;
                if (tmp.cal1 != 0) cfg->cal1 = tmp.cal1;
                if (tmp.cal1Mode != 0) cfg->cal1Mode = tmp.cal1Mode;
                if (tmp.bf1Mask != 0) cfg->bf1Mask = tmp.bf1Mask;
                if (tmp.mixer != 0) cfg->mixer = tmp.mixer;
                if (tmp.mixerMode != 0) cfg->mixerMode = tmp.mixerMode;
                if (tmp.pitch != 0) cfg->pitch = tmp.pitch;
                if (tmp.wind != 0) cfg->wind = tmp.wind;
                if (tmp.windMode != 0) cfg->windMode = tmp.windMode;
                if (tmp.agc != 0) cfg->agc = tmp.agc;
                if (tmp.inFilter != 0) cfg->inFilter = tmp.inFilter;
                if (tmp.outFilter != 0) cfg->outFilter = tmp.outFilter;
                if (tmp.limiterMode != 0) cfg->limiterMode = tmp.limiterMode;
                if (tmp.micNorm != 0) cfg->micNorm = tmp.micNorm;
                if (tmp.hfe != 0) cfg->hfe = tmp.hfe;
                if (tmp.hfeMode != 0) cfg->hfeMode = tmp.hfeMode;
                if (tmp.recvBwe != 0) cfg->recvBwe = tmp.recvBwe;
                if (tmp.recvEq != 0) cfg->recvEq = tmp.recvEq;
                if (tmp.recvEqMode != 0) cfg->recvEqMode = tmp.recvEqMode;
                if (tmp.diag != 0) cfg->diag = tmp.diag;
            }
        }
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_PrototypeFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 0, rec);
        if (ret == 0) {
            cfg->synthFilter = tbl;
            cfg->micFilter = tbl;
            cfg->refFilter = tbl;
        }
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_AnalysisFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 0, rec);
        if (ret == 0) {
            cfg->micFilter = tbl;
            cfg->refFilter = tbl;
        }
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_MicAnalysisFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 0, rec);
        if (ret == 0)
            cfg->micFilter = tbl;
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_RefAnalysisFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 0, rec);
        if (ret == 0)
            cfg->refFilter = tbl;
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_SynthesisFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 0, rec);
        if (ret == 0)
            cfg->synthFilter = tbl;
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_InputFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 1, rec);
        if (ret == 0)
            cfg->inFilterData = tbl;
    } else if (StarRec_PAL_strcmp(name, "SSE_MAIN_OutputFilterFloat") == 0) {
        ret = read_table(&tbl, 6, count, 1, rec);
        if (ret == 0)
            cfg->outFilterData = tbl;
    } else
        ret = 0x118;
    return ret;
}

int load_main(Config *cfg, char *msg, SseMem *mem, Source *src, Stats *st)
{
    int ret = 0;
    int rc = 0x30b;

    if (src == 0 && st == 0)
        ret = 0x102;
    else if (src == 0 || st == 0 || cfg == 0 || msg == 0)
        ret = 0x101;
    else {
        Record rec;
        char name[200];
        int prefix_main;
        int len_cfg;
        int len_eq;
        int done;
        char **names;
        char **buf;
        int *len;
        Header *hdr;

        prefix_main = StarRec_PAL_strlen(g_sse_main);
        len_cfg = StarRec_PAL_strlen(g_phone_cfg);
        len_eq = StarRec_PAL_strlen(g_phone_eq);
        done = 0;
        names = st->names;
        buf = src->buf;
        len = src->len;
        hdr = &rec.hdr;
        rec.reader = src->reader;
        rec.mem = mem;
        while (*buf != 0 && !done) {
            char *data = *buf;
            int size = *len;

            if (ret == 0) {
                ret = reader_open(rec.reader, data, size, 0, *names, 64);
                (*names)[64] = 0;
                if (ret == 0) {
                    while (!done) {
                        rc = read_header(rec.reader, hdr, name, 171);
                        if (rc == 0) {
                            int type = hdr->type;
                            int count = hdr->count;

                            if (StarRec_PAL_strlen(name) == 0)
                                ret = 0x304;
                            else if (StarRec_PAL_strncmp(name, g_sse_main, prefix_main) == 0) {
                                ret = load_config(cfg, name, type, count, msg, &rec);
                                if (ret == 0x118)
                                    st->unknown++;
                            } else if (StarRec_PAL_strncmp(name, g_phone_cfg, len_cfg) == 0) {
                                src->configs += count;
                                ret = 0x118;
                            } else if (StarRec_PAL_strncmp(name, g_phone_eq, len_eq) == 0) {
                                src->eqs += count;
                                ret = 0x118;
                            } else
                                ret = 0x118;
                            switch (ret) {
                            case 0:
                                break;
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
                names++;
                done = 0;
            } else
                done = 1;
        }
    }
    if (rc != 0x30b && rc != 0)
        ret = rc;
    if (ret != 0 && StarRec_PAL_strlen(msg) == 0)
        StarRec_PAL_strcpy(msg, "Error processing main bsd parameters");
    return ret;
}
