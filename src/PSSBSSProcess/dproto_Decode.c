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

struct dproto_params {
    unsigned char f0;
    int encoding;
    int charset;
    unsigned char flag[73];
    char name[32];
    unsigned char other;
};

struct dproto_number {
    char num[68];
    int type;
};

struct dproto_result {
    struct dproto_node *first;
    struct dproto_node *cur;
    struct dproto_node *last;
    struct dproto_node **tail;
    struct dproto_fields5 name;
    struct dproto_fields5 sound;
    char fullName[356 - 96];
    struct dproto_number tel[10];
    char pad1076[1920 - 1076];
    char soundName[3744 - 1920];
    int cls;
    char uid[5672 - 3748];
    int charset;
};

int dproto_NewList(struct dproto_node **out) __asm__("FUN_080af31c");
int dproto_NewItem(struct dproto_item **out) __asm__("FUN_080af360");
int dproto_FreeList(struct dproto_node **head) __asm__("FUN_080aec34");
char *dproto_ToUpper(char *s, int n) __asm__("FUN_080af064");
int dproto_MemCompare(const char *a, int alen, const char *b, int blen) __asm__("FUN_080aec88");
int dproto_TrimLen(const char *s, int len) __asm__("FUN_080af114");
int dproto_SkipWs(const char *s, int len, char **out, int *outlen) __asm__("FUN_080af00c");
int dproto_SplitLine(char *data, int len, int *type, char **name, int *nameLen, char **value, int *valueLen,
                     char **rest, int *restLen) __asm__("FUN_080af14c");
int dproto_SplitName(const char *s, int n, struct dproto_fields5 *a) __asm__("FUN_080aecb8");
int dproto_GetParams(struct dproto_node *list, struct dproto_params *out) __asm__("FUN_080afc34");
void dproto_Convert(char *dst, int dstSize, const char *src, int srcLen, unsigned int enc, int charset, int target) __asm__("FUN_080b0060");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08047db4");
int StarRec_UTF8_strlen(const char *s);
char *StarRec_UTF8_strncpy(char *d, const char *s, int n);
char *StarRec_UTF8_strncat(char *d, const char *s, int n);

extern struct dproto_tag dproto_tags[] __asm__("d_0839f4d8");
extern const char s_end[] __asm__("d_082d2a30");
extern const char s_begin[] __asm__("s_082d2a28");
extern const char s_quotedPrintable[] __asm__("s_082d2c1c");
extern const char s_vcard[] __asm__("s_082d2ddc");
extern const char s_public[] __asm__("s_082d2de8");
extern const char s_private[] __asm__("s_082d2df0");
extern const char s_confidential[] __asm__("s_082d2df8");
extern const char s_space[] __asm__("d_082d2e08");

static __inline__ int sDproto_ScanGroup(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int i;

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
        case '.':
            *rest = data + i;
            *restLen = len - i;
            return 0;
        case ':':
            *out = 0;
            *outLen = 0;
            return 0;
        default:
            (*outLen)++;
            break;
        }
    }
    return -1;
}

static __inline__ int sDproto_ScanName(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int cr = 0;
    int lines = 0;
    int fold = 0;
    int seen;
    int i;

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
            __asm__ ("" : "+r" (seen));
            if (seen != 0) {
                lines++;
                cr = 0;
                if (lines == 1)
                    fold = 3;
                *rest = data + i + 1;
                *restLen = len - i - 1;
                *outLen -= 2;
            }
            break;
        case ':':
        case ';':
            *rest = data + i;
            *restLen = len - i;
            return 0;
        default:
            __asm__ ("");
            __asm__ ("");
            cr = 0;
            (*outLen)++;
            break;
        }
        if (fold > 0) {
            fold--;
            if (fold == 0) {
                (*outLen)--;
                break;
            }
            if (fold == 1)
                (*outLen)--;
        }
    }
    if (lines == 1)
        return 1;
    return lines == 2 ? 2 : -1;
}

static __inline__ int sDproto_ScanValue(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int cr = 0;
    int i;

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
            if (cr == 1) {
                (*outLen)--;
                *rest = data + i + 1;
                *restLen = len - i - 1;
                return 0;
            }
            (*outLen)++;
            break;
        default:
            cr = 0;
            (*outLen)++;
            break;
        }
    }
    return -1;
}

static __inline__ int sDproto_ScanValueQP(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int cr = 0;
    int eq = 0;
    int i;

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
            if (cr == 1) {
                if (eq == 0) {
                    (*outLen)--;
                    *rest = data + i + 1;
                    *restLen = len - i - 1;
                    return 0;
                }
                cr = 0;
            }
            eq = 0;
            (*outLen)++;
            break;
        case '=':
            cr = 0;
            eq = 1;
            (*outLen)++;
            break;
        default:
            cr = 0;
            eq = 0;
            (*outLen)++;
            break;
        }
    }
    return -1;
}

static __inline__ int sDproto_ParseNode(char *data, int len, struct dproto_node **node, char **rest, int *restLen)
{
    struct dproto_item **pp = 0;
    int beginEnd = 0;
    int qp = 0;
    int r;
    struct dproto_node *n;
    int ret;

    *rest = data;
    *restLen = len;
    if (dproto_NewList(node) < 0)
        return -2;
    n = *node;
    ret = sDproto_ScanGroup(data, len, &n->group, &n->groupLen, rest, restLen);
    if (ret < 0) {
        if (ret != -1)
            return ret;
    }
    data = *rest;
    len = *restLen;
    if (len == 0)
        return -1;
    if (*data == '.') {
        data++;
        len--;
    }
    ret = sDproto_ScanName(data, len, &n->name, &n->nameLen, rest, restLen);
    if (ret != 0) {
        if (ret > 0 && n->nameLen > 0) {
            if (dproto_SkipWs(n->name, n->nameLen, &n->name, &n->nameLen) < 0)
                ret = -2;
        }
        return ret;
    }
    if (n->nameLen > 0 && n->nameLen < 24)
        dproto_ToUpper(n->name, n->nameLen);
    if (n->nameLen > 2 && dproto_MemCompare(s_end, 3, n->name, 3) == 0) {
        n->nameLen = dproto_TrimLen(n->name, n->nameLen);
        beginEnd = 2;
    }
    if ((n->nameLen > 4) & (beginEnd == 0) && dproto_MemCompare(s_begin, 5, n->name, 5) == 0) {
        n->nameLen = dproto_TrimLen(n->name, n->nameLen);
        beginEnd = 1;
    }
    data = *rest;
    len = *restLen;
    if (len == 0)
        return -1;
    if (*data == ';') {
        data++;
        len--;
        while (len > 0) {
            if (n->params == 0)
                pp = &n->params;
            if (dproto_NewItem(pp) < 0)
                return -2;
            ret = dproto_SplitLine(data, len, &(*pp)->type, &(*pp)->name, &(*pp)->nameLen, &(*pp)->value,
                                   &(*pp)->valueLen, rest, restLen);
            if (ret < 0)
                return ret;
            if ((*pp)->type == 1 && dproto_MemCompare((*pp)->value, (*pp)->valueLen, s_quotedPrintable, 16) == 0)
                qp = 1;
            if (len == *restLen)
                break;
            data = *rest;
            len = *restLen;
            if (len == 0)
                return -1;
            if (*data == ':')
                break;
            data++;
            len--;
            pp = &(*pp)->next;
        }
    }
    if (len == 0)
        return -1;
    data++;
    if (--len == 0)
        return -1;
    if (qp == 0)
        ret = sDproto_ScanValue(data, len, &n->value, &n->valueLen, rest, restLen);
    else
        ret = sDproto_ScanValueQP(data, len, &n->value, &n->valueLen, rest, restLen);
    if (beginEnd != 0 && dproto_SkipWs(n->value, n->valueLen, &n->value, &n->valueLen) < 0)
        return -2;
    if (ret == -1) {
        if (beginEnd == 2 && dproto_MemCompare(s_vcard, 5, n->value, n->valueLen) == 0) {
            *rest = 0;
            *restLen = 0;
            return 0;
        }
        return -1;
    }
    if (ret < 0)
        return ret;
    return 0;
}

int dproto_Decode(void *self, int mode, char *src, int srcLen, struct dproto_node **head, struct dproto_result *res,
                  char **rest, int *restLen) __asm__("FUN_080b0fac");

int dproto_Decode(void *self, int mode, char *src, int srcLen, struct dproto_node **head, struct dproto_result *res,
                  char **rest, int *restLen)
{
    char *data;
    int len;
    struct dproto_node **list;
    int done = 0;
    int ret = 0;
    int telCount;
    struct dproto_params params;
    char last[257];
    char first[257];
    struct dproto_item *p;
    int i;
    int n;
    int r;
    int f;

    if (self == 0) {
        ret = -2;
        goto out;
    }
    if (res == 0) {
        ret = -2;
        goto out;
    }
    if (head == 0) {
        ret = -2;
        goto out;
    }
    if (rest == 0) {
        ret = -2;
        goto out;
    }
    if (restLen == 0) {
        ret = -2;
        goto out;
    }
    if (src == 0) {
        ret = -1;
        goto out;
    }
    data = src;
    len = srcLen;
    list = head;
    telCount = 0;
    res->cls = 1;
    while (done == 0) {
        r = sDproto_ParseNode(data, len, list, rest, restLen);
        if (r < 0) {
            *rest = data;
            *restLen = len;
            if (dproto_FreeList(list) != 0)
                ret = -2;
            else
                ret = r;
            done = 1;
            break;
        }
        (*list)->type = -1;
        for (i = 0; dproto_tags[i].id != -1; i++) {
            if (dproto_MemCompare(dproto_tags[i].str, dproto_tags[i].len, (*list)->name, (*list)->nameLen) == 0) {
                (*list)->type = dproto_tags[i].id;
                break;
            }
        }
        switch ((*list)->type) {
        case 0:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            done = 1;
            ret = 0;
            break;
        case 3:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            if (mode == 1) {
                r = dproto_SplitName((*list)->value, (*list)->valueLen, &res->name);
                if (r != 0) {
                    ret = -10;
                    done = 1;
                    break;
                }
                if (dproto_GetParams(*list, &params) < 0) {
                    ret = -11;
                    done = 1;
                    break;
                }
                if (res->name.last.len > 0) {
                    dproto_Convert(last, sizeof last, res->name.last.p, res->name.last.len, params.encoding,
                                   params.charset, res->charset);
                    StarRec_UTF8_strncpy(res->fullName, last, 64);
                }
                if (res->name.first.len > 0) {
                    dproto_Convert(first, sizeof first, res->name.first.p, res->name.first.len, params.encoding,
                                   params.charset, res->charset);
                    if (StarRec_UTF8_strlen(res->fullName) <= 62) {
                        if (res->name.last.len > 0)
                            StarRec_PAL_strcat(res->fullName, s_space);
                        StarRec_UTF8_strncat(res->fullName, first, 64 - StarRec_UTF8_strlen(res->fullName));
                    }
                }
            }
            break;
        case 5:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            if (mode == 1) {
                if (telCount > 9)
                    break;
                if ((*list)->valueLen > 64) {
                    StarRec_PAL_strncpy(res->tel[telCount].num, (*list)->value, 64);
                    n = 64;
                } else {
                    StarRec_PAL_strncpy(res->tel[telCount].num, (*list)->value, (*list)->valueLen);
                    n = (*list)->valueLen;
                }
                res->tel[telCount].num[n] = 0;
                if ((*list)->params == 0)
                    res->tel[telCount].type = 7;
                else {
                    p = (*list)->params;
                    do {
                        switch (p->type) {
                        case 61:
                            res->tel[telCount].type = 0;
                            break;
                        case 62:
                            res->tel[telCount].type = 1;
                            break;
                        case 64:
                            res->tel[telCount].type = 4;
                            break;
                        case 66:
                            res->tel[telCount].type = 3;
                            break;
                        case 67:
                            res->tel[telCount].type = 5;
                            break;
                        case 70:
                            res->tel[telCount].type = 6;
                            break;
                        case 63:
                            break;
                        default:
                            res->tel[telCount].type = 7;
                            break;
                        }
                        p = (struct dproto_item *)(*list)->next;
                    } while (p != 0);
                }
                telCount++;
            }
            break;
        case 6:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            if (mode == 1) {
                r = dproto_SplitName((*list)->value, (*list)->valueLen, &res->sound);
                if (r != 0) {
                    ret = -10;
                    done = 1;
                    break;
                }
                if (dproto_GetParams(*list, &params) < 0) {
                    ret = -11;
                    done = 1;
                    break;
                }
                if (res->sound.last.len > 0) {
                    dproto_Convert(last, sizeof last, res->sound.last.p, res->sound.last.len, params.encoding,
                                   params.charset, res->charset);
                    StarRec_UTF8_strncpy(res->soundName, last, 64);
                }
                if (res->sound.first.len > 0) {
                    dproto_Convert(first, sizeof first, res->sound.first.p, res->sound.first.len, params.encoding,
                                   params.charset, res->charset);
                    if (StarRec_UTF8_strlen(res->soundName) <= 62) {
                        if (res->sound.last.len > 0)
                            StarRec_PAL_strcat(res->soundName, s_space);
                        StarRec_UTF8_strncat(res->soundName, first, 64 - StarRec_UTF8_strlen(res->soundName));
                    }
                }
            }
            break;
        case 7:
        case 35:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            if ((*list)->value != 0 && (*list)->valueLen > 0) {
                char *value = (*list)->value;
                int valueLen = (*list)->valueLen;

                if (StarRec_PAL_strncmp(value, s_public, valueLen) == 0)
                    res->cls = 1;
                else if (StarRec_PAL_strncmp(value, s_private, valueLen) == 0)
                    res->cls = 2;
                else if (StarRec_PAL_strncmp(value, s_confidential, valueLen) == 0)
                    res->cls = 3;
                else
                    res->cls = 1;
            }
            break;
        case 8:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 10:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 12:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 19:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 21:
        case 36:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            if ((*list)->value != 0 && (*list)->valueLen > 0) {
                if ((*list)->valueLen > 16)
                    StarRec_UTF8_strncpy(res->uid, (*list)->value, 16);
                else
                    StarRec_UTF8_strncpy(res->uid, (*list)->value, (*list)->valueLen);
            }
            break;
        case 22:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 1:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            done = 1;
            ret = 0;
            break;
        }
        if (res->first == 0)
            res->first = *list;
        res->cur = *list;
        res->tail = &(*list)->next;
        data = *rest;
        len = *restLen;
        list = res->tail;
    }
out:
    return ret;
}
