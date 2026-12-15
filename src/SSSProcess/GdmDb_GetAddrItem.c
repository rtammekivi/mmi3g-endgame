/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-cse-follow-jumps */

struct GdmName {
    const char *name;
    int value;
};

struct GdmList {
    const char *name;
    int n;
    int f8;
    struct GdmName **items;
};

struct GdmStrList {
    const char *name;
    int n;
    int f8;
    const char **items;
};

struct GdmVar {
    const char *name;
    int type;
    int f8;
    int n_enums;
    const char **enums;
    int entry;
};

struct GdmDb {
    char f0[0x28];
    int n_events;
    const char **events;
    int f30;
    int n_vars;
    struct GdmVar **vars;
    int f3c;
    int n_addrs;
    struct GdmList **addrs;
    int f48;
    int n_names;
    struct GdmList **names;
    int f54;
    int n_cmds;
    struct GdmStrList **cmds;
    int f60;
    int n_ids;
    struct GdmName **ids;
    int f6c;
    int n_enums;
    struct GdmName **enums;
};

const char *GdmDb_GetAddrItem(struct GdmDb *db, const int id, const int i) __asm__("FUN_08053a46");

const char *GdmDb_GetAddrItem(struct GdmDb *db, const int id, const int i)
{
    const char *ret = 0;

    if (db != 0)
        if (id >= 0)
            if (id < db->n_addrs)
                if (db->addrs != 0) {
                    ret = (const char *)db->addrs[id];
                    if (ret != 0 && i >= 0 && i < ((struct GdmList *)ret)->n) {
                        if (((struct GdmList *)ret)->items != 0) {
                            ret = (const char *)((struct GdmList *)ret)->items[i];
                            if (ret != 0)
                                ret = (const char *)((struct GdmName *)ret)->name;
                            else
                                ret = 0;
                        } else
                            ret = 0;
                    } else
                        ret = 0;
                }
    return ret;
}
