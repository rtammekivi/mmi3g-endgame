#include "pdi.h"

typedef enum PDICharset {
    PDI_CHARSET_ASCII = 0,
    PDI_CHARSET_UTF8 = 1,
    PDI_CHARSET_UTF16 = 2,
    PDI_CHARSET_ISO_8859_1 = 3,
    PDI_CHARSET_ISO_8859_5 = 4,
    PDI_CHARSET_ISO_8859_7 = 5,
    PDI_CHARSET_ISO_8859_9 = 6,
    PDI_CHARSET_ISO_8859_15 = 7,
    PDI_CHARSET_SHIFT_JIS = 8,
    PDI_CHARSET_NONE = 9
} PDICharset;

typedef enum PDIEncoding {
    PDI_ENCODING_7BIT = 1,
    PDI_ENCODING_8BIT = 2,
    PDI_ENCODING_QP = 3,
    PDI_ENCODING_BASE64 = 4,
    PDI_ENCODING_NONE = 5
} PDIEncoding;

typedef struct PDIInterface {
    void *fn[10];
} PDIInterface;

typedef struct PDIInfo {
    int field[6];
} PDIInfo;

typedef struct PDIStatus {
    int result;
    int bytes;
    int cards;
    int cals;
    int notes;
    int calls;
    int errors;
    const char *text;
    int current;
    int unknown;
    int open;
    int begin;
    int fill;
    int pos;
} PDIStatus;

typedef struct PDIValue {
    int type;
    char *name;
    int namelen;
    char *text;
    int len;
    struct PDIValue *next;
} PDIValue;

typedef enum PDIElementType {
    PDI_ELEM_NONE = -1,
    PDI_ELEM_0 = 0
} PDIElementType;

typedef struct PDIEntry {
    PDIElementType type;
    char *ptr;
    int len;
    int flag;
} PDIEntry;

typedef struct PDIList {
    int count;
    PDIEntry e[10];
} PDIList;

typedef struct PDIProp {
    int id;
    char *group;
    int prop;
    int *list;
    int charset;
    int encoding;
    PDIList *value;
} PDIProp;

typedef struct PDINode {
    char *group;
    int grouplen;
    int prop;
    char *name;
    int namelen;
    PDIValue *values;
    char *text;
    int len;
    struct PDINode *next;
} PDINode;

typedef struct PDIContext {
    unsigned char flags[0xbc];
    char buf[0x800];
    int pad8bc;
    int fill;
    int charset;
    int encoding;
    int state8cc;
    int state8d0;
    int state8d4;
    char name[0x200];
    char pad_ad8;
    char value[0x800];
    char pad12d9[3];
    int state12dc;
    int state12e0;
    int state12e4;
    char group[0x40];
    int state1328;
    int state132c;
    PDINode *nodes;
    PDINode *lastnode;
    PDINode **lastlink;
    PDINode **nextlink;
    char param[0x40];
    PDICharset state1380;
    PDIEncoding state1384;
    char pad1388[0x40];
    int list[10];
    PDIList values;
    PDIStatus status;
    void *user;
    void *callback;
    PDIProp cur;
} PDIContext;

typedef struct PDIProperty {
    int id;
    const char *name;
    int len;
    void (*hook)(void);
} PDIProperty;

typedef struct PDIParam {
    int id;
    const char *name;
    int len;
} PDIParam;

typedef struct PDIObject {
    int id;
    const char *name;
    int len;
} PDIObject;

int PDI_Init(void);
static int PDI_ParseLines(PDIContext *ctx, int state, char *buf, int fill, PDINode **tok, char **pos, int *len);

typedef int (*PDICallback)(void *user, PDIProp *prop);

int PDI_Utf8Length(const char *text) __attribute__((visibility("hidden")));
char *PDI_Utf8CopyChars(char *dst, const char *src, unsigned int chars) __attribute__((visibility("hidden")));
int PDI_Utf8IsValid(const char *text) __attribute__((visibility("hidden")));
int PDI_Latin1ToUtf8To(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_GreekToUtf8To(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_Latin9ToUtf8To(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_QpLatin1DecodeTo(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_QpLatin9DecodeTo(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_QpDecodeTo(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_QpSjisDecodeTo(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_SjisToUtf8To(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));
int PDI_Utf16ToUtf8To(const char *src, int len, char *dst, unsigned int size) __attribute__((visibility("hidden")));

static const PDIInterface pdi_none = { { 0 } };

const char *PDIParser_GetVersion(void)
{
    return "2.0.10";
}

int PDI_Status(PDIContext *ctx, PDIProp *node, PDIStatus *st, int tok, int len, int mode);

static int PDI_Create(void *const user, void *const callback, void *const unused, const unsigned int charset, const unsigned int encoding, PDIContext **const out);
static int PDI_Destroy(PDIContext **pp);
static int PDI_Reset(PDIContext *ctx);
static int PDI_Parse(PDIContext *ctx, const char *data, int size);
static int PDI_GetInfo(PDIContext *ctx, PDIInfo *info);
static int PDI_PropertyId(const char *name, int *id);
static int PDI_PropertyName(int id, const char **name);
static int PDI_ParamId(const char *name, int *id);
static int PDI_ParamName(int id, const char **name);
static int PDI_InList(int id, const int *list);
static PDIProperty *PDI_Properties(void);
static PDIParam *PDI_Params(void);

static PDIInterface pdi_interface = { {
    PDI_Create, PDI_Destroy, PDI_Reset, PDI_Parse, PDI_GetInfo,
    PDI_PropertyId, PDI_PropertyName, PDI_ParamId, PDI_ParamName, PDI_InList,
} };

PDIInterface PDIParser_GetInterface(const char *version, int *ok)
{
    PDIInterface iface = pdi_none;

    if (version != NULL && ok != NULL) {
        int compatible;
        int major = 0;
        int minor = 0;
        int patch = 0;
        int my_major = 0;
        int my_minor = 0;
        int my_patch = 0;

        if (version == NULL) {
            compatible = 0;
        } else {
            compatible = StarRec_PAL_sscanf(version, "%d.%d.%d", &major, &minor, &patch) == 3;
            if (StarRec_PAL_sscanf("2.0.10", "%d.%d.%d", &my_major, &my_minor, &my_patch) != 3)
                compatible = 0;
            if (major != my_major)
                compatible = 0;
            if (minor > my_minor)
                compatible = 0;
        }
        if (compatible) {
            *ok = 1;
            iface = pdi_interface;
        } else {
            *ok = 0;
            iface = pdi_none;
        }
    }
    return iface;
}

static int PDI_Reset(PDIContext *ctx)
{
    int ret = 0;

    if (ctx == NULL) {
        ret = -2;
    } else {
        StarRec_PAL_memset(ctx->buf, 0, 0x800);
        ctx->fill = 0;
        ctx->state8cc = 0;
        ctx->state8d0 = 0;
        ctx->state8d4 = 0;
        StarRec_PAL_memset(ctx->name, 0, 0x200);
        StarRec_PAL_memset(ctx->value, 0, 0x800);
        ctx->state12dc = 0;
        ctx->state12e0 = 0;
        ctx->state12e4 = 0;
        StarRec_PAL_memset(ctx->group, 0, 0x40);
        ctx->state1328 = -1;
        ctx->state132c = -1;
        ctx->nodes = NULL;
        ctx->lastnode = NULL;
        ctx->lastlink = NULL;
        ctx->nextlink = NULL;
        StarRec_PAL_memset(ctx->param, 0, 0x40);
        ctx->state1380 = 9;
        ctx->state1384 = 5;
        StarRec_PAL_memset(ctx->list, -1, 0x28);
        StarRec_PAL_memset(&ctx->values, 0, sizeof(PDIList));
        ctx->values.count = 0;
        StarRec_PAL_memset(&ctx->cur, 0, sizeof(PDIProp));
        ctx->cur.group = NULL;
        ctx->cur.prop = -1;
        ctx->cur.list = NULL;
        ctx->cur.value = NULL;
        ctx->status.result = 0;
        ctx->status.bytes = 0;
        ctx->status.cards = 0;
        ctx->status.cals = 0;
        ctx->status.notes = 0;
        ctx->status.calls = 0;
        ctx->status.errors = 0;
        ctx->status.text = "";
        ctx->status.current = 0;
        ctx->status.unknown = 0;
        ctx->status.open = 0;
        ctx->status.begin = -1;
        ctx->status.fill = 0;
        ctx->status.pos = 0;
    }
    return ret;
}

static PDIObject pdi_objects[] = {
    { 1, "VCARD", 5 },
    { 2, "VCALENDAR", 9 },
    { 3, "VNOTE", 5 },
    { 4, "VTODO", 5 },
    { 5, "VEVENT", 6 },
    { 6, NULL, 0 },
};

static PDIParam pdi_params[] = {
    { 0, "VALUE", 0 },
    { 1, "ENCODING", 0 },
    { 2, "CHARSET", 0 },
    { 3, "LANGUAGE", 0 },
    { 4, "CONTEXT", 0 },
    { 5, "TYPE", 0 },
    { 6, "US-ASCII", 0 },
    { 7, "UTF-8", 0 },
    { 8, "UTF-16", 0 },
    { 9, "ISO-8859-1", 0 },
    { 10, "ISO-8859-5", 0 },
    { 11, "ISO-8859-7", 0 },
    { 12, "ISO-8859-9", 0 },
    { 13, "ISO-8859-15", 0 },
    { 14, "SHIFT_JIS", 0 },
    { 15, "7BIT", 0 },
    { 16, "8BIT", 0 },
    { 17, "QUOTED-PRINTABLE", 0 },
    { 18, "BASE64", 0 },
    { 19, "DATE", 0 },
    { 20, "URI", 0 },
    { 21, "URL", 0 },
    { 22, "PREF", 0 },
    { 23, "WORK", 0 },
    { 24, "HOME", 0 },
    { 25, "VOICE", 0 },
    { 26, "FAX", 0 },
    { 27, "MSG", 0 },
    { 28, "CELL", 0 },
    { 29, "PAGER", 0 },
    { 30, "BBS", 0 },
    { 31, "MODEM", 0 },
    { 32, "CAR", 0 },
    { 33, "ISDN", 0 },
    { 34, "VIDEO", 0 },
    { 35, "PCS", 0 },
    { 36, "DOM", 0 },
    { 37, "INTL", 0 },
    { 38, "POSTAL", 0 },
    { 39, "PARCEL", 0 },
    { 40, "AOL", 0 },
    { 41, "APPLELINK", 0 },
    { 42, "ATTMAIL", 0 },
    { 43, "CIS", 0 },
    { 44, "EWORLD", 0 },
    { 45, "INTERNET", 0 },
    { 46, "IBMMAIL", 0 },
    { 47, "MCIMAIL", 0 },
    { 48, "POWERSHARE", 0 },
    { 49, "PRODIGY", 0 },
    { 50, "TLX", 0 },
    { 51, "X400", 0 },
    { 52, "GIF", 0 },
    { 53, "CGM", 0 },
    { 54, "WMF", 0 },
    { 55, "BMP", 0 },
    { 56, "MET", 0 },
    { 57, "PMB", 0 },
    { 58, "DIB", 0 },
    { 59, "PICT", 0 },
    { 60, "TIFF", 0 },
    { 61, "PDF", 0 },
    { 62, "PS", 0 },
    { 63, "JPEG", 0 },
    { 64, "QTIME", 0 },
    { 65, "MPEG", 0 },
    { 66, "MPEG2", 0 },
    { 67, "AVI", 0 },
    { 68, "WAVE", 0 },
    { 69, "AIFF", 0 },
    { 70, "PCM", 0 },
    { 71, "X509", 0 },
    { 72, "PGP", 0 },
    { 73, "TEXT", 0 },
    { 74, "IMAGE", 0 },
    { 75, "AUDIO", 0 },
    { 76, "VIDEO", 0 },
    { 77, "APPLICATION", 0 },
    { 78, "MESSAGE", 0 },
    { 79, "MULTIPART", 0 },
    { 80, "MISSED", 0 },
    { 81, "RECEIVED", 0 },
    { 82, "DIALED", 0 },
    { 83, "X-IRMC-N", 0 },
    { 84, "X-IRMC-ORG", 0 },
    { 85, NULL, 0 },
};

static PDIProperty pdi_properties[] = {
    { 0, "BEGIN", 0, 0 },
    { 1, "END", 0, 0 },
    { 2, "NAME", 0, 0 },
    { 3, "PROFILE", 0, 0 },
    { 4, "SOURCE", 0, 0 },
    { 5, "VERSION", 0, 0 },
    { 6, "N", 0, 0 },
    { 7, "FN", 0, 0 },
    { 8, "NICKNAME", 0, 0 },
    { 9, "TEL", 0, 0 },
    { 10, "CLASS", 0, 0 },
    { 11, "GEO", 0, 0 },
    { 12, "BDAY", 0, 0 },
    { 13, "TITLE", 0, 0 },
    { 14, "ROLE", 0, 0 },
    { 15, "ORG", 0, 0 },
    { 16, "ADR", 0, 0 },
    { 17, "LABEL", 0, 0 },
    { 18, "EMAIL", 0, 0 },
    { 19, "MAILER", 0, 0 },
    { 20, "TZ", 0, 0 },
    { 21, "SORT-STRING", 0, 0 },
    { 22, "CATEGORIES", 0, 0 },
    { 23, "AGENT", 0, 0 },
    { 24, "COMMENT", 0, 0 },
    { 25, "NOTE", 0, 0 },
    { 26, "PRODID", 0, 0 },
    { 27, "URL", 0, 0 },
    { 28, "REV", 0, 0 },
    { 29, "UID", 0, 0 },
    { 30, "SOUND", 0, 0 },
    { 31, "PHOTO", 0, 0 },
    { 32, "LOGO", 0, 0 },
    { 33, "KEY", 0, 0 },
    { 34, "X-CLASS", 0, 0 },
    { 35, "X-IRMC-LUID", 0, 0 },
    { 36, "X-IRMC-CALL-DATETIME", 0, 0 },
    { 37, "X-", 0, 0 },
    { 38, "MESSAGE-ID", 0, 0 },
    { 39, "MIME-VERSION", 0, 0 },
    { 40, "CONTENT-TYPE", 0, 0 },
    { 41, "CONTENT-TRANSFER-ENCODING", 0, 0 },
    { 42, "CONTENT-ID", 0, 0 },
    { 43, "CONTENT-DESCRIPTION", 0, 0 },
    { 44, "CONTENT-DISPOSITION", 0, 0 },
    { 45, "\0", 0, 0 },
    { 46, "ERROR", 0, 0 },
    { 47, NULL, 0, 0 },
};

static int pdi_initialized = 0;

static int PDI_Create(void *const user, void *const callback, void *const unused, const unsigned int charset, const unsigned int encoding, PDIContext **const out)
{
    int ret = 0;
    PDIContext *ctx;

    if (callback == NULL) {
        ret = -2;
    } else if (charset > 8) {
        ret = -2;
    } else if (encoding > 4) {
        ret = -2;
    } else if (out == NULL) {
        ret = -2;
    } else if (PDI_Init() < 0) {
        ret = -2;
    } else {
        ctx = internStarRec_PAL_malloc(sizeof(PDIContext));
        if (ctx == NULL) {
            ret = -2;
        } else {
            StarRec_PAL_memset(ctx, 0, sizeof(PDIContext));
            PDI_Reset(ctx);
            StarRec_PAL_memset(ctx->flags, 1, 0xbc);
            ctx->encoding = encoding;
            ctx->charset = charset;
            ctx->user = user;
            ctx->callback = callback;
            *out = ctx;
        }
    }
    return ret;
}

static int PDI_Destroy(PDIContext **pp)
{
    int ret = 0;

    if (pp == NULL || *pp == NULL) {
        ret = -2;
    } else {
        PDI_Reset(*pp);
        StarRec_PAL_memset(*pp, 0, sizeof(PDIContext));
        internStarRec_PAL_free(*pp);
        *pp = NULL;
    }
    return ret;
}

static int PDI_Parse(PDIContext *ctx, const char *data, int size)
{
    int ret = 0;
    int result = 0;
    int done = 0;
    int used = 0;
    PDINode *tok = NULL;
    PDINode **ptok = &tok;
    char *pos = NULL;
    int len = 0;

    if (ctx == NULL) {
        ret = -2;
    } else if (data == NULL) {
        ret = -2;
    } else if (size < 0) {
        ret = -2;
    } else {
        do {
            int ok;
            const char *src = data + used;
            unsigned int chunk = size - used;
            char *dst;

            if (chunk <= 0x400) {
                dst = ctx->buf + ctx->fill;
                if (ctx->buf <= dst && ctx->buf + 0x400 > dst) {
                    done = 1;
                    StarRec_PAL_memcpy(dst, src, chunk);
                    ctx->fill += chunk;
                    used += chunk;
                    ret = 0;
                    ok = 1;
                } else {
                    done = 1;
                    ret = -2;
                    ok = 0;
                }
            } else {
                dst = ctx->buf + ctx->fill;
                if (ctx->buf <= dst && ctx->buf + 0x400 > dst) {
                    StarRec_PAL_memcpy(dst, src, 0x400);
                    ctx->fill += 0x400;
                    used += 0x400;
                } else {
                    done = 1;
                    ret = -2;
                }
                ok = 1;
            }
            if (ok == 1) {
                ctx->status.fill = ctx->fill;
                ctx->status.pos = 0;
                ret = -2;
                result = PDI_ParseLines(ctx, ctx->state8d4, ctx->buf, ctx->fill, ptok, &pos, &len);
                switch (result) {
                case -1:
                    ret = 0;
                    break;
                case 0:
                    ret = 0;
                    break;
                case 1:
                    ret = 0;
                    break;
                case 2:
                    ret = 0;
                    break;
                case 3:
                    ret = -3;
                    done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
                PDI_Status(ctx, &ctx->cur, &ctx->status, result, len, 4);
            }
            if ((unsigned int)(len - 1) < 0x400) {
                StarRec_PAL_memmove(ctx->buf, pos, len);
                StarRec_PAL_memset(ctx->buf + len, 0, 0x801 - len);
            } else if (len > 0x400) {
                pos = ctx->buf + len - 0x400;
                len = 0x400;
                if (pos >= ctx->buf && pos < ctx->buf + 0x800) {
                    StarRec_PAL_memmove(ctx->buf, pos, len);
                    StarRec_PAL_memset(ctx->buf + len, 0, 0x801 - len);
                } else {
                    StarRec_PAL_memset(ctx->buf, 0, 0x801);
                }
            } else {
                StarRec_PAL_memset(ctx->buf, 0, 0x801);
            }
            ctx->fill = len;
            if (done == 1)
                break;
        } while (done == 0);
        ctx->status.calls++;
        ctx->status.bytes += size;
        PDI_Status(ctx, &ctx->cur, &ctx->status, result, len, 1);
        if (ctx->status.result == -1)
            ret = -1;
        else if (ctx->status.result == -2)
            ret = -2;
    }
    return ret;
}

static int PDI_GetInfo(PDIContext *ctx, PDIInfo *info)
{
    int ret = 0;

    if (ctx == NULL) {
        ret = -2;
    } else if (info == NULL) {
        ret = -2;
    } else {
        PDIStatus *s = &ctx->status;
        int line;
        info->field[0] = s->result;
        info->field[1] = s->bytes;
        info->field[2] = s->cards;
        info->field[3] = s->cals;
        line = s->notes;
        info->field[5] = s->open;
        info->field[4] = line;
    }
    return ret;
}

static int PDI_PropertyId(const char *name, int *id)
{
    int ret = 0;
    int i = 0;
    PDIProperty *p = PDI_Properties();

    if (name == NULL) {
        ret = -1;
    } else if (id == NULL) {
        ret = -1;
    } else if (p == NULL) {
        ret = -1;
    } else {
        *id = -1;
        while (p[i].id < 0x2f && ret != -1) {
            if (StarRec_PAL_strncmp(name, p[i].name, p[i].len) == 0) {
                *id = p[i].id;
                return ret;
            }
            i++;
        }
    }
    return ret;
}

static int PDI_PropertyName(int id, const char **name)
{
    int ret = 0;
    int i = 0;
    PDIProperty *p = PDI_Properties();

    if (name == NULL) {
        ret = -1;
    } else if (p == NULL) {
        ret = -1;
    } else if (id > 0x2e) {
        ret = -1;
    } else {
        *name = NULL;
        while (p[i].id < 0x2f && ret == 0) {
            if (id == p[i].id) {
                *name = p[i].name;
                break;
            }
            i++;
        }
    }
    return ret;
}

static int PDI_ParamId(const char *name, int *id)
{
    int ret = 0;
    int i = 0;
    PDIParam *p = PDI_Params();

    if (name == NULL) {
        ret = -1;
    } else if (id == NULL) {
        ret = -1;
    } else if (p == NULL) {
        ret = -1;
    } else {
        *id = -1;
        while (p[i].id < 0x55 && ret != -1) {
            if (StarRec_PAL_strncmp(name, p[i].name, p[i].len) == 0) {
                *id = p[i].id;
                return ret;
            }
            i++;
        }
    }
    return ret;
}

static int PDI_ParamName(int id, const char **name)
{
    int ret = 0;
    int i = 0;
    PDIParam *p = PDI_Params();

    if (name == NULL) {
        ret = -1;
    } else if (p == NULL) {
        ret = -1;
    } else if (id > 0x54) {
        ret = -1;
    } else {
        *name = NULL;
        while (p[i].id < 0x55 && ret == 0) {
            if (id == p[i].id) {
                *name = p[i].name;
                break;
            }
            i++;
        }
    }
    return ret;
}

static int PDI_InList(int id, const int *list)
{
    int ret = 0;
    unsigned int i = 0;
    int found = 0;

    if (list == NULL) {
        ret = -1;
    } else if (id > 0x55) {
        ret = -1;
    } else {
        do {
            if (id == *list) {
                ret = 1;
                found = 1;
            } else if (*list == -1) {
                ret = 0;
                found = 1;
            } else {
                i++;
                list++;
            }
            if (found == 1) break;
        } while (i < 10);
    }
    return ret;
}

static PDIProperty *PDI_Properties(void)
{
    return pdi_properties;
}

static PDIParam *PDI_Params(void)
{
    return pdi_params;
}

int PDI_NewNode(PDINode **out)
{
    int ret;

    if (out == NULL) {
        ret = -2;
    } else {
        PDINode *node = internStarRec_PAL_malloc(sizeof(PDINode));
        *out = node;
        if (node == NULL) {
            ret = -1;
        } else {
            node->group = NULL;
            node->grouplen = 0;
            node->prop = -1;
            node->name = NULL;
            node->namelen = 0;
            node->values = NULL;
            node->text = NULL;
            node->len = 0;
            node->next = NULL;
            ret = 0;
        }
    }
    return ret;
}

int PDI_NewValue(PDIValue **out)
{
    int ret = -2;

    if (out != NULL) {
        PDIValue *value = internStarRec_PAL_malloc(sizeof(PDIValue));
        *out = value;
        ret = -1;
        if (value != NULL) {
            ret = 0;
            value->name = NULL;
            value->namelen = 0;
            value->text = NULL;
            value->len = 0;
            value->next = NULL;
        }
    }
    return ret;
}

int PDI_FreeNodes(PDINode **list)
{
    int ret = -1;

    if (list != NULL) {
        while (*list != NULL) {
            PDINode *node = *list;
            while (node->values != NULL) {
                PDIValue *value = node->values->next;
                internStarRec_PAL_free(node->values);
                node->values = value;
            }
            node = (*list)->next;
            internStarRec_PAL_free(*list);
            *list = node;
        }
        ret = 0;
    }
    return ret;
}

int PDI_TrimRight(const char *text, int len)
{
    int ret;
    int i;

    if (text == NULL)
        return -1;
    ret = len;
    for (i = len; i > 0; i--) {
        if (text[i - 1] != '\t') {
            if (text[i - 1] != ' ')
                return ret;
        }
        ret--;
    }
    return ret;
}

int PDI_TrimLeft(const char *text, int len, const char **out, int *outlen)
{
    int i;

    if (out == NULL || outlen == NULL)
        return -2;
    if (text == NULL) {
        *out = NULL;
        *outlen = 0;
    } else {
        *out = text;
        *outlen = len;
        for (i = 0; len > i; i++) {
            if (text[i] != '\t') {
                if (text[i] != ' ')
                    return 0;
            }
            (*out)++;
            (*outlen)--;
        }
    }
    return -1;
}

int PDI_Equal(const char *a, int alen, const char *b, int blen)
{
    int i;

    if (alen != blen)
        return -1;
    for (i = 0; i < alen; i++) {
        if (a[i] != b[i])
            return -1;
    }
    return 0;
}

char *PDI_ToUpper(char *text, int len)
{
    int i = 0;

    if (text != NULL) {
        while (*text != '\0' && i < len) {
            if (*text >= 'a' && *text <= 'z')
                *text -= 0x20;
            text++;
            i++;
        }
    }
    return text;
}

int PDI_ParamLookup(char *name, int len)
{
    int i;

    if (len > 0)
        PDI_ToUpper(name, len);
    for (i = 0; pdi_params[i].id <= 0x54; i++) {
        if (PDI_Equal(name, len, pdi_params[i].name, pdi_params[i].len) == 0)
            return pdi_params[i].id;
    }
    return -1;
}

int PDI_ParamValues(PDINode *node, int *list, PDICharset *charset, PDIEncoding *encoding)
{
    unsigned int count = 0;
    PDIValue *v;

    if (node == NULL)
        return -2;
    if (list == NULL)
        return -3;
    *charset = PDI_CHARSET_NONE;
    *encoding = PDI_ENCODING_NONE;
    StarRec_PAL_memset(list, -1, 0x28);
    for (v = node->values; v != NULL; v = v->next, count++) {
        if (v->len > 0)
            PDI_ToUpper(v->text, v->len);
        switch (v->type) {
        case 0:
            if (StarRec_PAL_strncmp(v->text, "DATE", v->len) == 0)
                list[count] = 19;
            else if (StarRec_PAL_strncmp(v->text, "URI", v->len) == 0)
                list[count] = 20;
            else if (StarRec_PAL_strncmp(v->text, "URL", v->len) == 0)
                list[count] = 21;
            break;
        case 1:
            if (v->len > 1) {
                if (StarRec_PAL_strncmp(v->text, "7BIT", v->len) == 0) {
                    list[count] = 15;
                    *encoding = PDI_ENCODING_7BIT;
                } else if (StarRec_PAL_strncmp(v->text, "8BIT", v->len) == 0) {
                    list[count] = 16;
                    *encoding = PDI_ENCODING_8BIT;
                } else if (StarRec_PAL_strncmp(v->text, "QUOTED-PRINTABLE", v->len) == 0) {
                    list[count] = 17;
                    *encoding = PDI_ENCODING_QP;
                } else if (StarRec_PAL_strncmp(v->text, "BASE64", v->len) == 0) {
                    list[count] = 18;
                    *encoding = PDI_ENCODING_BASE64;
                } else {
                    *encoding = PDI_ENCODING_NONE;
                }
            } else if (v->len == 1 && StarRec_PAL_strncmp(v->text, "B", 1) == 0) {
                list[count] = 18;
                *encoding = PDI_ENCODING_BASE64;
            } else {
                *encoding = PDI_ENCODING_NONE;
            }
            break;
        case 2:
            if (StarRec_PAL_strncmp(v->text, "US-ASCII", v->len) == 0) {
                list[count] = 6;
                *charset = PDI_CHARSET_ASCII;
            } else if (StarRec_PAL_strncmp(v->text, "UTF-8", v->len) == 0) {
                list[count] = 7;
                *charset = PDI_CHARSET_UTF8;
            } else if (StarRec_PAL_strncmp(v->text, "UTF-16", v->len) == 0) {
                list[count] = 8;
                *charset = PDI_CHARSET_UTF16;
            } else if (StarRec_PAL_strncmp(v->text, "ISO-8859-1", v->len) == 0) {
                list[count] = 9;
                *charset = PDI_CHARSET_ISO_8859_1;
            } else if (StarRec_PAL_strncmp(v->text, "ISO-8859-5", v->len) == 0) {
                list[count] = 10;
                *charset = PDI_CHARSET_ISO_8859_5;
            } else if (StarRec_PAL_strncmp(v->text, "ISO-8859-7", v->len) == 0) {
                list[count] = 11;
                *charset = PDI_CHARSET_ISO_8859_7;
            } else if (StarRec_PAL_strncmp(v->text, "ISO-8859-9", v->len) == 0) {
                list[count] = 12;
                *charset = PDI_CHARSET_ISO_8859_9;
            } else if (StarRec_PAL_strncmp(v->text, "ISO-8859-15", v->len) == 0) {
                list[count] = 13;
                *charset = PDI_CHARSET_ISO_8859_15;
            } else if (StarRec_PAL_strncmp(v->text, "SHIFT_JIS", v->len) == 0) {
                list[count] = 14;
                *charset = PDI_CHARSET_SHIFT_JIS;
            } else {
                *charset = PDI_CHARSET_NONE;
            }
            break;
        case 3:
        case 4:
            list[count] = v->type;
            break;
        case 5:
            break;
        case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
        case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
            list[count] = v->type;
            break;
        case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48:
        case 49: case 50: case 51:
            list[count] = v->type;
            break;
        case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60:
        case 61: case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69:
        case 70: case 71: case 72:
            list[count] = v->type;
            break;
        case 73: case 74: case 75: case 76: case 77: case 78: case 79:
            list[count] = v->type;
            break;
        case 80: case 81: case 82: case 83: case 84:
            list[count] = v->type;
            break;
        default:
            list[count] = -1;
            break;
        }
        if (count > 9)
            break;
    }
    return count;
}

int PDI_DataLen(const char *buf, int len)
{
    int ret = 0;

    if (buf != NULL) {
        if (len <= 0x800) {
            while (len > 0) {
                if (buf[len] != '\0') {
                    ret = len + 1;
                    break;
                }
                len--;
            }
            if (len == 0 && *buf != '\0')
                ret = 1;
        }
    }
    return ret;
}

int PDI_Unescape(char *text, int len, int *outlen, int size)
{
    int count = 0;
    int ret = 0;
    int i;

    if (text == NULL || outlen == NULL) {
        ret = -1;
    } else if (len < 0) {
        ret = -1;
    } else {
        for (i = 0; len > i; i++)
            count += text[i] == '\\';
        if (count > 0) {
            char *out = text;
            int j = 0;

            i = 0;
            count = 0;
            if (len > 0 && size >= len) {
                char *copy = internStarRec_PAL_malloc(len + 1);

                if (copy != NULL) {
                    StarRec_PAL_memset(copy, 0, len + 1);
                    StarRec_PAL_memcpy(copy, text, len);
                    StarRec_PAL_memset(text, 0, size);
                    for (i = 0; len > i; i++) {
                        switch (copy[i]) {
                        case '\\':
                            if (count > 0) {
                                out[j] = copy[i];
                                j++;
                                count = 0;
                            } else {
                                count++;
                            }
                            break;
                        case 'N':
                        case 'n':
                            if (count > 0) {
                                out[j] = '\r';
                                j++;
                                out[j] = '\n';
                                j++;
                                count = 0;
                            } else {
                                out[j] = copy[i];
                                j++;
                                count = 0;
                            }
                            break;
                        case ',':
                        case ';':
                        case ':':
                            out[j] = copy[i];
                            j++;
                            count = 0;
                            break;
                        default:
                            out[j] = copy[i];
                            j++;
                            count = 0;
                            break;
                        }
                    }
                    count = 0;
                    *outlen = StarRec_PAL_strlen(text);
                    if (copy != NULL)
                        internStarRec_PAL_free(copy);
                }
            }
        }
    }
    return ret;
}

int PDI_SplitValue(int prop, unsigned int last, PDIList *s, int *state)
{
    int ret = 0;
    int len;
    int type = -1;
    char *buf;
    int n;

    if (s == NULL) {
        ret = -1;
    } else if (s->e[0].ptr == NULL) {
        ret = -1;
    } else if (state == NULL) {
        ret = -1;
    } else if (prop == -1) {
        ret = -1;
    } else if (last > 1) {
        ret = -1;
    } else {
        if (*state != -1) {
            if (*state < 17)
                type = *state;
        } else {
            switch (prop) {
            case 15:
                type = 12;
                break;
            case 6:
                type = 0;
                break;
            case 30:
                type = 0;
                break;
            case 16:
                type = 5;
                break;
            default:
                type = -1;
                break;
            }
        }
        len = s->e[0].len;
        buf = s->e[0].ptr;
        StarRec_PAL_memset(s, 0, sizeof(PDIList));
        for (n = 0; n < 10; n++)
            s->e[n].type = -1;
        s->count = 1;
        s->e[0].type = type;
        s->e[0].ptr = buf;
        s->e[0].len = 0;
        s->e[0].flag = 0;
        {
            char *copy = internStarRec_PAL_malloc(len + 1);

            if (copy != NULL) {
                int esc = 0;
                char *out = buf;
                int j = 0;
                int i;

                StarRec_PAL_memset(copy, 0, len + 1);
                StarRec_PAL_memcpy(copy, out, len);
                StarRec_PAL_memset(out, 0, 0x800);
                i = 0;
                n = 0;
                while (len > i) {
                    switch (copy[i]) {
                    case '\\':
                        if (esc) {
                            out[j] = copy[i];
                            esc = 0;
                            j++;
                            s->e[n].len++;
                        } else {
                            esc = 1;
                        }
                        break;
                    case 'N':
                    case 'n':
                        if (esc) {
                            out[j] = '\r';
                            j++;
                            s->e[n].len++;
                            out[j] = '\n';
                        } else {
                            out[j] = copy[i];
                        }
                        esc = 0;
                        j++;
                        s->e[n].len++;
                        break;
                    case ';':
                        if (esc == 0) {
                            out[j] = '\0';
                            s->e[n].flag = 1;
                            j++;
                            n++;
                            type++;
                            s->count++;
                            s->e[n].type = type;
                            s->e[n].ptr = &out[j];
                            s->e[n].len = 0;
                        } else {
                            out[j] = copy[i];
                            esc = 0;
                            j++;
                            s->e[n].len++;
                        }
                        break;
                    default:
                        out[j] = copy[i];
                        esc = 0;
                        j++;
                        s->e[n].len++;
                        break;
                    }
                    i++;
                    if (n > 8)
                        break;
                }
                s->e[n].flag = last;
                if (last == 0)
                    *state = type;
                else
                    *state = -1;
                if (copy != NULL)
                    internStarRec_PAL_free(copy);
            }
        }
    }
    return ret;
}

int PDI_Init(void)
{
    int i;

    if (pdi_initialized == 0) {
        for (i = 0; pdi_properties[i].id != 0x2f; i++)
            pdi_properties[i].len = StarRec_PAL_strlen(pdi_properties[i].name);
        for (i = 0; pdi_params[i].id != 0x55; i++)
            pdi_params[i].len = StarRec_PAL_strlen(pdi_params[i].name);
        pdi_initialized = 1;
    }
    return 0;
}

unsigned int PDI_ObjectLookup(char *name, int len)
{
    unsigned int ret = 0;
    int i;

    if (name == NULL) {
    } else if (len <= 0) {
    } else if (len > 10) {
    } else {
        PDI_ToUpper(name, len);
        for (i = 0; (unsigned int)pdi_objects[i].id <= 5; i++) {
            if (PDI_Equal(name, len, pdi_objects[i].name, pdi_objects[i].len) == 0) {
                ret = pdi_objects[i].id;
                break;
            }
        }
    }
    return ret;
}

int PDI_Status(PDIContext *ctx, PDIProp *node, PDIStatus *st, int tok, int len, int mode)
{
    int ret = 0;
    int diff = 0;
    unsigned int type;

    if (ctx == NULL)
        ret = -1;
    if (node == NULL) {
        ret = -2;
    } else if (st == NULL) {
        ret = -3;
    } else {
        if (mode == 2 || mode == 3) {
            int n = st->pos;
            if (n == 0)
                n = st->fill;
            if (len <= n) {
                st->pos = len;
                diff = n - len;
            }
            if (diff < 0) {
                st->pos = len;
                diff = 0;
            }
        }
        switch (mode) {
        case 2:
            switch (node->prop) {
            case 0:
                    if (st->begin == -1)
                        st->begin = 1;
                    type = PDI_ObjectLookup(node->value->e[0].ptr, node->value->e[0].len);
                    if (type - 1 < 3) {
                        st->current = type;
                        if (st->open == 0) {
                            st->open = type;
                            st->unknown = 0;
                        } else {
                            st->text = "02: multiple BEGIN detected\0";
                            st->result = -1;
                        }
                    } else {
                        st->unknown = type;
                    }
                break;
            case 1:
                    type = PDI_ObjectLookup(node->value->e[0].ptr, node->value->e[0].len);
                    if (type - 1 < 3) {
                        st->current = 0;
                        if (st->open != type) {
                            st->text = "03: multiple or incompatible END detected";
                            st->result = -1;
                        } else {
                            st->open = 0;
                            st->unknown = 0;
                            if (type == 1)
                                st->cards++;
                            else if (type == 2)
                                st->cals++;
                            else if (type == 3)
                                st->notes++;
                        }
                    } else {
                        st->unknown = 0;
                    }
                break;
            case 37:
                break;
            default:
                if (st->open != 0 && ctx->state12e4 != 0)
                    st->errors++;
                break;
            }
            break;
        case 1:
            st->fill = 0;
            st->pos = 0;
            break;
        case 3:
            if (tok == 2 && diff == 2)
                break;
            if (st->begin == -1) {
                st->begin = 0;
                st->result = -1;
                st->text = "01: No vObject detected first";
            } else if (st->current == 0) {
                st->text = "08: invalid data between END xxx BEGIN";
                st->result = -1;
            }
            break;
        case 4:
            return ret;
        }
    }
    return ret;
}

static __inline__ void PDI_SkipBlankLines(char *buf, int fill, char **pos, int *len)
{
    int i = 0;
    int nl = 0;
    int wait = 0;
    int cr = 0;
    int ws = 0;
    int other = 0;
    char c;

    if (pos == NULL || len == NULL) {
    } else {
        if (buf == NULL) {
            *pos = NULL;
            *len = 0;
        } else {
            *pos = buf;
            *len = fill;
            for (i = 0; fill > i; i++) {
                if (ws == 1) {
                    *pos = buf + i;
                    ws = 0;
                    *len = fill - i;
                }
                switch (buf[i]) {
                case '\r':
                    cr++;
                    break;
                case '\n':
                    if (cr == 1) {
                        nl++;
                        wait = 1;
                        cr = 0;
                    }
                    break;
                case '\t':
                case ' ':
                    if (nl == 0)
                        ws++;
                    break;
                default:
                    other++;
                    break;
                }
                if (other > 0) {
                    *pos = buf + i;
                    *len = fill - i;
                    break;
                }
                if (nl > 0) {
                    if (wait == 0) {
                        c = buf[i];
                        if (c == ' ' || c == '\t') {
                            *pos = buf + i + 1;
                            *len = fill - i - 1;
                        } else if (c == '\r') {
                            *pos = buf + i;
                            *len = fill - i;
                        }
                        nl = 0;
                    } else {
                        wait--;
                    }
                }
            }
        }
    }
}

static __inline__ int PDI_ScanGroup(char *p, int n, char **group, int *grouplen, char **pos, int *len)
{
    int i = 0;
    int cr = 0;
    int nl = 0;
    int ws = 0;
    int wait = 0;

    if (group == NULL || grouplen == NULL || pos == NULL || len == NULL)
        return -2;
    if (p == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    *group = p;
    *grouplen = 0;
    *pos = p;
    *len = n;
    for (; n > i; i++) {
        switch (p[i]) {
        case '\r':
            cr = 1;
            (*grouplen)++;
            break;
        case '\n':
            (*grouplen)++;
            if (cr != 0) {
                nl++;
                cr = 0;
                *grouplen -= 2;
                *pos = p + i + 1;
                *len = n - i - 1;
                if (nl == 1)
                    wait = 2;
            }
            break;
        case ' ':
        case '\t':
            if (nl == 1) {
                nl = 0;
                ws++;
            }
            (*grouplen)++;
            break;
        case '.':
            *pos = p + i;
            *len = n - i;
            return 0;
        case ':':
            *grouplen = 0;
            *group = NULL;
            return 0;
        default:
            cr = 0;
            ws = 0;
            (*grouplen)++;
            break;
        }
        if (wait > 0) {
            if (wait == 1) {
                (*grouplen)--;
                if (ws > 0)
                    goto found;
                if (nl == 1)
                    return 2;
                return -1;
            }
            wait--;
        }
    }
    if (nl == 1)
        return 2;
    return -1;
found:
    *pos = p + i + 1;
    *len = n - i - 1;
    return 1;
}

static __inline__ int PDI_ScanName(char *p, int n, char **name, int *namelen, char **pos, int *len)
{
    int i;
    int lines = 0;
    int cr = 0;
    int nl = 0;
    int ws = 0;
    int esc = 0;
    int wait = 0;

    if (name == NULL || namelen == NULL || pos == NULL || len == NULL)
        return -2;
    if (p == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    *name = p;
    *namelen = 0;
    *pos = p;
    *len = n;
    for (i = 0; n > i; i++) {
        switch (p[i]) {
        case '\\':
            esc = 1;
            (*namelen)++;
            break;
        case '\r':
            cr = 1;
            (*namelen)++;
            break;
        case '\n':
            (*namelen)++;
            if (esc == 0)
                nl = 1;
            if (cr & nl) {
                cr = 0;
                nl = 0;
                *namelen -= 2;
                lines++;
                *pos = p + i + 1;
                *len = n - i - 1;
                if (lines == 1)
                    wait = 2;
            } else if ((cr ^ 1) & nl) {
                lines++;
                cr = 0;
                nl = 0;
                *pos = p + i + 1;
                *len = n - i - 1;
                wait = 1;
            }
            break;
        case ' ':
        case '\t':
            if (lines == 1) {
                lines = 0;
                ws++;
            }
            (*namelen)++;
            break;
        case ':':
        case ';':
            if (esc != 0) {
                (*namelen)++;
                break;
            }
            *pos = p + i;
            *len = n - i;
            return 0;
        default:
            cr = 0;
            nl = 0;
            ws = 0;
            esc = 0;
            (*namelen)++;
            break;
        }
        if (wait > 0) {
            if (wait == 1) {
                (*namelen)--;
                if (ws > 0) {
                    *pos = p + i + 1;
                    *len = n - i - 1;
                    return 1;
                }
                break;
            }
            wait--;
        }
    }
    if (lines == 1)
        return 2;
    return -1;
}

static __inline__ int PDI_ScanParam(char *p, int n, PDIValue *v, char **name, int *namelen, char **text, int *textlen, char **pos, int *len)
{
    int i = 0;

    if (v == NULL || name == NULL || namelen == NULL || pos == NULL)
        return -2;
    if (p == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    v->text = NULL;
    v->name = p;
    v->namelen = 0;
    v->len = 0;
    *pos = p;
    *len = n;
    for (i = 0; n > i; i++) {
        switch (p[i]) {
        case ' ':
        case '\t':
            if ((*namelen) < 1)
                (*name)++;
            else
                (*namelen)++;
            break;
        case ',':
        case ':':
        case ';':
            *pos = p + i;
            *len = n - i;
            (*namelen) = PDI_TrimRight((*name), (*namelen));
            v->type = PDI_ParamLookup((*name), (*namelen));
            return 0;
        case '/':
        case '=':
            if (i + 1 < n)
                (*text) = p + i + 1;
            (*namelen) = PDI_TrimRight((*name), (*namelen));
            v->type = PDI_ParamLookup((*name), (*namelen));
            break;
        default:
            (*namelen)++;
            break;
        }
        if (p[i] == '=') {
            if (v->type != 5)
                break;
            v->type = -1;
            (*name) = p + i + 1;
            (*namelen) = 0;
        }
        if (p[i] == '/')
            break;
    }
    if (p[i] != '=' && p[i] != '/')
        return -1;
    for (i++; n > i; i++) {
        switch (p[i]) {
        case ':':
        case ';':
            *pos = p + i;
            *len = n - i;
            (*textlen) = PDI_TrimRight((*text), (*textlen));
            return 0;
        case '\t':
        case ' ':
            if ((*textlen) < 1) {
                (*text)++;
                break;
            }
        default:
            (*textlen)++;
            break;
        }
    }
    return -1;
}

static __inline__ int PDI_ScanMimeParam(char *p, int n, PDIValue *v, char **name, int *namelen, char **text, int *textlen, char **pos, int *len)
{
    int i;
    int named = 0;
    int lines = 0;
    int cr = 0;
    int wait = 0;
    int nl;
    char c;

    if (v == NULL || name == NULL || namelen == NULL || pos == NULL)
        return -2;
    if (p == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    v->name = p;
    v->namelen = 0;
    v->len = 0;
    v->text = NULL;
    *pos = p;
    *len = n;
    for (i = 0; n > i; i++) {
        switch (p[i]) {
        case '\r':
            cr = 1;
            (*namelen)++;
            break;
        case '\n':
            (*namelen)++;
            if (cr == 1) {
                cr = 0;
                wait = 1;
                lines++;
            } else {
                cr = 0;
                wait = 1;
                lines++;
            }
            break;
        case ' ':
        case '\t':
            if ((*namelen) < 1)
                (*name)++;
            else
                (*namelen)++;
            break;
        case ';':
            *pos = p + i;
            *len = n - i;
            (*namelen) = PDI_TrimRight((*name), (*namelen));
            v->type = PDI_ParamLookup((*name), (*namelen));
            return 0;
        case '/':
        case '=':
            if (i + 1 < n)
                (*text) = p + i + 1;
            (*namelen) = PDI_TrimRight((*name), (*namelen));
            v->type = PDI_ParamLookup((*name), (*namelen));
            named = 1;
            break;
        default:
            cr = 0;
            (*namelen)++;
            break;
        }
        if (p[i] == '=') {
            if (v->type != 5)
                break;
            v->type = -1;
            (*name) = p + i + 1;
            (*namelen) = 0;
        }
        c = p[i];
        if (c == '/')
            break;
        if (lines == 1) {
            if (wait == 0) {
                if (c == ' ' || c == '\t') {
                } else
                    break;
                if ((*namelen) == 3) {
                    (*namelen) = 0;
                    (*name) += 3;
                }
                lines = 0;
                if ((*namelen) > 3)
                    break;
            } else {
                wait--;
            }
        }
    }
    i++;
    if (!named) {
        (*namelen) = 0;
        i = 0;
        (*name) = NULL;
        v->type = -1;
        (*text) = p;
        (*textlen) = 0;
    }
    lines = 0;
    nl = 0;
    cr = 0;
    wait = 0;
    for (; n > i; i++) {
        switch (p[i]) {
        case '\r':
            cr = 1;
            (*textlen)++;
            break;
        case '\n':
            nl = 1;
            (*textlen)++;
            if (cr == 1) {
                lines++;
                nl = 0;
                cr = 0;
                wait = 1;
            } else {
                lines++;
                cr = 0;
                wait = 0;
            }
            break;
        case ' ':
        case '\t':
            if ((*textlen) == 0)
                (*text)++;
            else
                (*textlen)++;
            break;
        case ':':
        case ';':
            *pos = p + i;
            *len = n - i;
            (*textlen) = PDI_TrimRight((*text), (*textlen));
            return 0;
        default:
            nl = 0;
            (*textlen)++;
            cr = 0;
            break;
        }
        if (lines > 0) {
            int r;

            if (wait == 0) {
                if (p[i] == ' ' || p[i] == '\t') {
                    if ((*textlen) == 3) {
                        (*textlen) = 0;
                        (*text) += 3;
                    }
                    lines = 0;
                    if ((*textlen) < 4)
                        continue;
                    (*textlen) -= 3;
                    *pos = p + i;
                    *len = n - i;
                    r = 0;
                } else {
                    if (nl)
                        (*textlen) -= 1;
                    else
                        (*textlen) -= 3;
                    r = 2;
                    *pos = p + i;
                    *len = n - i;
                }
                if (i >= n)
                    r = -1;
                return r;
            }
            wait--;
        }
    }
    return -1;
}

static __inline__ int PDI_NextParam(char *p, int n, char *last)
{
    int ret;
    int i = 0;
    int lines = 0;
    int semis = 0;
    int colons = 0;
    unsigned int esc = 0;
    int cr = 0;

    ret = -2;
    if (p == NULL) {
    } else if (n < 0) {
    } else {
        ret = -1;
        while (n > i) {
            switch (p[i]) {
            case '\\':
                esc++;
                break;
            case '\r':
                if (esc == 0)
                    cr = 1;
                break;
            case '\n':
                if (i != 0) {
                    if (cr == 1) {
                        lines++;
                        cr = 0;
                    } else {
                        lines++;
                        cr = 0;
                    }
                }
                break;
            case ';':
                if (esc == 0) {
                    semis++;
                    *last = p[i];
                }
                break;
            case ':':
                if (esc == 0) {
                    colons++;
                    *last = p[i];
                }
                break;
            }
            if (p[i] != '\\')
                esc = 0;
            if (semis == 1) {
                ret = 0;
                break;
            }
            i++;
            if (colons == 1) {
                if (lines > 0)
                    ret = 0;
                else
                    ret = 2;
                break;
            }
        }
    }
    return ret;
}

static __inline__ int PDI_ScanValue(char *p, int n, char **text, int *textlen, char **pos, int *len)
{
    int i = 0;
    int lines = 0;
    int soft = 0;
    int esc = 0;
    int cr = 0;
    int wait = 0;

    if (text == NULL || textlen == NULL || pos == NULL || len == NULL)
        return -2;
    if (p == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    *text = p;
    *textlen = 0;
    *pos = p;
    *len = n;
    while (n > i) {
        switch (p[i]) {
        case ' ':
        case '\t':
            (*textlen)++;
            break;
        case '\\':
            esc = 1;
            (*textlen)++;
            break;
        case '\r':
            cr = 1;
            (*textlen)++;
            break;
        case '\n':
            (*textlen)++;
            if (esc == 0)
                soft = 1;
            if (cr == 1)
                soft = 0;
            cr = 0;
            lines++;
            wait = 1;
            break;
        default:
            cr = 0;
            esc = 0;
            (*textlen)++;
            break;
        }
        if (lines > 0 && wait-- == 0) {
            if (p[i] == ' ' || p[i] == '\t') {
                if (soft == 0)
                    *textlen -= 3;
                else
                    *textlen -= 2;
                *pos = p + i + 1;
                *len = n - i - 1;
                return 1;
            }
            if (soft == 0)
                *textlen -= 3;
            else
                *textlen -= 2;
            *pos = p + i;
            *len = n - i;
            return 0;
        }
        i++;
        if (i > 0x1ff) {
            *pos = p + i;
            *len = n - i;
            return 1;
        }
    }
    if (lines == 1) {
        if (soft == 0)
            *textlen -= 2;
        else
            *textlen -= 1;
        *pos = p + i;
        *len = n - i;
        return -1;
    }
    return -1;
}

static __inline__ int PDI_ScanQpValue(char *p, int n, char **text, int *textlen, char **pos, int *len)
{
    int i = 0;
    int cr = 0;
    int soft = 0;
    int lines = 0;
    int eq = 0;
    int wait = 0;

    if (text == NULL || textlen == NULL || pos == NULL || len == NULL)
        return -2;
    if (p == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    *text = p;
    *textlen = 0;
    *pos = p;
    *len = n;
    for (i = 0; i < n; i++) {
        switch (p[i]) {
        case ' ':
        case '\t':
            (*textlen)++;
            break;
        case '\r':
            cr = 1;
            (*textlen)++;
            break;
        case '\n':
            (*textlen)++;
            lines++;
            if (cr == 1)
                soft = 0;
            else
                soft = 1;
            cr = 0;
            wait = 1 - eq;
            break;
        case '=':
            eq = 1;
            (*textlen)++;
            break;
        default:
            cr = 0;
            eq = 0;
            (*textlen)++;
            break;
        }
        if (lines > 0) {
            if (wait == 0) {
                if (eq == 1) {
                    *pos = p + i + 1;
                    *textlen -= 3;
                    *len = n - i - 1;
                } else {
                    if (p[i] == ' ' || p[i] == '\t') {
                    } else {
                        if (soft == 0)
                            *textlen -= 3;
                        else
                            *textlen -= 2;
                        *pos = p + i;
                        *len = n - i;
                        return 0;
                    }
                    if (soft == 0) {
                        *textlen -= 3;
                        *pos = p + i + 1;
                        *len = n - i - 1;
                    } else {
                        *pos = p + i + 1;
                        *textlen -= 2;
                        *len = n - i - 1;
                    }
                }
                return 1;
            }
            wait--;
        }
    }
    if (lines == 1) {
        if (soft == 0)
            *textlen -= 2;
        else
            *textlen -= 1;
        *pos = p + i;
        *len = n - i;
        return -1;
    }
    return -1;
}

static __inline__ int PDI_ScanFold(char **pos, int *len, int room, char *buf, int fill, char **text, int *textlen)
{
    int i = 0;
    int lines = 0;
    int soft = 0;
    int esc = 0;
    int wait = 0;
    int cr = 0;

    if (text == NULL || textlen == NULL || pos == NULL || len == NULL)
        return -2;
    if (buf == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    *textlen = 0;
    *text = buf;
    *pos = buf;
    *len = fill;
    for (i = 0; fill > i; i++) {
        switch (buf[i]) {
        case ' ':
        case '\t':
            (*textlen)++;
            break;
        case '\\':
            esc = 1;
            (*textlen)++;
            break;
        case '\r':
            cr = 1;
            (*textlen)++;
            break;
        case '\n':
            (*textlen)++;
            if (esc == 0)
                soft = 1;
            if (cr == 1) {
                lines++;
                cr = 0;
                soft = 0;
            } else {
                lines++;
                cr = 0;
            }
            wait = 1;
            break;
        default:
            cr = 0;
            esc = 0;
            (*textlen)++;
            break;
        }
        if (lines > 0) {
            if (wait == 0) {
                if (buf[i] == ' ' || buf[i] == '\t') {
                    if (soft == 0)
                        *textlen -= 3;
                    else
                        *textlen -= 2;
                    *pos = buf + i + 1;
                    *len = fill - i - 1;
                    return 1;
                }
                if (soft == 0)
                    *textlen -= 3;
                else
                    *textlen -= 2;
                *pos = buf + i;
                *len = fill - i;
                return 0;
            }
            wait--;
        }
        if (i >= room) {
            (*textlen)--;
            *len = fill - i;
            *pos = buf + i;
            return 1;
        }
    }
    if (lines == 1)
        return -1;
    return -1;
}

static __inline__ int PDI_ScanQpFold(char **pos, int *len, int room, char *buf, int fill, char **text, int *textlen)
{
    int i = 0;
    int cr = 0;
    int soft = 0;
    int lines = 0;
    int esc = 0;
    int eq = 0;
    int wait = 0;

    if (text == NULL || textlen == NULL || pos == NULL || len == NULL)
        return -2;
    if (buf == NULL) {
        *pos = NULL;
        *len = 0;
        return -1;
    }
    *textlen = 0;
    *text = buf;
    *pos = buf;
    *len = fill;
    for (i = 0; fill > i; i++) {
        switch (buf[i]) {
        case '\n':
            (*textlen)++;
            if (esc == 0)
                soft = 1;
            if (cr == 1)
                soft = 0;
            lines++;
            cr = 0;
            wait = 1 - eq;
            break;
        case '\\':
            (*textlen)++;
            esc = 1;
            cr = 0;
            soft = 0;
            eq = 0;
            break;
        case '=':
            (*textlen)++;
            eq = 1;
            cr = 0;
            esc = 0;
            break;
        case '\t':
        case ' ':
            (*textlen)++;
            if (i == 0)
                *buf = '=';
            break;
        case '\r':
            (*textlen)++;
            cr = 1;
            break;
        default:
            cr = 0;
            esc = 0;
            eq = 0;
            (*textlen)++;
            break;
        }
        if (lines > 0) {
            if (wait == 0) {
                if (eq == 1) {
                    *pos = buf + i + 1;
                    *textlen -= 3;
                    *len = fill - i - 1;
                    return 1;
                }
                if (buf[i] == ' ' || buf[i] == '\t') {
                    if (soft == 0) {
                        *textlen -= 3;
                        *pos = buf + i + 1;
                        *len = fill - i - 1;
                    } else {
                        *pos = buf + i + 1;
                        *textlen -= 2;
                        *len = fill - i - 1;
                    }
                    return 1;
                }
                if (soft == 0)
                    *textlen -= 3;
                else
                    *textlen -= 2;
                *pos = buf + i;
                *len = fill - i;
                return 0;
            }
            wait--;
        }
        if (i >= room) {
            *pos = buf + i;
            (*textlen)--;
            *len = fill - i;
            return 1;
        }
    }
    if (lines == 1) {
        if (soft == 0)
            *textlen -= 2;
        else
            *textlen -= 1;
        *pos = buf + i;
        *len = fill - i;
    }
    return -1;
}

static __inline__ __attribute__((always_inline)) int PDI_ScanLine(char *buf, int fill, PDINode **tok, char **pos, int *len)
{
    PDINode *node;
    char *p;
    int n;
    int m;
    int r;
    int s;
    int i;
    char *q;
    char c;
    char sep;
    int qp = 0;
    PDIValue **link = NULL;
    int begin = 0;

    *pos = buf;
    *len = fill;
    if (PDI_NewNode(tok) < 0)
        return -2;
    node = *tok;
    PDI_SkipBlankLines(buf, fill, pos, len);
    p = *pos;
    n = *len;
    if (n == 0)
        return -1;
    r = PDI_ScanGroup(p, n, &node->group, &node->grouplen, pos, len);
    switch (r) {
    case -2:
        return r;
    case -1:
        return r;
    case 0:
        break;
    case 1:
        return r;
    case 2:
        return r;
    default:
        return r;
    }
    p = *pos;
    n = *len;
    if (n == 0)
        return -1;
    if (*p == '.') {
        n--;
        p++;
    }
    r = PDI_ScanName(p, n, &node->name, &node->namelen, pos, len);
    if (r != 0)
        return r;
    if (node->namelen > 0 && node->namelen < 0x40)
        PDI_ToUpper(node->name, node->namelen);
    if (node->namelen > 2 && PDI_Equal("END", 3, node->name, 3) == 0) {
        node->namelen = PDI_TrimRight(node->name, node->namelen);
        begin = 2;
    }
    if (node->namelen > 4 && begin == 0 && PDI_Equal("BEGIN", 5, node->name, 5) == 0) {
        node->namelen = PDI_TrimRight(node->name, node->namelen);
        begin = 1;
    }
    p = *pos;
    n = *len;
    if (n == 0)
        return -1;
    if (*p == ';') {
        for (n--, p++; n > 0; n--, p++) {
            if (node->values == NULL)
                link = &node->values;
            if (PDI_NewValue(link) < 0)
                return -2;
            r = PDI_ScanParam(p, n, *link, &(*link)->name, &(*link)->namelen, &(*link)->text, &(*link)->len, pos, len);
            if (r < 0)
                return r;
            if ((*link)->type == 1 && PDI_Equal((*link)->text, (*link)->len, "QUOTED-PRINTABLE", 16) == 0)
                qp = 1;
            if (n == *len)
                break;
            p = *pos;
            n = *len;
            if (n == 0)
                return -1;
            if (*p == ':')
                break;
            link = &(*link)->next;
        }
    }
    if (n == 0)
        return -1;
    n--;
    p++;
    if (n == 0)
        return -1;
    if (PDI_Equal("MESSAGE-ID", pdi_properties[38].len, node->name, 10) == 0
        || PDI_Equal("MIME-VERSION", pdi_properties[39].len, node->name, 12) == 0
        || PDI_Equal("CONTENT-TYPE", pdi_properties[40].len, node->name, 12) == 0
        || PDI_Equal("CONTENT-TRANSFER-ENCODING", pdi_properties[41].len, node->name, 25) == 0
        || PDI_Equal("CONTENT-ID", pdi_properties[42].len, node->name, 10) == 0
        || PDI_Equal("CONTENT-DESCRIPTION", pdi_properties[43].len, node->name, 19) == 0
        || PDI_Equal("CONTENT-DISPOSITION", pdi_properties[44].len, node->name, 19) == 0) {
        sep = 0;
        PDI_PropertyId(node->name, &node->prop);
        while (n > 0) {
            if (node->values == NULL)
                link = &node->values;
            if (PDI_NewValue(link) < 0) {
                r = -2;
                break;
            }
            m = n;
            q = p;
            for (i = 0; i < m; i++) {
                c = p[i];
                if (c == ':' || c == ';' || c == ' ') {
                } else if (c == '\n') {
                } else if (c == '\r') {
                } else if (c == '\t') {
                } else
                    break;
                n--;
                q++;
            }
            r = PDI_ScanMimeParam(q, n, *link, &(*link)->name, &(*link)->namelen, &(*link)->text, &(*link)->len, pos, len);
            s = PDI_NextParam(*pos, *len, &sep);
            if (s != 0) {
                if (s == 2)
                    r = 0;
                else if (s == -1)
                    r = -1;
                break;
            }
            r = 0;
            if (n == *len)
                break;
            p = *pos;
            n = *len;
            if (n == 0) {
                r = -1;
                break;
            }
            link = &(*link)->next;
        }
    } else if (qp == 0) {
        r = PDI_ScanValue(p, n, &node->text, &node->len, pos, len);
    } else {
        r = PDI_ScanQpValue(p, n, &node->text, &node->len, pos, len);
    }
    if (begin != 0 && PDI_TrimLeft(node->text, node->len, (const char **)&node->text, &node->len) < 0)
        return -2;
    if (r == -1 && begin == 2 && PDI_Equal("VCARD", 5, node->text, node->len) == 0) {
        *pos = NULL;
        *len = 0;
        r = 0;
    }
    return r;
}

static __inline__ void PDI_Decode(PDIContext *ctx, char *dst, int size, char *src, int srclen, unsigned int enc,
                                  unsigned int cs, unsigned int *encoding, unsigned int *charset)
{
    unsigned int dcs = ctx->charset;
    unsigned int denc = ctx->encoding;
    int copy = 0;

    if (dst != NULL) if (src != NULL) {
        if (enc > 4)
            enc = denc;
        if (cs > 8)
            cs = dcs;
        switch (enc) {
        case 0:
        case 1:
            switch (cs) {
            case 0:
            case 4:
            case 6:
                copy = 1;
                break;
            case 1:
                if (StarRec_PAL_strncpy(dst, src, srclen) != NULL) {
                    dst[srclen] = 0;
                    PDI_Utf8Length(dst);
                } else {
                    copy = 1;
                }
                break;
            case 2:
                copy = PDI_Utf16ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 3:
                copy = PDI_Latin1ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 5:
                copy = PDI_GreekToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 7:
                copy = PDI_Latin9ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 8:
                copy = PDI_SjisToUtf8To(src, srclen, dst, size) != 0;
                break;
            default:
                copy = PDI_Latin1ToUtf8To(src, srclen, dst, size) != 0;
                break;
            }
            break;
        case 2:
            switch (cs) {
            case 0:
            case 4:
            case 6:
                copy = 1;
                break;
            case 1:
                if (StarRec_PAL_strncpy(dst, src, srclen) != NULL) {
                    dst[srclen] = 0;
                    PDI_Utf8Length(dst);
                } else {
                    copy = 1;
                }
                break;
            case 2:
                if ((srclen > 1 && (unsigned char)src[0] == 0xfe && (unsigned char)src[1] == 0xff)
                    || (srclen > 1 && (unsigned char)src[0] == 0xff && (unsigned char)src[1] == 0xfe)) {
                    src += 2;
                    srclen -= 2;
                }
                copy = PDI_Utf16ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 3:
                copy = PDI_Latin1ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 5:
                copy = PDI_GreekToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 7:
                copy = PDI_Latin9ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 8:
                copy = PDI_SjisToUtf8To(src, srclen, dst, size) != 0;
                break;
            default:
                copy = PDI_Latin1ToUtf8To(src, srclen, dst, size) != 0;
                break;
            }
            break;
        case 3:
            switch (cs) {
            case 0:
            case 4:
            case 6:
                copy = 1;
                break;
            case 1:
                copy = PDI_QpDecodeTo(src, srclen, dst, size) != 0;
                break;
            case 2:
                copy = PDI_Utf16ToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 3:
                copy = PDI_QpLatin1DecodeTo(src, srclen, dst, size) != 0;
                break;
            case 5:
                copy = PDI_GreekToUtf8To(src, srclen, dst, size) != 0;
                break;
            case 7:
                copy = PDI_QpLatin9DecodeTo(src, srclen, dst, size) != 0;
                break;
            case 8:
                copy = PDI_QpSjisDecodeTo(src, srclen, dst, size) != 0;
                break;
            default:
                copy = PDI_QpLatin1DecodeTo(src, srclen, dst, size) != 0;
                break;
            }
            break;
        case 4:
            if (srclen > 0)
                PDI_TrimLeft(src, srclen, (const char **)&src, &srclen);
            copy = 1;
            break;
        default:
            if (cs == 8)
                copy = PDI_SjisToUtf8To(src, srclen, dst, size) != 0;
            else
                copy = 1;
            break;
        }
        if (copy && srclen <= size) {
            if (PDI_Utf8IsValid(src) == 1)
                StarRec_PAL_strncpy(dst, src, size);
            else
                PDI_Utf8CopyChars(dst, "\0", size);
        }
    }
    *encoding = enc;
    *charset = cs;
}

static __inline__ void PDI_Utf8Clean(char *text, int *len)
{
    unsigned int n = StarRec_PAL_strlen(text);
    unsigned int count = 0;
    unsigned int i;
    int bad = 0;

    if (text != NULL && len != NULL) {
        *len = n;
        if (PDI_Utf8IsValid(text) == 0) {
            for (i = 0; n > i; i++) {
                switch ((unsigned char)text[i]) {
                case 0xc0:
                case 0xc1:
                case 0xf5:
                case 0xf6:
                case 0xf7:
                case 0xf8:
                case 0xf9:
                case 0xfa:
                case 0xfb:
                case 0xfc:
                case 0xfd:
                case 0xfe:
                case 0xff:
                    bad = 1;
                    text[i] = 0;
                    break;
                default:
                    if (bad == 1)
                        text[i] = 0;
                    else
                        count++;
                    break;
                }
            }
            *len = count;
        }
    }
}

static int PDI_ParseLines(PDIContext *ctx, int state, char *bf, int fl, PDINode **t, char **pos, int *len)
{
    char *buf;
    int fill;
    PDINode **tok;
    unsigned int encoding = 5;
    unsigned int charset = 9;
    int ret = -1;
    int stop = 0;
    int add = 0;
    int first = 0;
    PDINode **last;
    PDINode *node;
    PDIValue *v;
    int rawlen;
    int room;
    int prop;
    int id;
    int id2;
    int r;
    int i;

    if (ctx != NULL) {
        if (bf != NULL) {
            if (fl > 0) {
                ret = -2;
                if (t != NULL) {
                    if (pos != NULL) {
                        if (len != NULL) {
                            buf = bf;
                            fill = fl;
                            tok = t;
                            if (ctx->state1328 == 0)
                                ctx->state1328 = -1;
                            if (ctx->state1328 != -1)
                                first = ctx->cur.id;
                            do {
                                if (ctx->state1328 != -1) {
                                    rawlen = PDI_DataLen(ctx->name, 0x200);
                                    last = ctx->lastlink;
                                    room = 0x200 - rawlen;
                                    ctx->state12dc = rawlen;
                                    if (last == NULL || (node = *last) == NULL || ctx->lastnode == NULL) {
                                        *pos = buf;
                                        *len = fill;
                                        if (PDI_NewNode(tok) < 0)
                                            return -2;
                                        ctx->lastlink = tok;
                                        ctx->lastnode = *tok;
                                        ctx->nextlink = &(*tok)->next;
                                    } else {
                                        node->group = NULL;
                                        node->grouplen = 0;
                                        node->name = NULL;
                                        node->namelen = 0;
                                        tok = last;
                                    }
                                    node = *tok;
                                    if (ctx->state1384 != 3)
                                        r = PDI_ScanFold(pos, len, room, buf, fill, &node->text, &node->len);
                                    else
                                        r = PDI_ScanQpFold(pos, len, room, buf, fill, &node->text, &node->len);
                                } else {
                                    r = PDI_ScanLine(buf, fill, tok, pos, len);
                                }
                                if (r < 0) {
                                    *pos = buf;
                                    *len = fill;
                                    if (ctx->nodes == *tok)
                                        ctx->nodes = NULL;
                                    ctx->lastnode = NULL;
                                    ctx->lastlink = NULL;
                                    ctx->nextlink = NULL;
                                    ret = -2;
                                    if (PDI_FreeNodes(tok) == 0)
                                        ret = r;
                                    if (ctx->nodes != NULL) {
                                        ret = -2;
                                        if (PDI_FreeNodes(&ctx->nodes) == 0)
                                            ret = r;
                                    }
                                    stop = 1;
                                    ctx->cur.id = first;
                                } else {
                                    (*tok)->prop = -1;
                                    ret = r;
                                    for (i = 0; pdi_properties[i].id < 0x2d; i++) {
                                        if (PDI_Equal(pdi_properties[i].name, pdi_properties[i].len, (*tok)->name,
                                                      (*tok)->namelen) == 0) {
                                            (*tok)->prop = pdi_properties[i].id;
                                            break;
                                        }
                                        if (i == 37 && (*tok)->name != NULL && (*tok)->namelen != 0
                                            && StarRec_PAL_strncmp((*tok)->name, pdi_properties[37].name,
                                                                   pdi_properties[37].len) == 0) {
                                            (*tok)->prop = pdi_properties[37].id;
                                            break;
                                        }
                                    }
                                    if ((unsigned int)((*tok)->prop - 0x26) > 6) {
                                        if ((*tok)->prop != -1) {
                                            register char *dst __asm__("r13");
                                            StarRec_PAL_memset(ctx->name, 0, 0x201);
                                            room = 0x200;
                                            rawlen = PDI_DataLen(ctx->name, room);
                                            dst = ctx->name + rawlen;
                                            room -= rawlen;
                                            ctx->state12dc = rawlen;
                                            switch (ret) {
                                            case 0:
                                                add = 1;
                                                first = 1;
                                                if ((*tok)->grouplen < 2) {
                                                    if (ctx->param[0] != 0)
                                                        StarRec_PAL_memset(ctx->param, 0, 0x40);
                                                } else if ((*tok)->grouplen < 0x40) {
                                                    StarRec_PAL_strncpy(ctx->param, (*tok)->group, (*tok)->grouplen);
                                                }
                                                if (PDI_ParamValues(*tok, ctx->list, &ctx->state1380, &ctx->state1384) < 0) {
                                                    stop = 1;
                                                    ret = -2;
                                                }
                                                StarRec_PAL_memset(ctx->group, 0, 0x40);
                                                if ((*tok)->namelen > 0 && (*tok)->namelen < 0x40)
                                                    StarRec_PAL_strncpy(ctx->group, (*tok)->name, (*tok)->namelen);
                                                ctx->state12e4 = 1;
                                                break;
                                            case 1:
                                                node = *tok;
                                                add = 1;
                                                first = 1;
                                                ctx->state1328 = node->prop;
                                                if (node->grouplen < 2) {
                                                    if (ctx->param[0] != 0)
                                                        StarRec_PAL_memset(ctx->param, 0, 0x40);
                                                } else if (node->grouplen < 0x40) {
                                                    StarRec_PAL_strncpy(ctx->param, node->group, node->grouplen);
                                                }
                                                if (PDI_ParamValues(*tok, ctx->list, &ctx->state1380, &ctx->state1384) < 0) {
                                                    stop = 1;
                                                    ret = -2;
                                                }
                                                if (ctx->state1384 != 4)
                                                    (*tok)->prop = -1;
                                                StarRec_PAL_memset(ctx->group, 0, 0x40);
                                                if ((*tok)->namelen > 1 && (*tok)->namelen < 0x40)
                                                    StarRec_PAL_strncpy(ctx->group, (*tok)->name, (*tok)->namelen);
                                                ctx->state12e4 = 0;
                                                break;
                                            case 2:
                                                add = 1;
                                                (*tok)->prop = ctx->state1328;
                                                ctx->state12e4 = 1;
                                                break;
                                            }
                                            if (add == 1 && (*tok)->len <= room && (*tok)->len > 0) {
                                                StarRec_PAL_memcpy(dst, (*tok)->text, (*tok)->len);
                                                ctx->state12dc = PDI_DataLen(ctx->name, 0x200);
                                            }
                                        } else {
                                            register char *dst __asm__("r13");
                                            room = 0x200;
                                            rawlen = PDI_DataLen(ctx->name, room);
                                            dst = ctx->name + rawlen;
                                            room -= rawlen;
                                            ctx->state12dc = rawlen;
                                            switch (ret) {
                                            case 0:
                                                (*tok)->prop = ctx->state1328;
                                                ctx->state1328 = -1;
                                                ctx->state12e4 = 1;
                                                add = 1;
                                                break;
                                            case 1:
                                                ctx->state12e4 = 0;
                                                node = *tok;
                                                add = 1;
                                                if (room >= node->len) {
                                                    room -= node->len;
                                                    if (room < 0x50)
                                                        node->prop = ctx->state1328;
                                                } else {
                                                    node->len = room - 1;
                                                    node->prop = ctx->state1328;
                                                }
                                                break;
                                            case 2:
                                                (*tok)->prop = ctx->state1328;
                                                ctx->state12e4 = 1;
                                                add = 1;
                                                break;
                                            }
                                            if (add == 1 && (*tok)->len > 0) {
                                                if (PDI_InList(0x12, ctx->cur.list) == 1) {
                                                    node = *tok;
                                                    PDI_TrimLeft(node->text, node->len, (const char **)&node->text, &node->len);
                                                }
                                                StarRec_PAL_memcpy(dst, (*tok)->text, (*tok)->len);
                                                ctx->state12dc = PDI_DataLen(ctx->name, 0x200);
                                            }
                                        }
                                    }
                                    prop = (*tok)->prop;
                                    if ((unsigned int)(prop - 0x26) > 6) if (prop != -1) {
                                        if (ctx->state12dc <= 0x200) {
                                            StarRec_PAL_memset(ctx->value, 0, 0x801);
                                            PDI_Decode(ctx, ctx->value, 0x800, ctx->name, ctx->state12dc, ctx->state1384, ctx->state1380,
                                                       &encoding, &charset);
                                            PDI_Utf8Clean(ctx->value, &ctx->state12e0);
                                            ctx->state12e0 = StarRec_PAL_strlen(ctx->value);
                                            if (encoding != 4) {
                                                prop = (*tok)->prop;
                                                if (prop != 6 && prop != 30 && prop != 16 && prop != 15)
                                                    PDI_Unescape(ctx->value, ctx->state12e0, &ctx->state12e0, 0x800);
                                            }
                                            StarRec_PAL_memset(ctx->name, 0, 0x201);
                                            ctx->state12dc = PDI_DataLen(ctx->name, 0x200);
                                            if (first == 1) {
                                                ctx->state132c = -1;
                                                StarRec_PAL_memset(&ctx->values, 0, sizeof(PDIList));
                                                ctx->values.count = 0;
                                                for (i = 0; i < 10; i++)
                                                    ctx->values.e[i].type = -1;
                                            }
                                            ctx->values.count = 1;
                                            ctx->values.e[0].type = -1;
                                            ctx->values.e[0].ptr = ctx->value;
                                            ctx->values.e[0].len = ctx->state12e0;
                                            ctx->values.e[0].flag = ctx->state12e4;
                                            ctx->cur.group = ctx->group;
                                            ctx->cur.id = first;
                                            ctx->cur.prop = (*tok)->prop;
                                            ctx->cur.list = ctx->list;
                                            ctx->cur.charset = charset;
                                            ctx->cur.encoding = encoding;
                                            ctx->cur.value = &ctx->values;
                                        }
                                        PDI_Status(ctx, &ctx->cur, &ctx->status, ret, *len, 2);
                                    }
                                    switch ((*tok)->prop) {
                                    case 0:
                                        if (pdi_properties[0].hook != NULL)
                                            pdi_properties[0].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 1:
                                        if (pdi_properties[1].hook != NULL)
                                            pdi_properties[1].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 2:
                                        if (pdi_properties[2].hook != NULL)
                                            pdi_properties[2].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 3:
                                        if (pdi_properties[3].hook != NULL)
                                            pdi_properties[3].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 4:
                                        if (pdi_properties[4].hook != NULL)
                                            pdi_properties[4].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 5:
                                        if (pdi_properties[5].hook != NULL)
                                            pdi_properties[5].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 6:
                                        if (pdi_properties[6].hook != NULL)
                                            pdi_properties[6].hook();
                                        PDI_SplitValue((*tok)->prop, ctx->state12e4, &ctx->values, &ctx->state132c);
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 7:
                                        if (pdi_properties[7].hook != NULL)
                                            pdi_properties[7].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 8:
                                        if (pdi_properties[8].hook != NULL)
                                            pdi_properties[8].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 9:
                                        if (pdi_properties[9].hook != NULL)
                                            pdi_properties[9].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 10:
                                        if (pdi_properties[10].hook != NULL)
                                            pdi_properties[10].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 11:
                                        if (pdi_properties[11].hook != NULL)
                                            pdi_properties[11].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 12:
                                        if (pdi_properties[12].hook != NULL)
                                            pdi_properties[12].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 13:
                                        if (pdi_properties[13].hook != NULL)
                                            pdi_properties[13].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 14:
                                        if (pdi_properties[14].hook != NULL)
                                            pdi_properties[14].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 15:
                                        if (pdi_properties[15].hook != NULL)
                                            pdi_properties[15].hook();
                                        PDI_SplitValue((*tok)->prop, ctx->state12e4, &ctx->values, &ctx->state132c);
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 16:
                                        if (pdi_properties[16].hook != NULL)
                                            pdi_properties[16].hook();
                                        PDI_SplitValue((*tok)->prop, ctx->state12e4, &ctx->values, &ctx->state132c);
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 17:
                                        if (pdi_properties[17].hook != NULL)
                                            pdi_properties[17].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 18:
                                        if (pdi_properties[18].hook != NULL)
                                            pdi_properties[18].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 19:
                                        if (pdi_properties[19].hook != NULL)
                                            pdi_properties[19].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 20:
                                        if (pdi_properties[20].hook != NULL)
                                            pdi_properties[20].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 21:
                                        if (pdi_properties[21].hook != NULL)
                                            pdi_properties[21].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 22:
                                        if (pdi_properties[22].hook != NULL)
                                            pdi_properties[22].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 23:
                                        if (pdi_properties[23].hook != NULL)
                                            pdi_properties[23].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 24:
                                        if (pdi_properties[24].hook != NULL)
                                            pdi_properties[24].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 25:
                                        if (pdi_properties[25].hook != NULL)
                                            pdi_properties[25].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 26:
                                        if (pdi_properties[26].hook != NULL)
                                            pdi_properties[26].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 27:
                                        if (pdi_properties[27].hook != NULL)
                                            pdi_properties[27].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 28:
                                        if (pdi_properties[28].hook != NULL)
                                            pdi_properties[28].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 29:
                                        if (pdi_properties[29].hook != NULL)
                                            pdi_properties[29].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 30:
                                        if (pdi_properties[30].hook != NULL)
                                            pdi_properties[30].hook();
                                        if (PDI_InList(0x44, ctx->cur.list) != 1 && PDI_InList(0x46, ctx->cur.list) != 1
                                            && PDI_InList(0x45, ctx->cur.list) != 1)
                                            PDI_SplitValue((*tok)->prop, ctx->state12e4, &ctx->values, &ctx->state132c);
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 31:
                                        if (pdi_properties[31].hook != NULL)
                                            pdi_properties[31].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 32:
                                        if (pdi_properties[32].hook != NULL)
                                            pdi_properties[32].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 33:
                                        if (pdi_properties[33].hook != NULL)
                                            pdi_properties[33].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 34:
                                        if (pdi_properties[34].hook != NULL)
                                            pdi_properties[34].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 35:
                                        if (pdi_properties[35].hook != NULL)
                                            pdi_properties[35].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 36:
                                        if (pdi_properties[36].hook != NULL)
                                            pdi_properties[36].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 37:
                                        if (pdi_properties[37].hook != NULL)
                                            pdi_properties[37].hook();
                                        r = ((PDICallback)ctx->callback)(ctx->user, &ctx->cur);
                                        ret = 0;
                                        if (r != 0)
                                            ret = 3;
                                        stop = r != 0;
                                        first = 0;
                                        break;
                                    case 38:
                                    case 39:
                                    case 42:
                                    case 43:
                                    case 44:
                                        if (pdi_properties[40].hook != NULL)
                                            pdi_properties[40].hook();
                                        first = 0;
                                        stop = 0;
                                        ret = 0;
                                        break;
                                    case 40:
                                        if (pdi_properties[40].hook != NULL)
                                            pdi_properties[40].hook();
                                        id = -1;
                                        for (v = (*tok)->values; v != NULL; v = v->next) {
                                            if (v->type == 2) {
                                                PDI_ToUpper(v->text, v->len);
                                                PDI_ParamId(v->text, &id);
                                            }
                                            if (v->type == 1) {
                                                PDI_ToUpper(v->text, v->len);
                                                PDI_ParamId(v->text, &id);
                                            }
                                        }
                                        first = 0;
                                        stop = 0;
                                        ret = 0;
                                        break;
                                    case 41:
                                        if (pdi_properties[40].hook != NULL)
                                            pdi_properties[40].hook();
                                        v = (*tok)->values;
                                        id2 = -1;
                                        PDI_ToUpper(v->text, v->len);
                                        PDI_ParamId(v->text, &id2);
                                        first = 0;
                                        stop = 0;
                                        ret = 0;
                                        break;
                                    default:
                                        PDI_Status(ctx, &ctx->cur, &ctx->status, ret, *len, 3);
                                        break;
                                    }
                                    if (ctx->nodes == NULL)
                                        ctx->nodes = *tok;
                                    ctx->lastlink = tok;
                                    ctx->lastnode = *tok;
                                    tok = &(*tok)->next;
                                    ctx->nextlink = tok;
                                    buf = *pos;
                                    fill = *len;
                                    if (ctx->state12e4 == 1) {
                                        StarRec_PAL_memset(ctx->group, 0, 0x40);
                                        StarRec_PAL_memset(ctx->list, -1, 0x28);
                                        StarRec_PAL_memset(&ctx->values, 0, sizeof(PDIList));
                                        ctx->values.count = 0;
                                        for (i = 0; i < 10; i++)
                                            ctx->values.e[i].type = -1;
                                        ctx->cur.prop = -1;
                                        ctx->cur.group = ctx->group;
                                        ctx->state1328 = -1;
                                        ctx->cur.id = 0;
                                        ctx->cur.list = ctx->list;
                                        ctx->cur.charset = 9;
                                        ctx->cur.encoding = 5;
                                        ctx->state12e4 = 0;
                                        ctx->cur.value = &ctx->values;
                                    }
                                }
                                if (stop == 1) {
                                    if (ctx->nodes != NULL)
                                        PDI_FreeNodes(&ctx->nodes);
                                    break;
                                }
                            } while (stop == 0);
                        }
                    }
                }
            }
        }
    }
    return ret;
}
