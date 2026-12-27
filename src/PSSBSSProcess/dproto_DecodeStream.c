/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_item {
    int type;
    char *name;
    int nameLen;
    char *value;
    int valueLen;
    struct dproto_item *next;
};

struct dproto_node {
    char *group;
    int groupLen;
    int type;
    char *name;
    int nameLen;
    struct dproto_item *params;
    char *value;
    int valueLen;
    struct dproto_node *next;
};

struct dproto_tag {
    int id;
    const char *str;
    int len;
    void (*fn)(void);
};

struct dproto_field {
    const char *p;
    int len;
};

struct dproto_fields5 {
    struct dproto_field last;
    struct dproto_field first;
    struct dproto_field middle;
    struct dproto_field prefix;
    struct dproto_field suffix;
};

struct dproto_fields7 {
    struct dproto_field poBox;
    struct dproto_field extended;
    struct dproto_field street;
    struct dproto_field city;
    struct dproto_field region;
    struct dproto_field postal;
    struct dproto_field country;
};

struct dproto_params {
    unsigned char f0;
    int encoding;
    int charset;
    unsigned char flag[73];
    char name[32];
    unsigned char other;
};

struct dproto_nameText {
    int f0;
    char pad4[0x3d8 - 4];
    char full[257];
    char last[257];
    char first[129];
    char middle[65];
    char prefix[65];
    char suffix[65];
};

struct dproto_adrText {
    char poBox[65];
    char extended[65];
    char street[257];
    char city[129];
    char region[65];
    char postal[65];
    char country[129];
};

struct dproto_orgText {
    char company[257];
    char unit[4][129];
};

struct dproto_raw {
    int status;
    char *text;
    int len;
};

struct dproto_streamResult {
    struct dproto_node *first;
    struct dproto_node *cur;
    struct dproto_node **last;
    struct dproto_node **tail;
    struct dproto_fields5 name;
    struct dproto_fields5 sound;
    struct dproto_nameText nameText;
    struct dproto_nameText soundText;
    int cls;
    char uid[16];
    struct dproto_params params;
    char bday[6];
    struct dproto_adrText adrText;
    struct dproto_orgText orgText;
    struct dproto_fields7 adr;
    struct dproto_fields5 org;
    int type;
    struct dproto_raw raw;
    char pad15b0[0x1628 - 0x15b0];
    int charset;
    char group[64];
    char line[512];
    int lineLen;
    char text[2049];
    int textLen;
    int complete;
    char tag[64];
};

int dproto_FreeList(struct dproto_node **head) __asm__("FUN_080aec34");
int dproto_NewList(struct dproto_node **out) __asm__("FUN_080af31c");
int dproto_MemCompare(const char *a, int alen, const char *b, int blen) __asm__("FUN_080aec88");
int dproto_SplitName(const char *s, int n, struct dproto_fields5 *a) __asm__("FUN_080aecb8");
int dproto_SplitAdr(const char *s, int n, struct dproto_fields7 *a) __asm__("FUN_080aed98");
int dproto_SplitInfo(const char *s, int n, struct dproto_fields5 *a) __asm__("FUN_080aeea4");
int dproto_ParseNode(char *data, int len, struct dproto_node **node, char **rest, int *restLen) __asm__("FUN_080af39c");
int dproto_GetParams(struct dproto_node *list, struct dproto_params *out) __asm__("FUN_080afc34");
void dproto_Convert(char *dst, int dstSize, const char *src, int srcLen, unsigned int enc, int charset, int target) __asm__("FUN_080b0060");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08047db4");

extern struct dproto_tag dproto_tags[] __asm__("d_0839f4d8");
extern const char s_public[] __asm__("s_082d2de8");
extern const char s_private[] __asm__("s_082d2df0");
extern const char s_confidential[] __asm__("s_082d2df8");

int dproto_DecodeStream(void *self, int mode, char *src, int srcLen, struct dproto_node **head,
                        struct dproto_streamResult *res, char **rest, int *restLen) __asm__("FUN_080b01cc");

static __inline__ int sDproto_ScanValue(char *data, int len, char **out, int *outLen, char **rest, int *restLen, int max)
{
    int none = 0;
    int i = 0;
    int cr = 0;
    int lines = 0;
    int ws = 0;
    int fold = 0;
    register int seen __asm__("r1");

    if (out == 0 || outLen == 0 || rest == 0 || restLen == 0)
        return -2;
    if (data == 0) {
        *rest = data;
        *restLen = (int)data;
        return -1;
    }
    *out = data;
    *outLen = 0;
    *rest = data;
    *restLen = len;
    for (i = 0; len > i; i++) {
        switch (data[i]) {
        case '\r':
            cr = 1;
            (*outLen)++;
            break;
        case '\n':
            (*outLen)++;
            seen = cr;
            if (seen != 0) {
                cr = none;
                lines++;
                *outLen -= 2;
                *rest = data + i + 1;
                *restLen = len - i - 1;
                if (lines == 1)
                    fold = 2;
            }
            break;
        case '\t':
        case ' ':
            if (lines == 1) {
                lines = 0;
                ws++;
            }
            (*outLen)++;
            break;
        default:
            cr = 0;
            ws = 0;
            (*outLen)++;
            break;
        }
        if (fold > 0) {
            if (fold == 1) {
                (*outLen)--;
                if (ws > 0) {
                    *rest = data + i + 1;
                    *restLen = len - i - 1;
                    return 1;
                }
                return lines != 1 ? -1 : 0;
            }
            fold--;
        }
        if (i + 1 >= max) {
            (*outLen)--;
            *rest = data + i;
            *restLen = len - i;
            return 1;
        }
    }
    if (lines == 1)
        return -1;
    return -1;
}

static __inline__ int sDproto_ScanValueQP(char *data, int len, char **out, int *outLen, char **rest, int *restLen, int max)
{
    int i = 0;
    int cr = 0;
    int lines = 0;
    int ws = 0;
    int fold = 0;
    int eq = 0;

    if (out == 0 || outLen == 0 || rest == 0 || restLen == 0)
        return -2;
    if (data == 0) {
        *rest = data;
        *restLen = (int)data;
        return -1;
    }
    *out = data;
    *outLen = 0;
    *rest = data;
    *restLen = len;
    for (i = 0; len > i; i++) {
        switch (data[i]) {
        case '\r':
            cr = 1;
            (*outLen)++;
            break;
        case '\n':
            { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
            (*outLen)++;
            if (cr != 0) {
                if (eq == 1) {
                    *outLen -= 3;
                    *rest = data + i + 1;
                    *restLen = len - i - 1;
                    return 1;
                }
                lines++;
                cr = 0;
                *outLen -= 2;
                eq = 0;
                *rest = data + i + 1;
                *restLen = len - i - 1;
                if (lines == 1)
                    fold = 2;
            }
            break;
        case '\t':
        case ' ':
            if (lines == 1) {
                ws++;
                lines = 0;
            }
            (*outLen)++;
            break;
        case '=':
            eq = 1;
            (*outLen)++;
            break;
        default:
            cr = 0;
            ws = 0;
            eq = 0;
            (*outLen)++;
            break;
        }
        if (fold > 0) {
            if (fold == 1) {
                (*outLen)--;
                if (ws > 0) {
                    *rest = data + i + 1;
                    *restLen = len - i - 1;
                    return 1;
                }
                return lines != 1 ? -1 : 0;
            }
            fold--;
        }
        if (i + 1 >= max) {
            (*outLen)--;
            *rest = data + i;
            *restLen = len - i;
            return 1;
        }
    }
    return lines == 1 ? 0 : -1;
}

#define CALL_TAG() \
    if (dproto_tags[i].fn) \
        dproto_tags[i].fn()

#define SET_RAW() \
    if (res->text != 0) { \
        res->raw.status = ret; \
        res->raw.text = res->text; \
        res->raw.len = res->textLen; \
    }

#define COPY_FIELD(dst, src) \
    if (src.len > 0) \
        StarRec_PAL_strncpy(dst, src.p, src.len)

int dproto_DecodeStream(void *self, int mode, char *src, int srcLen, struct dproto_node **head,
                        struct dproto_streamResult *res, char **rest, int *restLen)
{
    char *data;
    int len;
    struct dproto_node **list;
    int ret;
    int done = 0;
    char *dst;
    int copy = 0;
    int room;
    int r;
    int i;
    int groupLen;
    int n;

    ret = -2;
    if (self == 0)
        goto out;
    if (res == 0)
        goto out;
    if (head == 0)
        goto out;
    if (rest == 0)
        goto out;
    if (restLen == 0)
        goto out;
    ret = -1;
    if (src == 0)
        goto out;
    data = src;
    if (0) {
fail:
        return -2;
    }
    list = head;
    res->cls = 1;
    len = srcLen;
    if (res->type == 0)
        res->type = -1;
    do {
        if (res->type != -1) {
            room = sizeof res->line;
            n = StarRec_PAL_strlen(res->line);
            room -= n;
            res->lineLen = n;
            if (res->last == 0 || *res->last == 0 || res->cur == 0) {
                *rest = data;
                *restLen = len;
                if (dproto_NewList(list) < 0)
                    goto fail;
                res->last = list;
                res->cur = *list;
                res->tail = &(*list)->next;
            } else {
                list = res->last;
                (*list)->group = 0;
                (*list)->groupLen = 0;
                (*list)->name = 0;
                (*list)->nameLen = 0;
            }
            if (res->params.encoding != 3)
                r = sDproto_ScanValue(data, len, &(*list)->value, &(*list)->valueLen, rest, restLen, room);
            else
                r = sDproto_ScanValueQP(data, len, &(*list)->value, &(*list)->valueLen, rest, restLen, room);
        } else
            r = dproto_ParseNode(data, len, list, rest, restLen);
        if (r < 0) {
            *rest = data;
            *restLen = len;
            if (res->first == *list)
                res->first = 0;
            res->cur = 0;
            res->last = 0;
            res->tail = 0;
            if (dproto_FreeList(list) != 0)
                ret = -2;
            else
                ret = r;
            if (res->first != 0) {
                if (dproto_FreeList(&res->first) != 0)
                    ret = -2;
                else
                    ret = r;
            }
            done = 1;
        } else {
            ret = r;
            (*list)->type = -1;
            for (i = 0; dproto_tags[i].id != -1; i++) {
                if (dproto_MemCompare(dproto_tags[i].str, dproto_tags[i].len, (*list)->name, (*list)->nameLen) == 0) {
                    (*list)->type = dproto_tags[i].id;
                    break;
                }
                if (i == 38 && (*list)->name != 0 && (*list)->nameLen != 0) {
                    if (StarRec_PAL_strncmp((*list)->name, dproto_tags[i].str, dproto_tags[i].len) == 0) {
                        (*list)->type = dproto_tags[i].id;
                        break;
                    }
                }
            }
            if ((*list)->type != -1) {
                StarRec_PAL_memset(res->line, 0, sizeof res->line);
                room = sizeof res->line;
                n = StarRec_PAL_strlen(res->line);
                dst = res->line + n;
                room -= n;
                res->lineLen = n;
                switch (ret) {
                case 0:
                    copy = 1;
                    if ((*list)->groupLen > 1) {
                        if ((*list)->groupLen <= 63)
                            StarRec_PAL_strncpy(res->group, (*list)->group, (*list)->groupLen);
                    } else if (res->group[0] != 0)
                        StarRec_PAL_memset(res->group, 0, sizeof res->group);
                    if (dproto_GetParams(*list, &res->params) < 0) {
                        done = 1;
                        ret = -2;
                    }
                    StarRec_PAL_memset(res->tag, 0, sizeof res->tag);
                    if ((*list)->nameLen > 1 && (*list)->nameLen < 64)
                        StarRec_PAL_strncpy(res->tag, (*list)->name, (*list)->nameLen);
                    res->complete = 1;
                    break;
                case 1:
                    copy = 1;
                    groupLen = (*list)->groupLen;
                    res->type = (*list)->type;
                    if (groupLen > 1) {
                        if (groupLen <= 63)
                            StarRec_PAL_strncpy(res->group, (*list)->group, groupLen);
                    } else if (res->group[0] != 0)
                        StarRec_PAL_memset(res->group, 0, sizeof res->group);
                    if (dproto_GetParams(*list, &res->params) < 0) {
                        done = 1;
                        ret = -2;
                    }
                    if (res->params.flag[7] != 1)
                        (*list)->type = -1;
                    StarRec_PAL_memset(res->tag, 0, sizeof res->tag);
                    if ((*list)->nameLen > 1 && (*list)->nameLen < 64)
                        StarRec_PAL_strncpy(res->tag, (*list)->name, (*list)->nameLen);
                    res->complete = 0;
                    break;
                case 2:
                    copy = 1;
                    (*list)->type = res->type;
                    res->type = -1;
                    res->complete = 1;
                    break;
                }
                if (copy == 1) {
                    if (room >= (*list)->valueLen && (*list)->valueLen > 0) {
                        StarRec_PAL_strncpy(dst, (*list)->value, (*list)->valueLen);
                        n = StarRec_PAL_strlen(res->line);
                        res->lineLen = n;
                    }
                }
            } else {
                room = sizeof res->line;
                n = StarRec_PAL_strlen(res->line);
                dst = res->line + n;
                room -= n;
                res->lineLen = n;
                switch (ret) {
                case 0:
                    copy = 1;
                    (*list)->type = res->type;
                    res->type = -1;
                    res->complete = 1;
                    break;
                case 1:
                    copy = 1;
                    res->complete = 0;
                    if (room > (*list)->valueLen) {
                        room -= (*list)->valueLen;
                        if (room < 80)
                            (*list)->type = res->type;
                    } else {
                        (*list)->valueLen = room - 1;
                        (*list)->type = res->type;
                    }
                    break;
                case 2:
                    copy = 1;
                    (*list)->type = res->type;
                    res->type = -1;
                    res->complete = 1;
                    break;
                }
                if (copy == 1) {
                    if ((*list)->valueLen > 0) {
                        StarRec_PAL_strncpy(dst, (*list)->value, (*list)->valueLen);
                        n = StarRec_PAL_strlen(res->line);
                        res->lineLen = n;
                    }
                }
            }
            if ((unsigned int)((*list)->type + 1) > 2 && res->lineLen < 512) {
                StarRec_PAL_memset(res->text, 0, sizeof res->text);
                dproto_Convert(res->text, sizeof res->text, res->line, res->lineLen, res->params.encoding,
                               res->params.charset, res->charset);
                res->textLen = StarRec_PAL_strlen(res->text);
                StarRec_PAL_memset(res->line, 0, sizeof res->line);
                res->lineLen = StarRec_PAL_strlen(res->line);
            }
            switch ((*list)->type) {
            case 0:
                CALL_TAG();
                done = 1;
                ret = 0;
                break;
            case 1:
                CALL_TAG();
                done = 1;
                ret = 0;
                break;
            case 2:
                CALL_TAG();
                StarRec_PAL_memset(res->bday, 0, sizeof res->bday);
                if (res->textLen <= 3)
                    StarRec_PAL_strncpy(res->bday, res->text, 3);
                done = 1;
                ret = 0;
                break;
            case 3:
                CALL_TAG();
                StarRec_PAL_memset(&res->name, 0, sizeof res->name);
                StarRec_PAL_memset(&res->nameText, 0, sizeof res->nameText);
                if (dproto_SplitName(res->text, StarRec_PAL_strlen(res->text), &res->name) == 0) {
                    COPY_FIELD(res->nameText.last, res->name.last);
                    COPY_FIELD(res->nameText.first, res->name.first);
                    COPY_FIELD(res->nameText.middle, res->name.middle);
                    COPY_FIELD(res->nameText.prefix, res->name.prefix);
                    COPY_FIELD(res->nameText.suffix, res->name.suffix);
                }
                done = 1;
                ret = 0;
                break;
            case 4:
                CALL_TAG();
                if (res->textLen < sizeof res->nameText.full)
                    StarRec_PAL_strncpy(res->nameText.full, res->text, res->textLen);
                else
                    StarRec_PAL_strncpy(res->nameText.full, res->text, sizeof res->nameText.full);
                done = 1;
                ret = 0;
                break;
            case 5:
                CALL_TAG();
                SET_RAW();
                done = 1;
                ret = 0;
                break;
            case 6:
                CALL_TAG();
                if (res->params.flag[44] == 1 || res->params.flag[46] == 1 || res->params.flag[45] == 1) {
                    SET_RAW();
                } else {
                    StarRec_PAL_memset(&res->sound, 0, sizeof res->sound);
                    StarRec_PAL_memset(&res->soundText, 0, sizeof res->soundText);
                    if (dproto_SplitName(res->text, StarRec_PAL_strlen(res->text), &res->sound) == 0) {
                        COPY_FIELD(res->soundText.last, res->sound.last);
                        COPY_FIELD(res->soundText.first, res->sound.first);
                        COPY_FIELD(res->soundText.middle, res->sound.middle);
                        COPY_FIELD(res->soundText.prefix, res->sound.prefix);
                        COPY_FIELD(res->soundText.suffix, res->sound.suffix);
                    }
                }
                done = 1;
                ret = 0;
                break;
            case 7:
            case 35:
                CALL_TAG();
                if (res->text != 0 && res->textLen > 0) {
                    char *value = res->text;
                    int valueLen = res->textLen;

                    if (strncmp(value, s_public, valueLen) == 0)
                        res->cls = 1;
                    else if (strncmp(value, s_private, valueLen) == 0)
                        res->cls = 2;
                    else if (strncmp(value, s_confidential, valueLen) == 0)
                        res->cls = 3;
                    else
                        res->cls = 1;
                }
                done = 1;
                ret = 0;
                break;
            case 8:
            case 9:
                CALL_TAG();
                SET_RAW();
                done = 1;
                ret = 0;
                break;
            case 10:
                CALL_TAG();
                StarRec_PAL_memset(&res->adr, 0, sizeof res->adr);
                StarRec_PAL_memset(&res->adrText, 0, sizeof res->adrText);
                if (dproto_SplitAdr(res->text, StarRec_PAL_strlen(res->text), &res->adr) == 0) {
                    COPY_FIELD(res->adrText.poBox, res->adr.poBox);
                    COPY_FIELD(res->adrText.extended, res->adr.extended);
                    if (res->adr.street.p != 0)
                        StarRec_PAL_strncpy(res->adrText.street, res->adr.street.p, res->adr.street.len);
                    COPY_FIELD(res->adrText.city, res->adr.city);
                    COPY_FIELD(res->adrText.region, res->adr.region);
                    COPY_FIELD(res->adrText.postal, res->adr.postal);
                    COPY_FIELD(res->adrText.country, res->adr.country);
                }
                done = 1;
                ret = 0;
                break;
            case 12:
                CALL_TAG();
                StarRec_PAL_memset(&res->org, 0, sizeof res->org);
                StarRec_PAL_memset(&res->orgText, 0, sizeof res->orgText);
                if (dproto_SplitInfo(res->text, StarRec_PAL_strlen(res->text), &res->org) == 0) {
                    COPY_FIELD(res->orgText.company, res->org.last);
                    COPY_FIELD(res->orgText.unit[0], res->org.first);
                    COPY_FIELD(res->orgText.unit[1], res->org.middle);
                    COPY_FIELD(res->orgText.unit[2], res->org.prefix);
                    COPY_FIELD(res->orgText.unit[3], res->org.suffix);
                }
                done = 1;
                ret = 0;
                break;
            case 13:
                CALL_TAG();
                goto raw;
            case 21:
            case 36:
                CALL_TAG();
                if (res->textLen < sizeof res->uid)
                    StarRec_PAL_strncpy(res->uid, res->text, res->textLen);
                else
                    StarRec_PAL_strncpy(res->uid, res->text, sizeof res->uid);
                done = 1;
                ret = 0;
                break;
            case 22:
                CALL_TAG();
                goto raw;
            case 11:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 37:
            case 38:
                CALL_TAG();
raw:
                if (res->text != 0) {
                    res->raw.text = res->text;
                    res->raw.len = res->textLen;
                    res->raw.status = ret;
                }
                done = 1;
                ret = 0;
                break;
            }
            if (res->first == 0)
                res->first = *list;
            res->cur = *list;
            data = *rest;
            res->last = list;
            res->tail = &(*list)->next;
            len = *restLen;
            list = res->tail;
        }
        if (done == 1)
            break;
    } while (done == 0);
out:
    return ret;
}
