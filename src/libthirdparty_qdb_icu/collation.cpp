#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>

typedef unsigned short UChar;
typedef int int32_t;
enum UErrorCode {
    U_USING_FALLBACK_WARNING = -128,
    U_USING_DEFAULT_WARNING = -127,
    U_ZERO_ERROR = 0,
    U_MISSING_RESOURCE_ERROR = 2,
    U_FILE_ACCESS_ERROR = 4
};

#define MAX(a, b) ((a) >= (b) ? (a) : (b))

extern "C" {
UChar *u_strFromUTF8_3_5(UChar *dest, int32_t destCapacity, int32_t *pDestLength,
                         const char *src, int32_t srcLength, UErrorCode *pErrorCode);
void u_setDataDirectory_3_5(const char *directory);
}

namespace icu_3_5 {
class Locale {
public:
    char data[156];
    Locale(const char *language, const char *country = 0, const char *variant = 0, const char *keywordsAndValues = 0);
    ~Locale();
};
class Collator {
public:
    enum ECollationStrength { PRIMARY = 0, SECONDARY = 1, TERTIARY = 2, QUATERNARY = 3, IDENTICAL = 15 };
    virtual ~Collator();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual int compare(const UChar *s1, int32_t l1, const UChar *s2, int32_t l2, UErrorCode &status) const;
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void setStrength(ECollationStrength newStrength);
    static Collator *createInstance(const Locale &loc, UErrorCode &err);
};
}
using namespace icu_3_5;

struct CollationCfg {
    int level;
    char *locale;
    bool locale_alloc;
    char *country;
    bool country_alloc;
    Collator *collator;
    char *datpath;
    bool datpath_alloc;
};

struct qdb_collation {
    const char *name;
    int encoding;
    void *arg;
    int (*compare)(void *, int, const void *, int, const void *);
    int (*setup)(void *, const void *, int, char **);
};

static int unicode_compare(void *arg, int len1, const void *s1, int len2, const void *s2);
static int unicode_setup(void *arg, const void *data, int nbytes, char **errmsg);

static pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;
extern "C" {
qdb_collation unicode = {
    "unicode", 1, (char *)&g_mutex + sizeof(g_mutex) + sizeof(qdb_collation), unicode_compare, unicode_setup
};
}
static CollationCfg g_cfg __attribute__((used)) = {
    4, (char *)"en", false, (char *)"GB", false, 0, (char *)"/app/bin/icudt35l.dat", false
};

static int g_icu_initialized;
static UChar buf2[256];
static UChar buf1[256];
static char cbuf2[256];
static char cbuf1[256];

static inline bool U_FAILURE(UErrorCode x)
{
    return x > U_ZERO_ERROR;
}

static int unicode_compare(void *arg, int len1, const void *s1, int len2, const void *s2)
{
    CollationCfg *cfg = (CollationCfg *)arg;
    bool alloc1 = false;
    bool alloc2 = false;
    int ret;

    if (cfg->collator == 0) {
        char *p1 = cbuf1;
        char *p2 = cbuf2;
        if (len1 > 255) {
            p1 = new char[len1 + 1];
            alloc1 = true;
        }
        if (len2 > 255) {
            p2 = new char[len2 + 1];
            alloc2 = true;
        }
        memcpy(p1, s1, len1);
        memcpy(p2, s2, len2);
        register int z __asm__("r10") = 0;
        p1[len1] = z;
        p2[len2] = z;
        ret = strcmp(p1, p2);
        if (alloc1) {
            delete[] p1;
        }
        if (alloc2) {
            delete[] p2;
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
        err1 = U_ZERO_ERROR;
        err2 = U_ZERO_ERROR;

        u_strFromUTF8_3_5(0, 0, &ulen1, (const char *)s1, len1, &err1);
        u_strFromUTF8_3_5(0, 0, &ulen2, (const char *)s2, len2, &err2);

        if (MAX(len1, ulen1) > 255) {
            int n = MAX(len1, ulen1) + 1;
            __asm__("" : "+r"(n));
            u1 = new UChar[n];
            alloc1 = true;
        }
        if (MAX(len2, ulen2) > 255) {
            int n = MAX(len2, ulen2) + 1;
            __asm__("" : "+r"(n));
            u2 = new UChar[n];
            alloc2 = true;
        }
        memcpy(u1, s1, len1);
        memcpy(u2, s2, len2);
        ((char *)u1)[len1] = 0;
        ((char *)u2)[len2] = 0;

        err1 = U_ZERO_ERROR;
        err2 = U_ZERO_ERROR;
        UChar *r1 = u_strFromUTF8_3_5(u1, MAX(ulen1, len1) + 1, &ulen1, (const char *)s1, len1, &err1);
        UChar *r2 = u_strFromUTF8_3_5(u2, MAX(ulen2, len2) + 1, &ulen2, (const char *)s2, len2, &err2);

        int f2;
        if (!r1 || !r2 || U_FAILURE(err1) || (f2 = U_FAILURE(err2), err2 > U_ZERO_ERROR)) {
            slogf(0x4e20, 6, "ICU_COLLATION: FirstError: (%d), SecondError: (%d)", err1, err2);
            memcpy(u1, s1, len1);
            memcpy(u2, s2, len2);
            ((char *)u1)[len1] = 0;
            ((char *)u2)[len2] = 0;
            ret = strcmp((const char *)s1, (const char *)s2);
        } else {
            UErrorCode err = (UErrorCode)f2;
            ret = cfg->collator->compare(u1, ulen1, u2, ulen2, err);
            if (U_FAILURE(err)) {
                slogf(0x4e20, 6, "ICU_COLLATION: ERROR Compare not successful, error code <%d>!", err);
            }
        }
        if (alloc1) {
            delete[] u1;
        }
        if (alloc2) {
            delete[] u2;
        }
        return ret;
    }
}

static inline void parse_params(CollationCfg *cfg, const void *data, int nbytes)
{
    char *tokens[] = { (char *)"locale", (char *)"country", (char *)"level", (char *)"datpath", 0 };
    char buf[nbytes];
    memcpy(buf, data, nbytes);
    buf[nbytes - 1] = 0;
    char *options = buf;
    char *value = 0;
    while (*options != '\0') {
        switch (getsubopt(&options, tokens, &value)) {
        case 0:
            if (cfg->locale_alloc)
                delete[] cfg->locale;
            cfg->locale = new char[strlen(value) + 1];
            cfg->locale_alloc = true;
            strcpy(cfg->locale, value);
            slogf(0x4e20, 6, "ICU_COLLATION: LOCALE: <%s>", cfg->locale);
            break;
        case 1:
            if (cfg->country_alloc)
                delete[] cfg->country;
            cfg->country = new char[strlen(value) + 1];
            cfg->country_alloc = true;
            strcpy(cfg->country, value);
            slogf(0x4e20, 6, "ICU_COLLATION: COUNTRY: <%s>", cfg->country);
            goto _fwd;
        case 2:
            cfg->level = atoi(value);
            slogf(0x4e20, 6, "ICU_COLLATION: LEVEL: <%d>", cfg->level);
            goto _fwd;
        case 3:
            if (cfg->datpath_alloc)
                delete[] cfg->datpath;
            cfg->datpath = new char[strlen(value) + 1];
            cfg->datpath_alloc = true;
            strcpy(cfg->datpath, value);
            slogf(0x4e20, 6, "ICU_COLLATION: ICU_FILE: <%s>", cfg->datpath);
            break;
        _fwd: {
            int _k = 0;
            if (_k) return;
            break;
        }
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

static inline void set_level(CollationCfg *c)
{
    if (c != 0 && c->collator != 0) {
        Collator::ECollationStrength strength;
        switch (c->level) {
        case 1: {
            register Collator::ECollationStrength _r __asm__("r5") = Collator::PRIMARY;
            __asm__("" : "+r"(_r));
            strength = _r;
            break;
        }
        case 2:
            strength = Collator::SECONDARY;
            break;
        case 3:
            __asm__("");
            __asm__("");
            strength = Collator::TERTIARY;
            break;
        default:
            strength = Collator::QUATERNARY;
            break;
        }
        c->collator->setStrength(strength);
        slogf(0x4e20, 6, "ICU_COLLATION: CollationKeyLevel set to: <%d>", c->level);
    }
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
        parse_params((CollationCfg *)arg, data, nbytes);
        CollationCfg *cfg = (CollationCfg *)arg;
        if (cfg != 0) {
            if (cfg->collator != 0) {
                delete cfg->collator;
                cfg->collator = 0;
            }
            Locale loc(cfg->locale, cfg->country, 0, 0);
            UErrorCode err = U_ZERO_ERROR;
            if (!g_icu_initialized) {
                init_icu(cfg->datpath);
            }
            cfg->collator = Collator::createInstance(loc, err);
            if (cfg->collator == 0) {
                slogf(0x4e20, 6, "ICU_COLLATION: ERROR could not create collator!");
            }
            if (U_FAILURE(err)) {
                slogf(0x4e20, 6, "ICU_COLLATION: ERROR Could not open dat file!");
            }
            if (err == U_FILE_ACCESS_ERROR) {
                slogf(0x4e20, 6, "ICU_COLLATION: Data file version is different to the ICU version!");
            }
            if (err == U_USING_DEFAULT_WARNING) {
                slogf(0x4e20, 6, "ICU_COLLATION: Default locale is used!");
            }
            if (err == U_USING_FALLBACK_WARNING) {
                slogf(0x4e20, 6, "ICU_COLLATION: Fallback locale is used!");
            }
            if (err == U_MISSING_RESOURCE_ERROR) {
                slogf(0x4e20, 6, "ICU_COLLATION: Required locale is not in resource available!");
            }
            if (U_FAILURE(err) && cfg->collator != 0) {
                delete cfg->collator;
                cfg->collator = 0;
            } else {
                set_level(cfg);
            }
        }
    }
    return 0;
}
