/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad004[0x28 - 0x004];
    void *core;
};

struct DD_recData {
    char name[0x44];
    void *types;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int ObjectAccessCore_OICmplx_Add(void *db, int obj, int n, void *a, int *out) __asm__("FUN_08077254");
int ObjectAccessCore_OICmplx_GetCount(void *db, int obj, int n, int *cnt) __asm__("FUN_08077100");
int ObjectAccessCore_OICmplx_GetIDs(void *db, int obj, int n, int **ids, int *cnt) __asm__("FUN_0807766c");
int ObjectAccessCore_OICmplx_SetFields(void *db, int id, int n, void *a, void *b) __asm__("FUN_08077ecc");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int sDD_AnalyzeKeyAdr(struct DeviceData *m, struct DD_recData *c, int *obj) __asm__("FUN_0808e914");
int sDD_AnalyzeKeyClass(struct DeviceData *m, struct DD_recData *c, int *obj) __asm__("FUN_0808eb9c");
int sDD_AnalyzeKeyDateTime(struct DeviceData *m, struct DD_recData *c, int *obj) __asm__("FUN_0808f144");
int sDD_AnalyzeKeyOrg(struct DeviceData *m, struct DD_recData *c, int *obj) __asm__("FUN_0808e440");
int sDD_AnalyzeKeyPhoto(struct DeviceData *m, struct DD_recData *c, int *obj) __asm__("FUN_0808ee20");
int sDD_AnalyzeKeyTel(struct DeviceData *m, struct DD_recData *c, int *obj) __asm__("FUN_0808e6d4");

extern const char s_082a2abc[] __asm__("d_082a2ab9+3");
extern const char s_082a3d4c[] __asm__("s_082a3d4c");
extern const char s_082a45f0[] __asm__("s_082a45f0");
extern const char s_082a462c[] __asm__("s_082a462c");
extern const char s_082a4668[] __asm__("s_082a4668");
extern const char s_082a4670[] __asm__("s_082a4670");
extern const char s_082a46b8[] __asm__("s_082a46b8");
extern const char s_082a46f0[] __asm__("s_082a46f0");
extern const char s_082a4730[] __asm__("s_082a4730");
extern const char s_082a477c[] __asm__("s_082a477c");
extern const char s_082a47cc[] __asm__("s_082a47cc");
extern const char s_082a4800[] __asm__("s_082a4800");
extern const char s_082a4854[] __asm__("s_082a4854");
extern const char s_082a48ac[] __asm__("s_082a48ac");
extern const char s_082a48e0[] __asm__("s_082a48e0");
extern const char s_082a4928[] __asm__("s_082a4928");
extern const char s_082a4934[] __asm__("s_082a4934");
extern const char s_082a4940[] __asm__("s_082a4940");
extern const char s_082a4988[] __asm__("s_082a4988");
extern const char s_082a49e4[] __asm__("d_082a49e2+2");
extern const char s_082a49e8[] __asm__("d_082a49e2+6");
extern const char s_082a49ec[] __asm__("d_082a49e2+10");
extern const char s_082a49f0[] __asm__("s_082a49f0");
extern const char s_082a4a38[] __asm__("s_082a4a38");
extern const char s_082a4a70[] __asm__("s_082a4a70");
extern const char s_082a4ab8[] __asm__("s_082a4ab8");
extern const char s_082a4b00[] __asm__("s_082a4b00");
extern const char s_082a4b64[] __asm__("s_082a4b64");
extern const char s_082a4ba8[] __asm__("s_082a4ba8");
extern const char s_082a4c00[] __asm__("s_082a4c00");
extern const char s_082a4c08[] __asm__("s_082a4c08");
extern const char s_082a4c54[] __asm__("s_082a4c54");
extern const char s_082a4c8c[] __asm__("s_082a4c8c");
extern const char s_082a4cd8[] __asm__("s_082a4cd8");
extern const char s_082a4d24[] __asm__("s_082a4d24");
extern const char s_082a4d90[] __asm__("s_082a4d90");
extern const char s_082a4ddc[] __asm__("s_082a4ddc");
extern const char s_082a4e38[] __asm__("s_082a4e38");
extern const char s_082a4e40[] __asm__("s_082a4e40");
extern const char s_082a4e94[] __asm__("s_082a4e94");
extern const char s_082a4ee0[] __asm__("s_082a4ee0");
extern const char s_082a4eec[] __asm__("s_082a4eec");
extern const char s_082a4f2c[] __asm__("s_082a4f2c");
extern const char s_082a4f6c[] __asm__("s_082a4f6c");
extern const char s_082a4fb8[] __asm__("s_082a4fb8");
extern const char s_082a4ff4[] __asm__("s_082a4ff4");
extern const char s_082a5034[] __asm__("s_082a5034");
extern const char s_082a5080[] __asm__("s_082a5080");
extern const char s_082a50d4[] __asm__("s_082a50d4");
extern const char s_082a5108[] __asm__("s_082a5108");
extern const char s_082a5160[] __asm__("s_082a5160");
extern const char s_082a51b8[] __asm__("s_082a51b8");
extern const char s_082a51ec[] __asm__("s_082a51ec");
extern const char s_082a5238[] __asm__("s_082a5238");
extern const char s_082a5244[] __asm__("s_082a5244");
extern const char s_082a5250[] __asm__("s_082a5250");
extern const char s_082a529c[] __asm__("s_082a529c");
extern const char s_082a52f8[] __asm__("s_082a52f8");
extern const char s_082a5300[] __asm__("s_082a5300");
extern const char s_082a5338[] __asm__("s_082a5338");
extern const char s_082a5384[] __asm__("s_082a5384");
extern const char s_082a53c0[] __asm__("s_082a53c0");
extern const char s_082a5400[] __asm__("s_082a5400");
extern const char s_082a544c[] __asm__("s_082a544c");
extern const char s_082a54a0[] __asm__("s_082a54a0");
extern const char s_082a54dc[] __asm__("s_082a54dc");
extern const char s_082a5528[] __asm__("s_082a5528");
extern const char s_082a5570[] __asm__("s_082a5570");
extern const char s_082a55c8[] __asm__("s_082a55c8");
extern const char s_082a5620[] __asm__("s_082a5620");
extern const char s_082a5654[] __asm__("s_082a5654");
extern const char s_082a56a0[] __asm__("s_082a56a0");
extern const char s_082a56ac[] __asm__("s_082a56ac");
extern const char s_082a56f8[] __asm__("s_082a56f8");
extern const char s_082a575c[] __asm__("d_082a5759+3");
extern const char s_082a5760[] __asm__("s_082a5760");
extern const char s_082a5768[] __asm__("s_082a5768");
extern const char s_082a5770[] __asm__("s_082a5770");

int sDD_AnalyzeTypeProperty(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID) __asm__("FUN_0808f2f8");

static __inline__ int sDD_AnalyzeKeyName(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    void *names = 0;
    char *last = 0;
    char *first = 0;
    char *mid = 0;
    char *pre = 0;
    char *suf = 0;
    int *ids = 0;
    unsigned int num = 0;
    int count = 0;
    int itemId = 0;
    int idCount = 0;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a45f0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a462c);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4670);
        } else if (num != 5) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a46b8);
        } else if (GCFStrArray_Get(pRecData->values, 0, &last) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a46f0);
        } else if (GCFStrArray_Get(pRecData->values, 1, &first) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a46f0);
        } else if (GCFStrArray_Get(pRecData->values, 2, &mid) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a46f0);
        } else if (GCFStrArray_Get(pRecData->values, 3, &pre) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a46f0);
        } else if (GCFStrArray_Get(pRecData->values, 4, &suf) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a46f0);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4730);
        } else if (ObjectAccessCore_OICmplx_GetCount(m->core, *pObjectID, 1, &count) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a477c);
        } else if (count > 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a47cc);
        } else if (count == 0) {
            if (GCFStrArray_Add(list, first) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a4940);
            } else if (GCFStrArray_Add(list, last) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a4940);
            } else if (GCFStrArray_Add(list, s_082a2abc) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a4940);
            } else if (GCFStrArray_Add(list, s_082a2abc) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a4940);
            } else if (GCFStrArray_AddByInteger(list, 0) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a4940);
            } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 1, list, &itemId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a4800);
            }
        } else if (ObjectAccessCore_OICmplx_GetIDs(m->core, *pObjectID, 1, &ids, &idCount) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4854);
        } else if (idCount != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a48ac);
        } else if (GCFStrArray_Init(&names) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a48e0);
        } else if (GCFStrArray_Add(names, s_082a4928) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4940);
        } else if (GCFStrArray_Add(list, first) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4940);
        } else if (GCFStrArray_Add(names, s_082a4934) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4940);
        } else if (GCFStrArray_Add(list, last) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4940);
        } else if (ObjectAccessCore_OICmplx_SetFields(m->core, *ids, 1, names, list) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4988);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (names != 0)
            GCFStrArray_DeInit(&names);
        if (ids != 0)
            StarRec_PAL_MemFree(ids);
    }
    return ret;
}

static __inline__ int sDD_AnalyzeKeyUrl(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *url = 0;
    unsigned int num = 0;
    int itemId = 0;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a45f0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a462c);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a49f0);
        } else if (num != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4a38);
        } else if (GCFStrArray_Get(pRecData->values, 0, &url) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4a70);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ab8);
        } else if (GCFStrArray_AddByInteger(list, 2) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4b00);
        } else if (GCFStrArray_Add(list, url) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4b64);
        } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 3, list, &itemId) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ba8);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
    }
    return ret;
}

static __inline__ int sDD_AnalyzeKeyEMail(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *mail = 0;
    unsigned int num = 0;
    int itemId = 0;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a45f0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a462c);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4c08);
        } else if (num != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4c54);
        } else if (GCFStrArray_Get(pRecData->values, 0, &mail) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4c8c);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4cd8);
        } else if (GCFStrArray_AddByInteger(list, 1) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4d24);
        } else if (GCFStrArray_Add(list, mail) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4d90);
        } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 3, list, &itemId) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ddc);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
    }
    return ret;
}

static __inline__ int sDD_AnalyzeKeySound(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    void *names = 0;
    char *last = 0;
    char *first = 0;
    char *mid = 0;
    char *pre = 0;
    char *suf = 0;
    int *ids = 0;
    unsigned int num = 0;
    int count = 0;
    int itemId = 0;
    int idCount = 0;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a45f0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a3d4c);
    } else {
        char *fl = 0;
        if (GCFStrArray_GetNumOfItems(pRecData->types, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4e40);
        } else if (num == 1 && GCFStrArray_Get(pRecData->types, 0, &fl) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4e94);
        } else if (fl != 0 && StarRec_PAL_strcmp(s_082a4ee0, fl) != 0) {
            CDispatcher_SendInfo2Router(m->owner, s_082a4eec);
        } else if (num > 1) {
            CDispatcher_SendInfo2Router(m->owner, s_082a4f2c);
        } else if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4f6c);
        } else if (num != 5) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4fb8);
        } else if (GCFStrArray_Get(pRecData->values, 0, &last) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ff4);
        } else if (GCFStrArray_Get(pRecData->values, 1, &first) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ff4);
        } else if (GCFStrArray_Get(pRecData->values, 2, &mid) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ff4);
        } else if (GCFStrArray_Get(pRecData->values, 3, &pre) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ff4);
        } else if (GCFStrArray_Get(pRecData->values, 4, &suf) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a4ff4);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5034);
        } else if (ObjectAccessCore_OICmplx_GetCount(m->core, *pObjectID, 1, &count) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5080);
        } else if (count > 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a50d4);
        } else if (count == 0) {
            if (GCFStrArray_Add(list, s_082a2abc) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5250);
            } else if (GCFStrArray_Add(list, s_082a2abc) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5250);
            } else if (GCFStrArray_Add(list, first) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5250);
            } else if (GCFStrArray_Add(list, last) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5250);
            } else if (GCFStrArray_AddByInteger(list, 0) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5250);
            } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 1, list, &itemId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5108);
            }
        } else if (ObjectAccessCore_OICmplx_GetIDs(m->core, *pObjectID, 1, &ids, &idCount) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5160);
        } else if (idCount != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a51b8);
        } else if (GCFStrArray_Init(&names) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a51ec);
        } else if (GCFStrArray_Add(names, s_082a5238) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5250);
        } else if (GCFStrArray_Add(list, first) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5250);
        } else if (GCFStrArray_Add(names, s_082a5244) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5250);
        } else if (GCFStrArray_Add(list, last) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5250);
        } else if (ObjectAccessCore_OICmplx_SetFields(m->core, *ids, 1, names, list) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a529c);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (names != 0)
            GCFStrArray_DeInit(&names);
        if (ids != 0)
            StarRec_PAL_MemFree(ids);
    }
    return ret;
}

static __inline__ int sDD_AnalyzeKeyTitle(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    void *names = 0;
    char *title = 0;
    int *ids = 0;
    unsigned int num = 0;
    int count = 0;
    int itemId = 0;
    int idCount = 0;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a45f0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a5300);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5338);
        } else if (num != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5384);
        } else if (GCFStrArray_Get(pRecData->values, 0, &title) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a53c0);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5400);
        } else if (ObjectAccessCore_OICmplx_GetCount(m->core, *pObjectID, 4, &count) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a544c);
        } else if (count > 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a54a0);
        } else if (count == 0) {
            if (GCFStrArray_Add(list, title) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a54dc);
            } else if (GCFStrArray_Add(list, s_082a2abc) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5528);
            } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 4, list, &itemId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082a5570);
            }
        } else if (ObjectAccessCore_OICmplx_GetIDs(m->core, *pObjectID, 4, &ids, &idCount) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a55c8);
        } else if (idCount != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5620);
        } else if (GCFStrArray_Init(&names) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a5654);
        } else if (GCFStrArray_Add(names, s_082a56a0) != 0 || GCFStrArray_Add(list, title) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a56ac);
        } else if (ObjectAccessCore_OICmplx_SetFields(m->core, *ids, 4, names, list) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082a56f8);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (names != 0)
            GCFStrArray_DeInit(&names);
        if (ids != 0)
            StarRec_PAL_MemFree(ids);
    }
    return ret;
}

int sDD_AnalyzeTypeProperty(struct DeviceData *const m, struct DD_recData *const pRecData, int *const pObjectID)
{
    int ret = 1;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a45f0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082a462c);
    } else if (StarRec_PAL_strcmp(s_082a4668, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyName(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a49e4, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyTel(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a49e8, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyAdr(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a49ec, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyUrl(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a4c00, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyEMail(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a4e38, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeySound(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a52f8, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyTitle(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a575c, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyOrg(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a5760, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyClass(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a5768, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyPhoto(m, pRecData, pObjectID);
    } else if (StarRec_PAL_strcmp(s_082a5770, pRecData->name) == 0) {
        ret = sDD_AnalyzeKeyDateTime(m, pRecData, pObjectID);
    }
    return ret;
}
