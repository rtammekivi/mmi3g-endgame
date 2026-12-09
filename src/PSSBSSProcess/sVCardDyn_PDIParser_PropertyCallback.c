/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PdiParserInfo {
    char pad00[0x20];
    int (*GetPropParamName)(int param, char **name);
    int (*IsParamPresent)(int param, int *params);
};

struct VCardDyn {
    void *owner;
    char pad04[0x20 - 0x04];
    struct PdiParserInfo *pdi;
    void *codec;
    union {
        unsigned int all;
        struct {
            unsigned int b0 : 1;
            unsigned int b1 : 31;
        } b;
    } flags;
    char service[0x40 - 0x2c];
    int handle;
};

struct PDIItem {
    int type;
    char *value;
    int len;
    int x;
};

struct PDIList {
    unsigned int count;
    struct PDIItem item[1];
};

struct PDIEvent {
    int f0;
    char *name;
    int id;
    int *params;
    int charset;
    int encoding;
    struct PDIList *list;
};

struct VCard_devDataEvt {
    struct VCardDyn *vc;
    char key[32];
    int complete;
    char type[32];
    void *params;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
char *sVCardDyn_ToUpper(char *s, int n) __asm__("FUN_0809bdd4");
int VCardDyn_InsertExtendedData(struct VCardDyn *vc, struct VCard_devDataEvt *evt) __asm__("FUN_080a4800");
int VCardDyn_BssOppServerDisconnect_Call(struct VCardDyn *vc, int handle) __asm__("FUN_080a0538");
int VCard_ServiceDisconnect_Event(struct VCardDyn *vc, void *service) __asm__("FUN_0809f150");
extern const char s_082b5774[] __asm__("s_082b5774");
extern const char s_082b577c[] __asm__("s_082b577c");
extern const char s_082b5860[] __asm__("s_082b5860");
extern const char s_082b586c[] __asm__("s_082b586c");
extern const char s_082b59f0[] __asm__("s_082b59f0");
extern const char s_082b59f4[] __asm__("s_082b59f4");
extern const char s_082b5a40[] __asm__("s_082b5a40");
extern const char s_082b5cb4[] __asm__("s_082b5cb4");
extern const char s_082b5fc4[] __asm__("s_082b5fc4");
extern const char s_082b6240[] __asm__("s_082b6240");
extern const char s_082b6248[] __asm__("s_082b6248");
extern const char s_082b6478[] __asm__("s_082b6478");
extern const char s_082b6524[] __asm__("s_082b6524");
extern const char s_082b6528[] __asm__("s_082b6528");
extern const char s_082b7ad8[] __asm__("s_082b7ad8");
extern const char s_082b7b2c[] __asm__("s_082b7b2c");
extern const char s_082b7b40[] __asm__("s_082b7b40");
extern const char s_082b7b44[] __asm__("s_082b7b44");
extern const char s_082b7b48[] __asm__("s_082b7b48");
extern const char s_082b7b4c[] __asm__("s_082b7b4c");
extern const char s_082b7b50[] __asm__("s_082b7b50");
extern const char s_082b7b5c[] __asm__("s_082b7b5c");
extern const char s_082b7b64[] __asm__("s_082b7b64");
extern const char s_082b7b6c[] __asm__("s_082b7b6c");
extern const char s_082b7b80[] __asm__("s_082b7b80");
extern const char s_082b7b88[] __asm__("s_082b7b88");
extern const char s_082b7b90[] __asm__("s_082b7b90");
extern const char s_082b7b9c[] __asm__("s_082b7b9c");
extern const char s_082b7ba4[] __asm__("s_082b7ba4");
extern const char s_082b7bac[] __asm__("s_082b7bac");
extern const char s_082b7bb8[] __asm__("s_082b7bb8");
extern const char s_082b7bc4[] __asm__("s_082b7bc4");
extern const char s_082b7bd0[] __asm__("s_082b7bd0");
extern const char s_082b7bdc[] __asm__("s_082b7bdc");
extern const char s_082b7be8[] __asm__("s_082b7be8");
extern const char s_082b7bf4[] __asm__("s_082b7bf4");
extern const char s_082b7bf8[] __asm__("s_082b7bf8");
extern const char s_082b7c24[] __asm__("s_082b7c24");
extern const char s_082b7c28[] __asm__("s_082b7c28");
extern const char s_082b7c48[] __asm__("s_082b7c48");
extern const char s_082b7cb0[] __asm__("s_082b7cb0");
extern const char s_082b7d18[] __asm__("s_082b7d18");
extern const char s_082b7d20[] __asm__("s_082b7d20");
extern const char s_082b7d28[] __asm__("s_082b7d28");
extern const char s_082b7d2c[] __asm__("s_082b7d2c");
extern const char s_082b7d30[] __asm__("s_082b7d30");
extern const char s_082b7d3c[] __asm__("s_082b7d3c");
extern const char s_082b7d40[] __asm__("s_082b7d40");
extern const char s_082b7d48[] __asm__("s_082b7d48");
extern const char s_082b7d50[] __asm__("s_082b7d50");
extern const char s_082b7d58[] __asm__("s_082b7d58");
extern const char s_082b7d60[] __asm__("s_082b7d60");
extern const char s_082b7d64[] __asm__("s_082b7d64");
extern const char s_082b7d70[] __asm__("s_082b7d70");
extern const char s_082b7d7c[] __asm__("s_082b7d7c");
extern const char s_082b7d84[] __asm__("s_082b7d84");
extern const char s_082b7d8c[] __asm__("s_082b7d8c");
extern const char s_082b7d94[] __asm__("s_082b7d94");
extern const char s_082b7d9c[] __asm__("s_082b7d9c");
extern const char s_082b7da0[] __asm__("s_082b7da0");
extern const char s_082b7da4[] __asm__("s_082b7da4");
extern const char s_082b7dac[] __asm__("s_082b7dac");
extern const char s_082b7db4[] __asm__("s_082b7db4");
extern const char s_082b7dbc[] __asm__("s_082b7dbc");
extern const char s_082b7dc0[] __asm__("s_082b7dc0");
extern const char s_082b7dc8[] __asm__("s_082b7dc8");
extern const char s_082b7dd4[] __asm__("s_082b7dd4");
extern const char s_082b7dec[] __asm__("s_082b7dec");
extern const char s_082b7df0[] __asm__("s_082b7df0");
extern const char s_082b7e58[] __asm__("s_082b7e58");
extern const char s_082b7ec0[] __asm__("s_082b7ec0");
extern const char s_082b7f1c[] __asm__("s_082b7f1c");
extern const char s_082b7f78[] __asm__("s_082b7f78");
extern const char s_082b7fe4[] __asm__("s_082b7fe4");
extern const char s_082b804c[] __asm__("s_082b804c");

int sVCardDyn_PDIParser_PropertyCallback(void *arg, struct PDIEvent *ev) __asm__("FUN_0809dde0");

int sVCardDyn_PDIParser_PropertyCallback(void *arg, struct PDIEvent *ev)
{
    char *dname;
    int ret = 0;
    char *pname = 0;
    unsigned int n = 0;
    struct VCard_devDataEvt *data = 0;
    unsigned int min = 1;
    struct VCardDyn *vc = arg;
    unsigned int i;
    unsigned int j;
    unsigned int pad;
    unsigned int np;
    int r;
    char *buf1;
    char *buf2;

    if (vc == 0) {
        ret = 2;
        goto out;
    }
    if (ev == 0) {
        ret = 2;
        goto out;
    }
    if (ev->params == 0) {
        ret = 2;
        goto out;
    }
    data = internStarRec_PAL_malloc(sizeof(*data));
    if (data == 0) {
        CDispatcher_SendError2Router(vc->owner, s_082b7ad8);
        goto out;
    }
    i = 0;
    buf2 = 0;
    StarRec_PAL_memset(data, 0, sizeof(*data));
    dname = 0;
    if (ev->name != 0 && ev->params != 0 && ev->list != 0 && vc->pdi != 0) {
        buf1 = internStarRec_PAL_malloc(0x401);
        if (buf1 != 0 && StarRec_PAL_memset(buf1, 0, 0x401) != 0 && (buf2 = internStarRec_PAL_malloc(0x101)) != 0
            && StarRec_PAL_memset(buf2, 0, 0x101) != 0) {
            StarRec_PAL_sprintf(buf1, s_082b7b2c, ev->f0, ev->id, ev->name);
            StarRec_PAL_sprintf(buf2, s_082b7b40);
            while (ev->params[i] != -1) {
                vc->pdi->GetPropParamName(ev->params[i], &dname);
                if (dname != 0) {
                    if (i != 0)
                        StarRec_PAL_strcat(buf2, s_082b7b44);
                    StarRec_PAL_strcat(buf2, dname);
                }
                if (++i > 9)
                    break;
            }
            StarRec_PAL_strcat(buf2, s_082b7b48);
            StarRec_PAL_strcat(buf1, buf2);
            StarRec_PAL_sprintf(buf2, s_082b7b4c);
            switch (ev->encoding) {
            case 0:
                StarRec_PAL_strcat(buf2, s_082b7b50);
                break;
            case 1:
                StarRec_PAL_strcat(buf2, s_082b7b5c);
                break;
            case 2:
                StarRec_PAL_strcat(buf2, s_082b7b64);
                break;
            case 3:
                StarRec_PAL_strcat(buf2, s_082b7b6c);
                break;
            case 4:
                StarRec_PAL_strcat(buf2, s_082b7b80);
                break;
            default:
                StarRec_PAL_strcat(buf2, s_082b7b88);
                break;
            }
            StarRec_PAL_strcat(buf2, s_082b59f0);
            StarRec_PAL_strcat(buf1, buf2);
            StarRec_PAL_sprintf(buf2, s_082b7b4c);
            switch (ev->charset) {
            case 0:
                StarRec_PAL_strcat(buf2, s_082b7b90);
                break;
            case 1:
                StarRec_PAL_strcat(buf2, s_082b7b9c);
                break;
            case 2:
                StarRec_PAL_strcat(buf2, s_082b7ba4);
                break;
            case 3:
                StarRec_PAL_strcat(buf2, s_082b7bac);
                break;
            case 4:
                StarRec_PAL_strcat(buf2, s_082b7bb8);
                break;
            case 5:
                StarRec_PAL_strcat(buf2, s_082b7bc4);
                break;
            case 6:
                StarRec_PAL_strcat(buf2, s_082b7bd0);
                break;
            case 7:
                StarRec_PAL_strcat(buf2, s_082b7bdc);
                break;
            case 8:
                StarRec_PAL_strcat(buf2, s_082b7be8);
                break;
            default:
                StarRec_PAL_strcat(buf2, s_082b7b88);
                break;
            }
            i = 0;
            StarRec_PAL_strcat(buf2, s_082b59f0);
            StarRec_PAL_strcat(buf1, buf2);
            StarRec_PAL_sprintf(buf2, s_082b7bf4, ev->list->count);
            StarRec_PAL_strcat(buf1, buf2);
            CDispatcher_SendInfo2Router(vc->owner, buf1);
            for (; i < ev->list->count; i++) {
                    if (vc->pdi->IsParamPresent(0x12, ev->params) == 1)
                        StarRec_PAL_sprintf(buf1, s_082b7bf8, s_082b7c24, i, ev->list->item[i].type,
                                            ev->list->item[i].x, ev->list->item[i].len);
                    else
                        StarRec_PAL_sprintf(buf1, s_082b7c28, s_082b7c24, i, ev->list->item[i].type,
                                            ev->list->item[i].x, ev->list->item[i].len, ev->list->item[i].value);
                    CDispatcher_SendInfo2Router(vc->owner, buf1);
                    if (i > 9)
                        break;
            }
        }
        if (buf1 != 0)
            StarRec_PAL_MemFree(buf1);
        if (buf2 != 0)
            StarRec_PAL_MemFree(buf2);
    }
    if (GCFStrArray_Init(&data->params) != 0) {
        ret = 2;
        CDispatcher_SendError2Router(vc->owner, s_082b7c48);
        goto out;
    }
    if (GCFStrArray_Init(&data->values) != 0) {
        ret = 2;
        CDispatcher_SendError2Router(vc->owner, s_082b7cb0);
        goto out;
    }
    data->vc = vc;
    switch (ev->id) {
    case 0:
        StarRec_PAL_strcpy(data->type, s_082b5774);
        StarRec_PAL_strcpy(data->key, s_082b577c);
        data->complete = 1;
        break;
    case 1:
        StarRec_PAL_strcpy(data->type, s_082b5774);
        StarRec_PAL_strcpy(data->key, s_082b6528);
        data->complete = 1;
        break;
    case 2:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b59f4);
        data->complete = 1;
        break;
    case 3:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d18);
        data->complete = 1;
        break;
    case 4:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d20);
        data->complete = 1;
        break;
    case 5:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b586c);
        data->complete = 1;
        break;
    case 6:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d28);
        data->complete = 1;
        break;
    case 7:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d2c);
        data->complete = 1;
        break;
    case 8:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d30);
        data->complete = 1;
        break;
    case 9:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b5cb4);
        data->complete = 1;
        break;
    case 10:
        if (ev->list->item[0].value != 0 && ev->list->item[0].len > 0)
            sVCardDyn_ToUpper(ev->list->item[0].value, ev->list->item[0].len);
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b5a40);
        data->complete = 1;
        break;
    case 11:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d3c);
        data->complete = 1;
        break;
    case 12:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d40);
        data->complete = 1;
        break;
    case 13:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b6478);
        data->complete = 1;
        break;
    case 14:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d48);
        data->complete = 1;
        break;
    case 15:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b6524);
        data->complete = 1;
        break;
    case 16:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b5fc4);
        data->complete = 1;
        break;
    case 17:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d50);
        data->complete = 1;
        break;
    case 18:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b6240);
        data->complete = 1;
        break;
    case 19:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d58);
        data->complete = 1;
        break;
    case 20:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d60);
        data->complete = 1;
        break;
    case 21:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d64);
        data->complete = 1;
        break;
    case 22:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d70);
        data->complete = 1;
        break;
    case 23:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d7c);
        data->complete = 1;
        break;
    case 24:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d84);
        data->complete = 1;
        break;
    case 25:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d8c);
        data->complete = ev->list->item[0].x;
        break;
    case 26:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d94);
        data->complete = 1;
        break;
    case 27:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b6248);
        data->complete = 1;
        break;
    case 28:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7d9c);
        data->complete = 1;
        break;
    case 29:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7da0);
        data->complete = 1;
        break;
    case 30:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7da4);
        data->complete = ev->list->item[0].x;
        break;
    case 31:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7dac);
        data->complete = ev->list->item[0].x;
        break;
    case 32:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7db4);
        data->complete = ev->list->item[0].x;
        break;
    case 33:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7dbc);
        data->complete = ev->list->item[0].x;
        break;
    case 34:
        if (ev->list->item[0].value != 0 && ev->list->item[0].len > 0)
            sVCardDyn_ToUpper(ev->list->item[0].value, ev->list->item[0].len);
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7dc0);
        data->complete = 1;
        break;
    case 35:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7dc8);
        data->complete = 1;
        break;
    case 36:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7dd4);
        data->complete = 1;
        break;
    case 37:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7dec);
        data->complete = 1;
        break;
    default:
        StarRec_PAL_strcpy(data->type, s_082b5860);
        StarRec_PAL_strcpy(data->key, s_082b7b88);
        data->complete = 1;
        break;
    }
    for (j = 0; ev->params[j] != -1;) {
        if (vc->pdi->GetPropParamName(ev->params[j], &pname) == 0) {
            if (GCFStrArray_Add(data->params, pname) != 0) {
                ret = 2;
                CDispatcher_SendError2Router(vc->owner, s_082b7e58);
                break;
            }
        } else {
            CDispatcher_SendError2Router(vc->owner, s_082b7ec0);
            break;
        }
        if (++j > 9)
            break;
    }
    np = j;
    for (j = 0; j < ev->list->count; j++)
        if (GCFStrArray_Add(data->values, ev->list->item[j].value) != 0) {
            ret = 2;
            CDispatcher_SendError2Router(vc->owner, s_082b7df0);
            break;
        }
    switch (ev->id) {
    case 6:
        min = 5;
        break;
    case 16:
        min = 7;
        break;
    case 15:
        min = 5;
        break;
    case 30:
        if (np == 0)
            min = 5;
        break;
    default:
        min = 1;
        break;
    }
    if (GCFStrArray_GetNumOfItems(data->values, &n) != 0) {
        ret = 2;
        CDispatcher_SendError2Router(vc->owner, s_082b7f1c);
    } else {
        pad = 0;
        if (min >= n)
            pad = min - n;
        for (j = 0; j < pad; j++)
            if (GCFStrArray_Add(data->values, s_082b59f0) != 0) {
                ret = 2;
                CDispatcher_SendError2Router(vc->owner, s_082b7f78);
                break;
            }
    }
    if (ret != 0) {
        CDispatcher_SendInfo2Router(vc->owner, s_082b7fe4);
        VCardDyn_BssOppServerDisconnect_Call(vc, vc->handle);
        VCard_ServiceDisconnect_Event(vc, vc->service);
        vc->flags.all |= 0x800;
    } else {
        if (data->vc->flags.all & 4)
            goto skip;
        r = VCardDyn_InsertExtendedData(data->vc, data);
        if (r != 1) {
            if (r == 7) {
                data->vc->flags.all |= 4;
                data->vc->flags.all |= 0x40;
                data->vc->flags.all |= 0x80;
            } else
                data->vc->flags.all |= 4;
        }
        if (data->vc->flags.all & 4) {
            VCardDyn_BssOppServerDisconnect_Call(vc, vc->handle);
            VCard_ServiceDisconnect_Event(vc, vc->service);
            vc->flags.all |= 0x800;
        }
    }
    goto out;
skip:
    CDispatcher_SendInfo2Router(data->vc->owner, s_082b804c);
out:
    if (data != 0) {
        if (data->values != 0)
            GCFStrArray_DeInit(&data->values);
        if (data->params != 0)
            GCFStrArray_DeInit(&data->params);
        StarRec_PAL_MemFree(data);
    }
    return ret;
}
