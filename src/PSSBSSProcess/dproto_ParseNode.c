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

int dproto_NewList(struct dproto_node **out) __asm__("FUN_080af31c");
int dproto_NewItem(struct dproto_item **out) __asm__("FUN_080af360");
char *dproto_ToUpper(char *s, int n) __asm__("FUN_080af064");
int dproto_MemCompare(const char *a, int alen, const char *b, int blen) __asm__("FUN_080aec88");
int dproto_TrimLen(const char *s, int len) __asm__("FUN_080af114");
int dproto_SkipWs(const char *s, int len, char **out, int *outlen) __asm__("FUN_080af00c");
int dproto_SplitLine(char *data, int len, int *type, char **name, int *nameLen, char **value, int *valueLen,
                     char **rest, int *restLen) __asm__("FUN_080af14c");

extern const char s_end[] __asm__("d_082d2a30");
extern const char s_begin[] __asm__("s_082d2a28");
extern const char s_quotedPrintable[] __asm__("s_082d2c1c");
extern const char s_vcard[] __asm__("s_082d2ddc");

int dproto_ParseNode(char *data, int len, struct dproto_node **node, char **rest, int *restLen) __asm__("FUN_080af39c");

static inline int sDproto_ScanGroup(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int cr = 0;
    int lines = 0;
    int ws = 0;
    int fold = 0;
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
            { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
            (*outLen)++;
            if (cr != 0) {
                cr = 0;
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
        case '.':
            *rest = data + i;
            *restLen = len - i;
            return 0;
        case ':':
            *out = 0;
            *outLen = 0;
            return 0;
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
                return lines != 1 ? -1 : 2;
            }
            fold--;
        }
    }
    return lines == 1 ? 2 : -1;
}

static inline int sDproto_ScanName(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int cr = 0;
    int lines = 0;
    int ws = 0;
    int fold = 0;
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
            { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
            (*outLen)++;
            if (cr != 0) {
                cr = 0;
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
        case ':':
        case ';':
            *rest = data + i;
            *restLen = len - i;
            return 0;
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
                return lines != 1 ? -1 : 2;
            }
            fold--;
        }
    }
    return lines == 1 ? 2 : -1;
}

static inline int sDproto_ScanValue(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
{
    int i = 0;
    int cr = 0;
    int lines = 0;
    int ws = 0;
    int fold = 0;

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
                cr = 0;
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
        if (i > 509) {
            *rest = data + i;
            *restLen = len - i;
            return 1;
        }
    }
    return lines == 1 ? 0 : -1;
}

static inline int sDproto_ScanValueQP(char *data, int len, char **out, int *outLen, char **rest, int *restLen)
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
            (*outLen)++;
            {
                register int c __asm__("r1") = cr;

                if (c != 0) {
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
    }
    return lines == 1 ? 0 : -1;
}

int dproto_ParseNode(char *data, int len, struct dproto_node **node, char **rest, int *restLen)
{
    struct dproto_item **pp = 0;
    int beginEnd = 0;
    int qp = 0;
    struct dproto_node *n;
    int ret;

    *rest = data;
    *restLen = len;
    if (dproto_NewList(node) < 0)
        return -2;
    n = *node;
    ret = sDproto_ScanGroup(data, len, &n->group, &n->groupLen, rest, restLen);
    switch (ret) {
    case -2:
        return ret;
    case -1:
        return ret;
    case 0:
        break;
    case 1:
        return ret;
    case 2:
        return ret;
    default:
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
    if (ret != 0)
        return ret;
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
        return ret;
    }
    return ret;
}
