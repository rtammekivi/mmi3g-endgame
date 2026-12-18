/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Entry {
    int id;
    char number[0x40];
    char name[0x40];
};

extern int merge_abort __asm__("d_0839eed0");

int BasePlugin_PhonebookCheck(int id) __asm__("FUN_080a6774");
void DataBase_FreeResult(char **r) __asm__("FUN_080a6438");
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_GetAsInteger(void *a, int i, int *v) __asm__("FUN_08046df4");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Remove(void *a, unsigned int i) __asm__("FUN_08048f6c");
int MergePlugin_AddPhonebook(int type, int * const pb) __asm__("FUN_080a8764");
const char *MergePlugin_NormalizeNumber(const char *s, char *buf, int n) __asm__("FUN_080a8aa0");
int MergePlugin_SplitNumber(const char *s, char *a, int na, char *b, int nb) __asm__("FUN_080a88d0");
int MergePlugin_SplitWords(const char *s, void *arr) __asm__("FUN_080a8b48");
int MergePlugin_StripNumber(const char *s, char *buf, int n) __asm__("FUN_080a8814");
int MergePlugin_TypeExists(int type) __asm__("FUN_080a84a8");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int Unidb_BindInt(void *st, int i, int v) __asm__("FUN_080b4d24");
int Unidb_BindText(void *st, int i, const char *s, int n) __asm__("FUN_080b4d50");
int Unidb_Exec(int db, const char *sql, char **res) __asm__("FUN_080b46d4");
int Unidb_Finalize(void *st) __asm__("FUN_080b4dac");
void Unidb_FreeResult(int db, char **t) __asm__("FUN_080b4648");
int Unidb_GetTable(int db, const char *sql, char ***t, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
int Unidb_ObjectExists(int db, const char *name, int type) __asm__("FUN_080b47bc");
int Unidb_Prepare(int db, const char *sql, int n, void **st, const char **tail) __asm__("FUN_080b4c88");
int Unidb_Reset(void *st) __asm__("FUN_080b4dd8");
int Unidb_Step(void *st) __asm__("FUN_080b4d80");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern const char s_082c6818[] __asm__("d_082c6818");
extern const char s_082c68f4[] __asm__("s_082c68f4");
extern const char s_082c6910[] __asm__("s_082c6910");
extern const char s_082c6a08[] __asm__("d_082c6a08");
extern const char s_082c6a0c[] __asm__("s_082c6a0c");
extern const char s_082c6a14[] __asm__("s_082c6a14");
extern const char s_082c6a20[] __asm__("s_082c6a20");
extern const char s_082c6b78[] __asm__("s_082c6b78");
extern const char s_082c6dc8[] __asm__("s_082c6dc8");
extern const char s_082c6dcc[] __asm__("s_082c6dcc");
extern const char s_082c6dd4[] __asm__("s_082c6dd4");
extern const char s_082c6de4[] __asm__("s_082c6de4");
extern const char s_082c6e10[] __asm__("s_082c6e10");
extern const char s_082c6e34[] __asm__("s_082c6e34");
extern const char s_082c6e54[] __asm__("s_082c6e54");
extern const char s_082c6e94[] __asm__("s_082c6e94");
extern const char s_082c6e9c[] __asm__("s_082c6e9c");
extern const char s_082c6f9c[] __asm__("s_082c6f9c");
extern const char s_082c6fbc[] __asm__("s_082c6fbc");
extern const char s_082c6ff0[] __asm__("s_082c6ff0");
extern const char s_082c7004[] __asm__("s_082c7004");
extern const char s_082c7030[] __asm__("s_082c7030");
extern const char s_082c7058[] __asm__("s_082c7058");
extern const char s_082c7078[] __asm__("s_082c7078");

int MergePlugin_CreateMerged(void *ids, int type, int mode, int * const pb) __asm__("FUN_080a8c98");

static __inline__ int sMergePlugin_CompareStripped(const char *const s1, const char *const s2)
{
    int cmp;

    if (s1 != 0 && s2 != 0) {
        unsigned int l1 = StarRec_PAL_strlen(s1);
        unsigned int l2 = StarRec_PAL_strlen(s2);
        unsigned int hi, lo;
        const char *lp, *sp;
        if (l1 >= l2) {
            hi = l1;
            lp = s1;
            lo = l2;
            sp = s2;
        } else {
            hi = l2;
            lp = s2;
            lo = l1;
            sp = s1;
        }
        if (hi == lo) {
            cmp = StarRec_PAL_strcmp(lp, sp);
        } else if (hi > 2 && lo > 2) {
            cmp = StarRec_PAL_strcmp(lp + hi - lo + 1, sp + 1);
            if (cmp == 0) {
                if (*sp == '0') {
                    if (*lp == '+' || *lp == '0')
                        ;
                    else
                        cmp = 1;
                    return cmp;
                }
                if (*sp == '+') {
                    if (*lp != '0')
                        cmp = -1;
                    return cmp;
                }
                cmp = StarRec_PAL_strcmp(s1, s2);
            }
        } else {
            cmp = StarRec_PAL_strcmp(s1, s2);
        }
        if (cmp < 0)
            cmp = -1;
        else
            cmp = (cmp > 0) ? 1 : 0;
    } else {
        cmp = -1;
    }
    return cmp;
}

static __inline__ int sMergePlugin_CompareNumbers(const char *const n1, const char *const n2)
{
    char a1[0x40];
    char a2[0x40];
    char t1[0x40];
    char t2[0x40];
    char s1[0x40];
    char s2[0x40];
    const char *p1;
    const char *p2;

    if (MergePlugin_SplitNumber(n1, a1, 0x40, s1, 0x40) == 1) {
        p1 = s1;
        if (MergePlugin_StripNumber(s1, t1, 0x40) == 1)
            p1 = t1;
    } else {
        p1 = n1;
    }
    if (MergePlugin_SplitNumber(n2, a2, 0x40, s2, 0x40) == 1) {
        p2 = s2;
        if (MergePlugin_StripNumber(s2, t2, 0x40) == 1)
            p2 = t2;
    } else {
        p2 = n2;
    }
    return sMergePlugin_CompareStripped(p1, p2);
}

static __inline__ int sMergePlugin_CompareNames(const char *name1, const char *name2)
{
    void *w1 = 0;
    void *w2 = 0;
    unsigned int c1 = 0;
    unsigned int c2 = 0;
    int okk = 1;

    if (name1 == 0 || name2 == 0)
        return 0;
    if (GCFStrArray_Init(&w1) != 0)
        okk = 0;
    else if (GCFStrArray_Init(&w2) != 0)
        okk = 0;
    else if (MergePlugin_SplitWords(name1, w1) == 0)
        okk = 0;
    else if (MergePlugin_SplitWords(name2, w2) == 0)
        okk = 0;
    else if (GCFStrArray_GetNumOfItems(w1, &c1) != 0)
        okk = 0;
    else if (GCFStrArray_GetNumOfItems(w2, &c2) != 0)
        okk = 0;
    else if (c1 != c2)
        okk = 0;
    else {
        unsigned int p = 0;
        char *x = 0;
        char *y = 0;
        while (p < c1) {
            int hit = 0;
            if (GCFStrArray_Get(w1, p, &x) != 0) {
                okk = 0;
                p = c1;
            } else {
                unsigned int q = 0;
                while (q < c2) {
                    if (GCFStrArray_Get(w2, q, &y) != 0) {
                        okk = 0;
                        q = c2;
                        p = c1;
                    } else if (StarRec_PAL_strcmp(x, y) == 0) {
                        if (GCFStrArray_Remove(w2, q) != 0) {
                            okk = 0;
                            q = c2;
                            p = c1;
                        } else {
                            hit = 1;
                            q = c2;
                            c2--;
                        }
                    }
                    q++;
                }
            }
            if (!hit) {
                okk = 0;
                p = c1;
            }
            p++;
        }
    }
    if (w1 != 0 && GCFStrArray_DeInit(&w1) != 0)
        okk = 0;
    if (w2 != 0 && GCFStrArray_DeInit(&w2) != 0)
        okk = 0;
    return okk;
}

int MergePlugin_CreateMerged(void *ids, int type, int mode, int * const pb)
{
    int ret = 0;
    unsigned int nids = 0;
    int *dbp = 0;
    int cnt = 0;
    int ncol = 0;
    struct Entry *ent = 0;
    int began = 0;
    int nrow = 0;
    char **tab = 0;
    char *err = 0;
    int first = 0;
    char idlist[1024];
    char sql[1024];
    int i;

    merge_abort = 0;
    if (ids == 0) {
        ret = 1;
    } else if (MergePlugin_TypeExists(type) == 0) {
        ret = 1;
    } else if (pb == 0 || (mode != 5 && mode != 0xf && mode != 4)) {
        ret = 1;
    } else {
        if (GCFStrArray_GetNumOfItems(ids, &nids) != 0) {
            ret = 1;
        } else if (nids == 0) {
            ret = 1;
        } else if (mode == 0xf && nids < 2) {
            ret = 1;
        } else {
            dbp = DataBase_GetDb();
            if (dbp == 0) {
                ret = 3;
            } else {
                if (mode == 0xf && GCFStrArray_GetAsInteger(ids, 0, &first) != 0)
                    ret = 1;
                if (ret == 0) {
                    unsigned int k = (mode == 0xf) ? 1 : 0;
                    sprintf(idlist, s_082c6dc8);
                    while (k < nids) {
                        char *s = 0;
                        if (GCFStrArray_Get(ids, k, &s) != 0) {
                            ret = 1;
                            k = nids;
                        } else {
                            int v = StarRec_PAL_atoi32(s);
                            if (BasePlugin_PhonebookCheck(v) == 0) {
                                ret = 1;
                                k = nids;
                            }
                            sprintf(idlist, s_082c6dcc, idlist, v);
                            if (k < nids - 1)
                                sprintf(idlist, s_082c6dd4, idlist, s_082c6910);
                        }
                        k++;
                    }
                }
            }
        }
    }
    if (ret == 0 && dbp != 0 && pb != 0) {
        if (Unidb_Exec(*dbp, s_082c6de4, &err) != 0) {
            DataBase_FreeResult(&err);
            ret = 3;
        } else {
            began = 1;
            if (MergePlugin_AddPhonebook(type, pb) != 1) {
                ret = 4;
            } else if (Unidb_ObjectExists(*dbp, s_082c6e10, 2) != 0x67) {
                sprintf(sql, s_082c6e34, s_082c6e10, s_082c6b78, s_082c6a20, s_082c6910);
                if (Unidb_Exec(*dbp, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
        }
        if (ret == 0 && dbp != 0) {
            sprintf(sql, s_082c6e54, s_082c6818, s_082c6e94, s_082c6a20, s_082c6b78, s_082c6910, idlist, s_082c6818);
            if (Unidb_GetTable(*dbp, sql, &tab, &ncol, &nrow, &err) != 0) {
                ret = 3;
                DataBase_FreeResult(&err);
            } else if (tab == 0) {
                ret = 4;
            } else {
                ent = (struct Entry *)internStarRec_PAL_malloc(ncol * sizeof(struct Entry));
                if (ent == 0) {
                    ret = 4;
                } else {
                    int row;
                    StarRec_PAL_memset(ent, 0, ncol * sizeof(struct Entry));
                    for (row = 1; row < ncol + 1; row++) {
                        int j;
                        int found = 0;
                        if (merge_abort != 0) {
                            ret = 5;
                            break;
                        }
                        for (j = 0; j < cnt; j++) {
                            if (merge_abort != 0) {
                                ret = 5;
                                break;
                            }
                            if (sMergePlugin_CompareNumbers(ent[j].number, tab[row * nrow + 1]) == 0
                                && ent[j].name != 0 && tab[row * nrow + 2] != 0) {
                                if (mode == 5) {
                                    if (sMergePlugin_CompareNames(ent[j].name, tab[row * nrow + 2]) == 1)
                                        found = 1;
                                } else if (StarRec_PAL_strcmp(ent[j].name, tab[row * nrow + 2]) == 0) {
                                    found = 1;
                                }
                                if (found == 1) {
                                    char b1[0x40], b2[0x40];
                                    unsigned int L1, L2;
                                    L1 = StarRec_PAL_strlen(MergePlugin_NormalizeNumber(ent[j].number, b1, 0x40));
                                    L2 = StarRec_PAL_strlen(MergePlugin_NormalizeNumber(tab[row * nrow + 1], b2, 0x40));
                                    if (L1 < L2) {
                                        ent[j].id = StarRec_PAL_atoi32(tab[row * nrow]);
                                        StarRec_PAL_strncpy(ent[j].number, tab[row * nrow + 1], 0x40);
                                        StarRec_PAL_strcpy(ent[j].name, tab[row * nrow + 2]);
                                    }
                                    j = cnt;
                                }
                            }
                        }
                        if (ret == 5)
                            break;
                        if (found == 0) {
                            ent[cnt].id = StarRec_PAL_atoi32(tab[row * nrow]);
                            if (tab[row * nrow + 1] != 0)
                                StarRec_PAL_strncpy(ent[cnt].number, tab[row * nrow + 1], 0x40);
                            else
                                StarRec_PAL_strcpy(ent[cnt].number, s_082c6dc8);
                            if (tab[row * nrow + 2] != 0)
                                StarRec_PAL_strncpy(ent[cnt].name, tab[row * nrow + 2], 0x40);
                            else
                                StarRec_PAL_strcpy(ent[cnt].name, s_082c6dc8);
                            cnt++;
                        }
                    }
                }
            }
        }
    }
    if (ret == 0 && dbp != 0 && pb != 0 && ent != 0) {
        void *st = 0;
        const char *tail = 0;

        sprintf(sql, s_082c6e9c, s_082c6f9c, s_082c68f4, s_082c68f4, s_082c6a0c, s_082c6a08, s_082c68f4,
                s_082c6a20, s_082c6a20, s_082c68f4, s_082c6910, s_082c6910, s_082c68f4, s_082c6818);
        if (Unidb_Exec(*dbp, sql, &err) != 0) {
            DataBase_FreeResult(&err);
            ret = 3;
        } else {
            sprintf(sql, s_082c6fbc, s_082c68f4, s_082c6a14, s_082c6a20, s_082c6910, s_082c6a08);
            if (Unidb_Prepare(*dbp, sql, StarRec_PAL_strlen(sql), &st, &tail) != 0) {
                ret = 4;
            } else {
                for (i = 0; i < cnt; i++) {
                    if (merge_abort != 0) {
                        ret = 5;
                        break;
                    }
                    if (Unidb_BindInt(st, 1, ent[i].id) != 0) {
                        ret = 4;
                        i = cnt;
                    } else {
                        if (ent[i].name != 0) {
                            if (Unidb_BindText(st, 2, ent[i].name, StarRec_PAL_strlen(ent[i].name)) != 0) {
                                ret = 4;
                                i = cnt;
                            }
                        } else {
                            if (Unidb_BindText(st, 2, s_082c6dc8, StarRec_PAL_strlen(s_082c6dc8)) != 0) {
                                ret = 4;
                                i = cnt;
                            }
                        }
                        if (ret == 0) {
                            if (Unidb_BindInt(st, 3, *pb) != 0) {
                                ret = 4;
                                i = cnt;
                            } else if (Unidb_BindInt(st, 4, i + 1) != 0 || Unidb_Step(st) != 0x65 ||
                                       Unidb_Reset(st) != 0) {
                                ret = 4;
                                i = cnt;
                            }
                        } else {
                            i = cnt;
                        }
                    }
                }
            }
            if (Unidb_Finalize(st) != 0)
                ret = 3;
            sprintf(sql, s_082c6ff0, s_082c6f9c);
            if (Unidb_Exec(*dbp, sql, &err) != 0) {
                DataBase_FreeResult(&err);
                ret = 3;
            }
        }
    }
    if (dbp != 0 && began == 1) {
        if (ret == 0) {
            if (Unidb_Exec(*dbp, s_082c7004, &err) != 0) {
                ret = 4;
                DataBase_FreeResult(&err);
            } else if (mode == 0xf) {
                int minid;
                int nr2;
                char **t2;
                char *er2;
                int nc2;
                char sql2[1024];

                er2 = 0;
                nr2 = 0;
                nc2 = 0;
                t2 = 0;
                minid = 0;

                sprintf(sql2, s_082c7030, s_082c6818, s_082c68f4, s_082c6910, *pb);
                if (Unidb_GetTable(*dbp, sql2, &t2, &nr2, &nc2, &er2) == 0) {
                    if (nr2 == 1) {
                        minid = StarRec_PAL_atoi32(t2[nc2]);
                        Unidb_FreeResult(*dbp, t2);
                    } else {
                        ret = 4;
                    }
                } else {
                    ret = 3;
                    DataBase_FreeResult(&er2);
                }
                if (ret == 0) {
                    sprintf(sql2, s_082c7058, s_082c68f4, s_082c6818, minid + first - 1);
                    if (Unidb_Exec(*dbp, sql2, &er2) != 0) {
                        ret = 3;
                        DataBase_FreeResult(&er2);
                    }
                }
            }
        } else {
            if (Unidb_Exec(*dbp, s_082c7078, &err) != 0) {
                ret = 4;
                DataBase_FreeResult(&err);
            }
        }
    }
    if (tab != 0 && dbp != 0)
        Unidb_FreeResult(*dbp, tab);
    if (ent != 0)
        internStarRec_PAL_free(ent);
    return ret;
}
