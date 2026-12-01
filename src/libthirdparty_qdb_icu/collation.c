#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>

typedef unsigned short UChar;
typedef int int32_t;
typedef int UErrorCode;

#define MAX(a, b) ((a) >= (b) ? (a) : (b))

void *_Znaj(unsigned int);
void _ZdaPv(void *);
UChar *u_strFromUTF8_3_5(UChar *dest, int32_t destCapacity, int32_t *pDestLength,
                         const char *src, int32_t srcLength, UErrorCode *pErrorCode);
void u_setDataDirectory_3_5(const char *directory);

struct Locale { char data[156]; };
void _ZN7icu_3_56LocaleC1EPKcS2_S2_S2_(struct Locale *, const char *, const char *, const char *, const char *);
void _ZN7icu_3_56LocaleD1Ev(struct Locale *);
void *_ZN7icu_3_58Collator14createInstanceERKNS_6LocaleER10UErrorCode(const struct Locale *, UErrorCode *);

struct CollationCfg {
    int level;
    char *locale;
    int locale_alloc;
    char *country;
    int country_alloc;
    void *collator;
    char *datpath;
    int datpath_alloc;
};

struct qdb_collation {
    char *name;
    int encoding;
    void *arg;
    int (*compare)(void *, int, const void *, int, const void *);
    int (*setup)(void *, const void *, int, char **);
};

static int unicode_compare(void *arg, int len1, const void *s1, int len2, const void *s2);
static int unicode_setup(void *arg, const void *data, int nbytes, char **errmsg);

static pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;
static struct CollationCfg g_cfg;
struct qdb_collation unicode = {
    "unicode", 1, &g_cfg, unicode_compare, unicode_setup
};
static struct CollationCfg g_cfg = {
    4, "en", 0, "GB", 0, 0, "/app/bin/icudt35l.dat", 0
};

static int g_icu_initialized;
static UChar buf2[256];
static UChar buf1[256];
static char cbuf2[256];
static char cbuf1[256];

static inline int U_FAILURE(UErrorCode x)
{
    return x > 0;
}

static inline void del_arr(void *p)
{
    if (p)
        _ZdaPv(p);
}

static int unicode_compare(void *arg, int len1, const void *s1, int len2, const void *s2)
{
    struct CollationCfg *cfg = (struct CollationCfg *)arg;
    int alloc1 = 0;
    int alloc2 = 0;
    int ret;

    if (cfg->collator == 0) {
        char *p1 = cbuf1;
        char *p2 = cbuf2;
        if (len1 > 255) {
            p1 = (char *)_Znaj(len1 + 1);
            alloc1 = 1;
        }
        if (len2 > 255) {
            p2 = (char *)_Znaj(len2 + 1);
            alloc2 = 1;
        }
        memcpy(p1, s1, len1);
        memcpy(p2, s2, len2);
        register int z __asm__ ("r10") = 0;
        p1[len1] = z;
        p2[len2] = z;
        ret = strcmp(p1, p2);
        if (alloc1) {
            del_arr(p1);
        }
        if (alloc2) {
            del_arr(p2);
        }
        return ret;
    } else {
        UErrorCode err1;
        int32_t ulen1;
        UErrorCode err2;
        int32_t ulen2;
        UChar *u1 = buf1;
        UChar *u2 = buf2;

        ulen1 = 0;
        ulen2 = 0;
        err1 = 0;
        err2 = 0;

        u_strFromUTF8_3_5(0, 0, &ulen1, (const char *)s1, len1, &err1);
        u_strFromUTF8_3_5(0, 0, &ulen2, (const char *)s2, len2, &err2);

        if (MAX(len1, ulen1) > 255) {
            u1 = (UChar *)({ int n = MAX(len1, ulen1) + 1; __asm__ ("" : "+r" (n)); _Znaj(n * 2); });
            alloc1 = 1;
        }
        if (MAX(len2, ulen2) > 255) {
            u2 = (UChar *)({ int n = MAX(len2, ulen2) + 1; __asm__ ("" : "+r" (n)); _Znaj(n * 2); });
            alloc2 = 1;
        }
        memcpy(u1, s1, len1);
        memcpy(u2, s2, len2);
        ((char *)u1)[len1] = 0;
        ((char *)u2)[len2] = 0;

        err1 = 0;
        err2 = 0;
        UChar *r1 = u_strFromUTF8_3_5(u1, MAX(ulen1, len1) + 1, &ulen1, (const char *)s1, len1, &err1);
        UChar *r2 = u_strFromUTF8_3_5(u2, MAX(ulen2, len2) + 1, &ulen2, (const char *)s2, len2, &err2);

        if (!r1 || !r2 || U_FAILURE(err1) || U_FAILURE(err2)) {
            slogf(0x4e20, 6, "ICU_COLLATION: FirstError: (%d), SecondError: (%d)", err1, err2);
            memcpy(u1, s1, len1);
            memcpy(u2, s2, len2);
            ((char *)u1)[len1] = 0;
            ((char *)u2)[len2] = 0;
            ret = strcmp((const char *)s1, (const char *)s2);
        } else {
            UErrorCode err = 0;
            void *col = cfg->collator;
            int (**vt)(void *, const UChar *, int32_t, const UChar *, int32_t, UErrorCode *) =
                (int (**)(void *, const UChar *, int32_t, const UChar *, int32_t, UErrorCode *))(*(void ***)col);
            ret = vt[11](col, u1, ulen1, u2, ulen2, &err);
            if (U_FAILURE(err)) {
                slogf(0x4e20, 6, "ICU_COLLATION: ERROR Compare not successful, error code <%d>!", err);
            }
        }
        if (alloc1) {
            del_arr(u1);
        }
        if (alloc2) {
            del_arr(u2);
        }
        return ret;
    }
}

static inline void parse_params(struct CollationCfg *cfg, const void *data, int nbytes)
{
    char *tokens[] = { "locale", "country", "level", "datpath", 0 };
    char buf[nbytes];
    memcpy(buf, data, nbytes);
    buf[nbytes - 1] = 0;
    char *options = buf;
    char *value = 0;
    while (*options != '\0') {
        switch (getsubopt(&options, tokens, &value)) {
        case 0:
            if (cfg->locale_alloc)
                del_arr(cfg->locale);
            cfg->locale = (char *)_Znaj(strlen(value) + 1);
            cfg->locale_alloc = 1;
            strcpy(cfg->locale, value);
            slogf(0x4e20, 6, "ICU_COLLATION: LOCALE: <%s>", cfg->locale);
            break;
        case 1:
            if (cfg->country_alloc)
                del_arr(cfg->country);
            cfg->country = (char *)_Znaj(strlen(value) + 1);
            cfg->country_alloc = 1;
            strcpy(cfg->country, value);
            slogf(0x4e20, 6, "ICU_COLLATION: COUNTRY: <%s>", cfg->country);
            break;
        case 3:
            if (cfg->datpath_alloc)
                del_arr(cfg->datpath);
            cfg->datpath = (char *)_Znaj(strlen(value) + 1);
            cfg->datpath_alloc = 1;
            strcpy(cfg->datpath, value);
            slogf(0x4e20, 6, "ICU_COLLATION: ICU_FILE: <%s>", cfg->datpath);
            break;
        case 2:
            cfg->level = atoi(value);
            slogf(0x4e20, 6, "ICU_COLLATION: LEVEL: <%d>", cfg->level);
            break;
        }
    }
}

static inline void init_icu(const char *path)
{
    _mutex_lock(&g_mutex);
    if (!g_icu_initialized) {
        u_setDataDirectory_3_5(path);
        g_icu_initialized = 1;
    }
    _mutex_unlock(&g_mutex);
    pthread_mutex_destroy(&g_mutex);
}

static int unicode_setup(void *arg, const void *data, int nbytes, char **errmsg)
{
    if (data == 0 || nbytes == 0) {
        slogf(0x4e20, 6, "ICU_COLLATION: Initialization!");
        return 0;
    }
    if (data != 0 && nbytes > 0) {
        char tmp[nbytes];
        memcpy(tmp, data, nbytes);
        tmp[nbytes - 1] = 0;
        slogf(0x4e20, 6, "ICU_COLLATION: New parameter set: <%s>", tmp);
        parse_params((struct CollationCfg *)arg, data, nbytes);
        if (arg != 0) {
            struct CollationCfg *cfg = (struct CollationCfg *)arg;
            if (cfg->collator != 0) {
                void (**vt)(void *) = (void (**)(void *))(*(void ***)cfg->collator);
                vt[1](cfg->collator);
                cfg->collator = 0;
            }
            struct Locale loc;
            _ZN7icu_3_56LocaleC1EPKcS2_S2_S2_(&loc, cfg->locale, cfg->country, 0, 0);
            UErrorCode err = 0;
            if (!g_icu_initialized) {
                init_icu(cfg->datpath);
            }
            cfg->collator = _ZN7icu_3_58Collator14createInstanceERKNS_6LocaleER10UErrorCode(&loc, &err);
            if (cfg->collator == 0) {
                slogf(0x4e20, 6, "ICU_COLLATION: ERROR could not create collator!");
            }
            if (U_FAILURE(err)) {
                slogf(0x4e20, 6, "ICU_COLLATION: ERROR Could not open dat file!");
            }
            if (err == 4) {
                slogf(0x4e20, 6, "ICU_COLLATION: Data file version is different to the ICU version!");
            }
            if (err == -127) {
                slogf(0x4e20, 6, "ICU_COLLATION: Default locale is used!");
            }
            if (err == -128) {
                slogf(0x4e20, 6, "ICU_COLLATION: Fallback locale is used!");
            }
            if (err == 2) {
                slogf(0x4e20, 6, "ICU_COLLATION: Required locale is not in resource available!");
            }
            if (U_FAILURE(err)) {
                if (cfg->collator != 0) {
                    void (**vt)(void *) = (void (**)(void *))(*(void ***)cfg->collator);
                    vt[1](cfg->collator);
                    cfg->collator = 0;
                }
            }
            if (cfg != 0 && cfg->collator != 0) {
                int strength;
                switch (cfg->level) {
                case 1: strength = 0; break;
                case 2: strength = 1; break;
                case 3: strength = 2; break;
                default: strength = 3; break;
                }
                (*(void (**)(void *, int))((char *)(*(void ***)cfg->collator) + 68))(cfg->collator, strength);
                slogf(0x4e20, 6, "ICU_COLLATION: CollationKeyLevel set to: <%d>", cfg->level);
            }
            _ZN7icu_3_56LocaleD1Ev(&loc);
        }
    }
    return 0;
}
