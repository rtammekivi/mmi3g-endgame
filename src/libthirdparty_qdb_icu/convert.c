#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>

typedef unsigned short UChar;
typedef int int32_t;
typedef int UErrorCode;
struct UConverter;
struct UCharsetDetector;
struct UCharsetMatch;

void *_Znaj(unsigned int);
void _ZdaPv(void *);

void u_setDataDirectory_3_5(const char *directory);
struct UConverter *ucnv_open_3_5(const char *converterName, UErrorCode *err);
void ucnv_close_3_5(struct UConverter *converter);
int32_t ucnv_toUChars_3_5(struct UConverter *cnv, UChar *dest, int32_t destCapacity,
                          const char *src, int32_t srcLength, UErrorCode *pErrorCode);
int ucnv_compareNames_3_5(const char *name1, const char *name2);
char *u_strToUTF8_3_5(char *dest, int32_t destCapacity, int32_t *pDestLength,
                      const UChar *src, int32_t srcLength, UErrorCode *pErrorCode);

struct UCharsetDetector *ucsdet_open(UErrorCode *status);
void ucsdet_close(struct UCharsetDetector *ucsd);
void ucsdet_setText(struct UCharsetDetector *ucsd, const char *textIn, int32_t len, UErrorCode *status);
void ucsdet_setDeclaredEncoding(struct UCharsetDetector *ucsd, const char *encoding, int32_t length, UErrorCode *status);
const struct UCharsetMatch **ucsdet_detectAll(struct UCharsetDetector *ucsd, int32_t *matchesFound, UErrorCode *status);
const char *ucsdet_getName(const struct UCharsetMatch *ucsm, UErrorCode *status);
int32_t ucsdet_getConfidence(const struct UCharsetMatch *ucsm, UErrorCode *status);

struct ConvertCfg {
    char *fallbackEncoding;
    int fallback_alloc;
    int alwaysUseICU;
    char *forcedEncodings[20];
    unsigned char numForcedEncodings;
    int forced_alloc;
    char *datpath;
    int datpath_alloc;
    struct UConverter *converter;
    char currentEncoding[20];
};

static pthread_mutex_t g_conv_mutex = PTHREAD_MUTEX_INITIALIZER;
static struct ConvertCfg g_conv_cfg = {
    "ISO-8859-1",
    0,
    1,
    { "" },
    0,
    0,
    "/app/bin/icudt35l.dat",
    0,
    0,
    { 0 }
};

static int g_setup_done;
static UChar ubuf[1024];
static int g_fallback_used;

int convert_setup(const char *opts)
{
    _mutex_lock(&g_conv_mutex);
    slogf(0x4e20, 6, "ICU-CONVERSION: setup() called: <%s>", opts);

    if (g_conv_cfg.fallback_alloc == 1) {
        if (g_conv_cfg.fallbackEncoding)
            _ZdaPv(g_conv_cfg.fallbackEncoding);
    }
    g_conv_cfg.fallbackEncoding = "ISO-8859-1";
    g_conv_cfg.fallback_alloc = 0;
    g_conv_cfg.alwaysUseICU = 1;

    if (g_conv_cfg.forced_alloc == 1) {
        for (unsigned char i = 0; i < g_conv_cfg.numForcedEncodings; i++) {
            if (g_conv_cfg.forcedEncodings[i])
                _ZdaPv(g_conv_cfg.forcedEncodings[i]);
            g_conv_cfg.forcedEncodings[i] = 0;
        }
    }
    g_conv_cfg.numForcedEncodings = 0;
    g_conv_cfg.forced_alloc = 0;

    if (g_conv_cfg.datpath_alloc == 1) {
        if (g_conv_cfg.datpath)
            _ZdaPv(g_conv_cfg.datpath);
    }
    g_conv_cfg.datpath = "/app/bin/icudt35l.dat";
    g_conv_cfg.datpath_alloc = 0;

    {
        char *tokens[] = {
            "fallbackEncoding",
            "alwaysUseICU",
            "forcedEncoding",
            "datpath",
            0
        };
        int len = strlen(opts);
        char buf[len + 1];
        memcpy(buf, opts, len);
        buf[len] = 0;
        char *options = buf;
        char *value = 0;

        while (*options != '\0') {
            switch (getsubopt(&options, tokens, &value)) {
            case 0:
                g_conv_cfg.fallbackEncoding = (char *)_Znaj(strlen(value) + 1);
                g_conv_cfg.fallback_alloc = 1;
                strcpy(g_conv_cfg.fallbackEncoding, value);
                slogf(0x4e20, 6, "ICU-CONVERSION: FALLBACKENCODING: <%s>", g_conv_cfg.fallbackEncoding);
                break;
            case 1:
                g_conv_cfg.alwaysUseICU = (atoi(value) == 1);
                slogf(0x4e20, 6, "ICU-CONVERSION: ALWAYSUSEICU: <%s>",
                      g_conv_cfg.alwaysUseICU ? "TRUE" : "FALSE");
                break;
            case 2: {
                unsigned char idx = g_conv_cfg.numForcedEncodings;
                if (idx <= 19) {
                    g_conv_cfg.forcedEncodings[idx] = (char *)_Znaj(strlen(value) + 1);
                    g_conv_cfg.forced_alloc = 1;
                    strcpy(g_conv_cfg.forcedEncodings[idx], value);
                    slogf(0x4e20, 6, "ICU-CONVERSION: FORCEDENCODING #%d: <%s>",
                          idx, value);
                    g_conv_cfg.numForcedEncodings++;
                } else {
                    slogf(0x4e20, 6, "ICU-CONVERSION::Max. number of forcedEncodings already reached! <%s> ignored!",
                          value);
                }
                break;
            }
            case 3:
                g_conv_cfg.datpath = (char *)_Znaj(strlen(value) + 1);
                g_conv_cfg.datpath_alloc = 1;
                strcpy(g_conv_cfg.datpath, value);
                slogf(0x4e20, 6, "ICU-CONVERSION: ICU_FILE_PATH: <%s>", g_conv_cfg.datpath);
                break;
            }
        }
    }

    u_setDataDirectory_3_5(g_conv_cfg.datpath);
    g_setup_done = 1;
    _mutex_unlock(&g_conv_mutex);
    return 0;
}

static inline int find_forced_match(const struct UCharsetMatch **matches, char **forced,
                                    int matchesFound, int numForced)
{
    int best_conf = -1;
    int best_idx = numForced;
    int i = 0;
    UErrorCode err = 0;
    int matched_f = 0;
    for (; i < matchesFound; i++) {
        err = 0;
        const char *name = ucsdet_getName(matches[i], &err);
        if (err == 0 && name != 0) {
            int found = 0;
            for (int j = 0; j < numForced; j++) {
                if (ucnv_compareNames_3_5(forced[j], name) == 0) {
                    matched_f = j;
                    found = 1;
                    break;
                }
            }
            if (found == 1) {
                int conf = ucsdet_getConfidence(matches[i], &err);
                if (conf < best_conf)
                    break;
                if (conf > best_conf || (conf == best_conf && best_idx > matched_f)) {
                    best_conf = conf;
                    best_idx = matched_f;
                }
            }
        }
    }
    if (best_idx != numForced)
        return best_idx;
    return -1;
}

int convert_to_utf8(const char *src, char *dst, int src_len, int dst_len, const char *encoding)
{
    _mutex_lock(&g_conv_mutex);
    if (!g_setup_done) {
        slogf(0x4e20, 6, "ICU_CONVERSION: No previous setup()! Use default: <%s>",
              "fallbackEncoding=ISO-8859-1,alwaysUseICU=1,datpath=/app/bin/icudt35l.dat");
        u_setDataDirectory_3_5(g_conv_cfg.datpath);
        g_setup_done = 1;
    }

    int ret = 0;
    char enc_buf[20] = { 0 };

    if (src != 0 && dst != 0) {
        if (src_len != 0 && dst_len != 0) {
            memset(dst, 0, dst_len);
            if ((g_conv_cfg.alwaysUseICU == 1 || encoding == 0 || strlen(encoding) == 0)
                && g_conv_cfg.numForcedEncodings != 1
                && strcmp(encoding ? encoding : "", "utf16be") != 0
                && strcmp(encoding ? encoding : "", "utf16le") != 0
                && strcmp(encoding ? encoding : "", "utf8") != 0) {
                UErrorCode status = 0;
                int ok = 1;
                struct UCharsetDetector *csd = ucsdet_open(&status);
                if (g_conv_cfg.numForcedEncodings != 0 && g_conv_cfg.forcedEncodings[0] != 0) {
                    ucsdet_setDeclaredEncoding(csd, g_conv_cfg.forcedEncodings[0], -1, &status);
                }
                if (status == 0 && csd != 0) {
                    ucsdet_setText(csd, src, src_len, &status);
                    if (status == 0) {
                        int32_t matchesFound = 0;
                        const struct UCharsetMatch **matches = ucsdet_detectAll(csd, &matchesFound, &status);
                        if (status == 0 && matches != 0 && matchesFound > 0) {
                            int idx = -1;
                            if (g_conv_cfg.numForcedEncodings != 0) {
                                idx = find_forced_match(matches, g_conv_cfg.forcedEncodings,
                                                        matchesFound, g_conv_cfg.numForcedEncodings);
                            }
                            if (idx != -1) {
                                const char *enc = g_conv_cfg.forcedEncodings[idx];
                                strncpy(enc_buf, enc, 20);
                                int k;
                                for (k = 0; k < matchesFound; k++) {
                                    status = 0;
                                    const char *name = ucsdet_getName(matches[k], &status);
                                    if (ucnv_compareNames_3_5(enc, name) == 0)
                                        break;
                                }
                                ucsdet_getConfidence(matches[k], &status);
                                if (status != 0) {
                                    slogf(0x4e20, 6, "ICU_CONVERSION: Confidence could NOT be detected!");
                                }
                            } else {
                                strncpy(enc_buf, g_conv_cfg.fallbackEncoding, 20);
                            }
                        } else {
                            slogf(0x4e20, 6, "ICU_CONVERSION: Encoding could not be detected! ErrorCode <%d>, NrOfMatches <%d>, take FallbackEncoding <%s>",
                                  status, matchesFound, g_conv_cfg.fallbackEncoding);
                            strncpy(enc_buf, g_conv_cfg.fallbackEncoding, 20);
                        }
                    } else {
                        slogf(0x4e20, 6, "ICU_CONVERSION: Text to detect could not be set! ErrorCode <%d>", status);
                        ok = 0;
                    }
                    ucsdet_close(csd);
                } else {
                    slogf(0x4e20, 6, "ICU_CONVERSION: Detector could not be created! ErrorCode <%d>", status);
                    ok = 0;
                }
                if (!ok) {
                    errno = EILSEQ;
                    _mutex_unlock(&g_conv_mutex);
                    ret = -1;
                    return ret;
                }
            } else {
                if (encoding != 0 && strlen(encoding) != 0) {
                    strncpy(enc_buf, encoding, 20);
                }
            }

            if (g_conv_cfg.numForcedEncodings == 1) {
                if (g_conv_cfg.forcedEncodings[0] != 0) {
                    strncpy(enc_buf, g_conv_cfg.forcedEncodings[0], 20);
                }
            }

            UErrorCode cstatus = 0;
            if (g_conv_cfg.converter == 0 || ucnv_compareNames_3_5(g_conv_cfg.currentEncoding, enc_buf) != 0) {
                if (g_conv_cfg.converter != 0) {
                    ucnv_close_3_5(g_conv_cfg.converter);
                    g_conv_cfg.converter = 0;
                }
                strncpy(g_conv_cfg.currentEncoding, enc_buf, 20);
                g_conv_cfg.converter = ucnv_open_3_5(g_conv_cfg.currentEncoding, &cstatus);
                if (g_conv_cfg.converter == 0) {
                    slogf(0x4e20, 6, "ICU_CONVERSION: Converter <%s> could not be created, take fallback converter <%s>! ErrorCode <%d>",
                          g_conv_cfg.currentEncoding, g_conv_cfg.fallbackEncoding, cstatus);
                    strncpy(enc_buf, g_conv_cfg.fallbackEncoding, 20);
                    strncpy(g_conv_cfg.currentEncoding, g_conv_cfg.fallbackEncoding, 20);
                    cstatus = 0;
                    g_conv_cfg.converter = ucnv_open_3_5(g_conv_cfg.currentEncoding, &cstatus);
                    if (!g_fallback_used) {
                        g_fallback_used = 1;
                    }
                }
            }

            if (g_conv_cfg.converter != 0) {
                cstatus = 0;
                memset(ubuf, 0, 1024);
                int32_t ulen = ucnv_toUChars_3_5(g_conv_cfg.converter, ubuf, 1024, src, src_len, &cstatus) * 2;
                if (cstatus == 0) {
                    if (ulen <= 1024) {
                        int32_t utf8_len = 0;
                        u_strToUTF8_3_5(dst, dst_len, &utf8_len, ubuf, -1, &cstatus);
                        utf8_len = strlen(dst);
                        if (cstatus != 0) {
                            slogf(0x4e20, 6, "ICU_CONVERSION: Conversion to UTF8 failed! ErrorCode <%d>", cstatus);
                            ret = -1;
                            errno = EILSEQ;
                        }
                    } else {
                        ret = -1;
                        slogf(0x4e20, 6, "ICU_CONVERSION: The converted string does NOT fit into the buffer!");
                        errno = ENOMEM;
                    }
                } else {
                    ret = -1;
                    slogf(0x4e20, 6, "ICU_CONVERSION: Conversion to UChar failed! ErrorCode <%d>", cstatus);
                    errno = EILSEQ;
                }
            } else {
                slogf(0x4e20, 6, "ICU_CONVERSION: Fallback converter <%s> could not be created! ErrorCode <%d>",
                      g_conv_cfg.currentEncoding, cstatus);
                ret = -1;
                errno = ENOENT;
            }
        } else if (src_len == 0) {
            ret = -1;
            errno = EINVAL;
        } else if (dst_len == 0) {
            slogf(0x4e20, 6, "ICU_CONVERSION: Invalid output container! Conversion not possible!");
            ret = -1;
            errno = EINVAL;
        }
    } else {
        ret = -1;
        slogf(0x4e20, 6, "ICU_CONVERSION: Char-Conversion not possible! Input parameters invalid!");
        errno = EINVAL;
    }

    _mutex_unlock(&g_conv_mutex);
    return ret;
}
