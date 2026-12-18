/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct Cmd {
    int pad0;
    char sub[0x24];
    char name[1];
};

struct DevData {
    int id;
    int pad04;
    char name[0x54];
};

struct ObjData {
    int id;
    int devId;
    int type;
    int hash;
    int pad[5];
};

struct VCardDyn {
    void *owner;
    void **cfg;
    char pad08[0x18 - 0x08];
    void *core;
    char pad1c[0x28 - 0x1c];
    int flags;
    char btaddr[0x40 - 0x2c];
    int pad40;
    int count;
    unsigned int recvCount;
    int devType;
    int objId;
    int devId;
    void **tmpPtr;
    char pad5c[0x70 - 0x5c];
    int hash;
    int pad74;
    int maxEntries;
    char pad7c[0x100 - 0x7c];
    unsigned int notifyStep;
    char pad104[0x110 - 0x104];
    int isBt;
    char btName[0x184 - 0x114];
    int dedup;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int sVCardDyn_Property(struct VCardDyn *m, struct Cmd *c) __asm__("FUN_080a3b14");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetAsInteger(void *a, int i, int *v) __asm__("FUN_08046df4");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int ObjectAccessCore_DevProp_GetDevices(void *db, int dev, void *a, void *b, void *c) __asm__("FUN_08075420");
int ObjectAccessCore_Device_Add(void *db, int dev, struct DevData *out) __asm__("FUN_08074674");
int ObjectAccessCore_FreeTable(void *db, char **t) __asm__("FUN_0807a40c");
int ObjectAccessCore_GetTable(void *db, const char *sql, char ***r, int *nrow, int *ncol) __asm__("FUN_0807a354");
int ObjectAccessCore_OICmplx_Add(void *db, int obj, int n, void *a, int *out) __asm__("FUN_08077254");
int ObjectAccessCore_Object_Add(void *db, struct ObjData *obj) __asm__("FUN_08075924");
int ObjectAccessCore_Object_Delete(void *db, int id) __asm__("FUN_080760c4");
int ObjectAccessCore_Object_GetCount(void *db, int id, int type, int *cnt) __asm__("FUN_080757e4");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncat(char *d, const char *s, unsigned int n) __asm__("FUN_0804840c");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int VCardDyn_Received_Event(struct VCardDyn *m) __asm__("FUN_0809f20c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *memset(void *p, int c, unsigned n) __asm__("FUN_08048230");
int sVCardDyn_DevicePropertyAdd(struct VCardDyn *m, const char *k, const char *v) __asm__("FUN_080a2360");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc56c");

extern const char s_082c03f4[] __asm__("d_082c03f4");
extern const char s_082c11f0[] __asm__("d_082c11ed+3");
extern const char s_082c30e4[] __asm__("s_082c30e4");
extern const char s_082c3124[] __asm__("s_082c3124");
extern const char s_082c312c[] __asm__("s_082c312c");
extern const char s_082c3134[] __asm__("s_082c3134");
extern const char s_082c3184[] __asm__("s_082c3184");
extern const char s_082c31d8[] __asm__("s_082c31d8");
extern const char s_082c3228[] __asm__("s_082c3228");
extern const char s_082c3230[] __asm__("s_082c3230");
extern const char s_082c3278[] __asm__("s_082c3278");
extern const char s_082c3290[] __asm__("s_082c3290");
extern const char s_082c32a0[] __asm__("s_082c32a0");
extern const char s_082c32f4[] __asm__("s_082c32f4");
extern const char s_082c32fc[] __asm__("s_082c32fc");
extern const char s_082c3344[] __asm__("s_082c3344");
extern const char s_082c3394[] __asm__("s_082c3394");
extern const char s_082c33ec[] __asm__("s_082c33ec");
extern const char s_082c3438[] __asm__("s_082c3438");
extern const char s_082c3484[] __asm__("s_082c3484");
extern const char s_082c34d8[] __asm__("d_082c34d6+2");
extern const char s_082c34dc[] __asm__("s_082c34dc");
extern const char s_082c352c[] __asm__("s_082c352c");
extern const char s_082c3594[] __asm__("s_082c3594");
extern const char s_082c35a0[] __asm__("d_082c359d+3");
extern const char s_082c35a4[] __asm__("s_082c35a4");
extern const char s_082c3608[] __asm__("s_082c3608");
extern const char s_082c3658[] __asm__("s_082c3658");
extern const char s_082c368c[] __asm__("s_082c368c");
extern const char s_082c36c4[] __asm__("s_082c36c4");
extern const char s_082c3718[] __asm__("s_082c3718");
extern const char s_082c376c[] __asm__("s_082c376c");
extern const char s_082c37bc[] __asm__("s_082c37bc");
extern const char s_082c3818[] __asm__("d_082c3818");
extern const char s_082c381c[] __asm__("s_082c381c");
extern const char s_082c3858[] __asm__("s_082c3858");
extern const char s_082c38ac[] __asm__("s_082c38ac");
extern const char s_082c38e0[] __asm__("s_082c38e0");
extern const char s_082c3938[] __asm__("s_082c3938");
extern const char s_082c3988[] __asm__("s_082c3988");
extern const char s_082c39cc[] __asm__("s_082c39cc");
extern const char s_082c3a34[] __asm__("s_082c3a34");
extern const char s_082c3a84[] __asm__("s_082c3a84");
extern const char s_082c3abc[] __asm__("s_082c3abc");
extern const char s_082c3aec[] __asm__("s_082c3aec");
extern const char s_082c3b3c[] __asm__("s_082c3b3c");
extern const char s_082c3b8c[] __asm__("s_082c3b8c");
extern const char s_082c3bdc[] __asm__("s_082c3bdc");
extern const char s_082c3c44[] __asm__("s_082c3c44");
extern const char s_082c3cb8[] __asm__("s_082c3cb8");
extern const char s_082c3cf0[] __asm__("s_082c3cf0");
extern const char s_082c3d40[] __asm__("s_082c3d40");
extern const char s_082c3d94[] __asm__("s_082c3d94");
extern const char s_082c3de0[] __asm__("s_082c3de0");
extern const char s_082c3e50[] __asm__("s_082c3e50");
extern const char s_082c3ec0[] __asm__("s_082c3ec0");
extern const char s_082c3f10[] __asm__("s_082c3f10");
extern const char s_082c3f3c[] __asm__("s_082c3f3c");
extern const char s_082c3f8c[] __asm__("s_082c3f8c");
extern const char s_082c3f94[] __asm__("s_082c3f94");
extern const char s_082c3fd8[] __asm__("s_082c3fd8");
extern const char s_082c3fe4[] __asm__("s_082c3fe4");
extern const char s_082c3ff0[] __asm__("s_082c3ff0");

int VCardDyn_InsertExtendedData(struct VCardDyn *const m, struct Cmd *const c) __asm__("FUN_080a4800");

static __inline__ int sVCardDyn_UpdateHashcodes(struct VCardDyn *const m, int id, int *found)
{
    int ret = 1;
    int nrow = 0;
    int ncol = 0;
    dynstring_t *ds = 0;
    char **tab = 0;
    int state = 1;

    if (m == 0) {
        ret = 4;
    } else if (id == 0) {
        ret = 4;
        CDispatcher_SendError2Router(m->owner, s_082c381c);
    } else {
        do {
            switch (state) {
            case 1:
                *found = 0;
                state = 2;
                break;
            case 2:
                if (dynstring_init(&ds) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3858);
                    state = 0;
                } else if (dynstring_sprintf(ds, s_082c38ac, m->hash, id) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c38e0);
                    state = 0;
                } else if (ObjectAccessCore_GetTable(m->core, ds->buf, &tab, &nrow, &ncol) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3938);
                    state = 0;
                } else {
                    ObjectAccessCore_FreeTable(m->core, tab);
                    if (m->dedup != 0)
                        state = 3;
                    else
                        state = 5;
                }
                break;
            case 3:
                if (dynstring_sprintf(ds, s_082c3988, m->devId, m->hash) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c39cc);
                    state = 0;
                } else if (ds == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3cb8);
                    state = 0;
                } else if (ObjectAccessCore_GetTable(m->core, ds->buf, &tab, &nrow, &ncol) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3a34);
                    state = 0;
                } else if (ncol != 1 || nrow != 2) {
                    ret = 5;
                    ObjectAccessCore_FreeTable(m->core, tab);
                    CDispatcher_SendError2Router(m->owner, s_082c3a84);
                    state = 0;
                } else {
                    int n = StarRec_PAL_atoi32(tab[1]);
                    ObjectAccessCore_FreeTable(m->core, tab);
                    if (n <= 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c3abc);
                        state = 0;
                    } else if (n == 1) {
                        CDispatcher_SendInfo2Router(m->owner, s_082c3aec);
                        state = 5;
                    } else {
                        CDispatcher_SendInfo2Router(m->owner, s_082c3b3c);
                        state = 4;
                    }
                }
                break;
            case 4:
                if (ObjectAccessCore_Object_Delete(m->core, id) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3b8c);
                    state = 0;
                } else {
                    *found = 1;
                    state = 0;
                }
                break;
            case 5: {
                unsigned crc;
                char buf[0x40];

                if (dynstring_sprintf(ds, s_082c3bdc, m->devId, s_082c3594) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3c44);
                    state = 0;
                } else if (ds == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3cb8);
                    state = 0;
                } else if (ObjectAccessCore_GetTable(m->core, ds->buf, &tab, &nrow, &ncol) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3cf0);
                    state = 0;
                } else if (nrow == 0) {
                    CDispatcher_SendInfo2Router(m->owner, s_082c3d40);
                    ObjectAccessCore_FreeTable(m->core, tab);
                    state = 0;
                } else if (nrow >= 3) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3d94);
                    ObjectAccessCore_FreeTable(m->core, tab);
                    state = 0;
                } else {
                    unsigned crc2;
                    memset(buf, 0, 0x40);
                    crc = StarRec_PAL_atoi32(tab[ncol]);
                    sprintf(buf, s_082c03f4, m->hash);
                    ObjectAccessCore_FreeTable(m->core, tab);
                    crc2 = StarRec_Crc32Update(crc, buf, StarRec_PAL_strlen(buf));
                    if (dynstring_sprintf(ds, s_082c3de0, crc2, m->devId) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c3e50);
                        state = 0;
                    } else if (ObjectAccessCore_GetTable(m->core, ds->buf, &tab, &nrow, &ncol) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c3ec0);
                        state = 0;
                    } else {
                        ObjectAccessCore_FreeTable(m->core, tab);
                        state = 0;
                    }
                }
                break;
            }
            default:
                CDispatcher_SendError2Router(m->owner, s_082c3f10);
                state = 0;
                break;
            }
        } while (state != 0);
        if (ds != 0)
            dynstring_deInit(&ds);
    }
    return ret;
}

static __inline__ int sVCardDyn_AnalyzeTypeVCard(struct VCardDyn *const m, struct Cmd *const c)
{
    int ret = 1;
    int found = 0;

    if (StarRec_PAL_strcmp(s_082c312c, c->sub) == 0) {
        int ok = 1;
        void *a0 = 0;
        void *a1 = 0;
        void *a2 = 0;
        unsigned int a3 = 0;

        if (m->devId != 0) {
            ok = ret;
        } else {
            int *dev;
            if (GCFStrArray_Init(&a0) != 0) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c3134);
            } else if (GCFStrArray_Init(&a1) != 0) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c3184);
            } else if (GCFStrArray_Init(&a2) != 0) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c31d8);
            } else if (GCFStrArray_Add(a0, s_082c3228) != 0) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c3230);
            } else if (GCFStrArray_Add(a1, m->isBt != 0 ? s_082c3278 : s_082c3290) != 0) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c32a0);
            } else if (m->isBt != 0) {
                if (GCFStrArray_Add(a0, s_082c32f4) != 0) {
                    ok = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c32fc);
                } else if (GCFStrArray_Add(a1, m->btaddr) != 0) {
                    ok = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3344);
                }
            }
            dev = &m->pad40;
            if (ObjectAccessCore_DevProp_GetDevices(m->core, m->devType, a0, a1, a2) != 1) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c3394);
            } else if (GCFStrArray_GetNumOfItems(a2, &a3) != 0) {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c33ec);
            } else if (a3 == 1) {
                if (GCFStrArray_GetAsInteger(a2, 0, &m->devId) != 0) {
                    ok = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3438);
                } else if (ObjectAccessCore_Object_GetCount(m->core, dev[5], 4, &m->count) != 1) {
                    ok = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3484);
                }
            } else if (a3 == 0) {
                struct DevData dd;
                StarRec_PAL_memset(&dd, 0, sizeof(dd));
                StarRec_PAL_strncpy(dd.name, (const char *)m->cfg[1], 0x3f);
                if (m->isBt != 0) {
                    StarRec_PAL_strncat(dd.name, s_082c34d8, 0x3f - StarRec_PAL_strlen(dd.name));
                    StarRec_PAL_strncat(dd.name, m->btName, 0x3f - StarRec_PAL_strlen(dd.name));
                }
                if (ObjectAccessCore_Device_Add(m->core, dev[3], &dd) != 1) {
                    ok = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c34dc);
                } else {
                    dev[5] = dd.id;
                    if (sVCardDyn_DevicePropertyAdd(m, s_082c3228, m->isBt != 0 ? s_082c3278 : s_082c3290) != 1) {
                        ok = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c352c);
                    } else if (sVCardDyn_DevicePropertyAdd(m, s_082c3594, s_082c35a0) != 1) {
                        ok = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c35a4);
                    } else if (m->isBt != 0 && sVCardDyn_DevicePropertyAdd(m, s_082c32f4, m->btaddr) != 1) {
                        ok = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c3608);
                    }
                }
            } else {
                ok = 5;
                CDispatcher_SendError2Router(m->owner, s_082c3658);
            }
            if (a0 != 0)
                GCFStrArray_DeInit(&a0);
            if (a1 != 0)
                GCFStrArray_DeInit(&a1);
            if (a2 != 0)
                GCFStrArray_DeInit(&a2);
        }
        ret = ok;
        if (ret == 1) {
            if (m->count >= m->maxEntries) {
                ret = 7;
                CDispatcher_SendError2Router(m->owner, s_082c368c);
            } else {
                struct ObjData obj;

                m->hash = 0;
                StarRec_PAL_memset(&obj, 0, sizeof(obj));
                obj.devId = m->devId;
                obj.type = 4;
                obj.hash = 0;
                if (ObjectAccessCore_Object_Add(m->core, &obj) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c36c4);
                } else {
                    int out = 0;
                    void *arr = 0;
                    m->objId = obj.id;
                    if (GCFStrArray_Init(&arr) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c3718);
                    } else if (GCFStrArray_Add(arr, s_082c11f0) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c376c);
                    } else if (GCFStrArray_Add(arr, s_082c11f0) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c376c);
                    } else if (GCFStrArray_Add(arr, s_082c11f0) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c376c);
                    } else if (GCFStrArray_Add(arr, s_082c11f0) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c376c);
                    } else if (GCFStrArray_AddByInteger(arr, 0) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c376c);
                    } else if (ObjectAccessCore_OICmplx_Add(m->core, obj.id, 1, arr, &out) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c37bc);
                    }
                }
            }
        }
    } else if (StarRec_PAL_strcmp(s_082c3818, c->sub) == 0) {
        if (m->tmpPtr != 0) {
            if (*m->tmpPtr != 0) {
                internStarRec_PAL_free(*m->tmpPtr);
                *m->tmpPtr = 0;
            }
            internStarRec_PAL_free(m->tmpPtr);
            m->tmpPtr = 0;
        }
        if (sVCardDyn_UpdateHashcodes(m, m->objId, &found) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c3f3c);
        } else if (found == 0) {
            m->recvCount++;
            m->count++;
            if (m->notifyStep != 0 && (m->recvCount % m->notifyStep) == 0)
                VCardDyn_Received_Event(m);
        }
        m->objId = 0;
    } else if (StarRec_PAL_strcmp(s_082c3f8c, c->sub) == 0) {
        ret = 5;
    } else {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c3f94);
    }
    return ret;
}

int VCardDyn_InsertExtendedData(struct VCardDyn *const m, struct Cmd *const c)
{
    int ret = 1;

    if (m == 0) {
        ret = 5;
    } else if (c == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c30e4);
    } else if (StarRec_PAL_strcmp(s_082c3124, c->name) == 0) {
        ret = sVCardDyn_AnalyzeTypeVCard(m, c);
    } else if (StarRec_PAL_strcmp(s_082c3fd8, c->name) == 0) {
        ret = sVCardDyn_Property(m, c);
    } else if (StarRec_PAL_strcmp(s_082c3fe4, c->name) == 0) {
        m->objId = 0;
        m->flags |= 4;
    } else {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c3ff0);
    }
    return ret;
}
