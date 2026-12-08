/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OAVersion {
    int major;
    int minor;
    int revision;
};

struct OACallback {
    void (*fn)(void *arg);
    void *arg;
};

struct OACore {
    int id;
    int open;
    int f8[4];
    void *cbs;
    void (*cb)(void *ctx, int error, const char *msg);
    void *ctx;
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_remove(const char *path) __asm__("FUN_08048888");
int Unidb_Open(const char *file, int *id) __asm__("FUN_080b4a88");
int Unidb_Close(int id) __asm__("FUN_080b4ba0");
int Unidb_SetBusyTimeout(int id, const char *opt) __asm__("FUN_080b4e8c");
int dsdk_ListSize(void *list, unsigned int *n) __asm__("FUN_08090298");
int dsdk_GetAt(void *list, unsigned int idx, void *out) __asm__("FUN_080901ec");
int prvObjectAccessCore_IntegrityCheck(struct OACore *db) __asm__("FUN_08079c8c");
int sPrvObjectAccessCore_InsertVersion(struct OACore *db, const struct OAVersion ver) __asm__("FUN_080797fc");

extern const char str_memory[] __asm__("s_082869cc");
extern const char fmt_cantOpen[] __asm__("s_082869d8");
extern const char msg_integrity[] __asm__("s_08286a0c");
extern const char msg_params[] __asm__("s_08286a40");
extern const char msg_cantClose[] __asm__("s_08286a74");
extern const char fmt_remove[] __asm__("s_08286a9c");
extern const char fmt_cantRemove[] __asm__("s_08286acc");

int prvObjectAccessCore_Open(struct OACore *db, const char *path, const char *busyOpt, struct OAVersion ver)
    __asm__("FUN_0807a04c");

int prvObjectAccessCore_Open(struct OACore *db, const char *path, const char *busyOpt, struct OAVersion ver)
{
    int ret = 1;
    const char *name = 0;
    struct OACallback *cb = 0;
    int retry = 2;
    int state = 1;
    char msg[256];
    char removeMsg[256];
    char failMsg[256];
    unsigned int count;
    unsigned int i;

    if (db == 0)
        ret = 4;
    else if (db->open != 0)
        ret = 14;
    else
        while (state != 0) {
            switch (state) {
            case 1:
                name = path != 0 ? path : str_memory;
                state = 2;
                break;
            case 2:
                if (--retry != -1)
                    state = 3;
                else {
                    ret = 7;
                    state = 0;
                }
                break;
            case 3:
                if (Unidb_Open(name, &db->id) == 0) {
                    db->open = 1;
                    state = 4;
                } else {
                    if (db->cb != 0) {
                        StarRec_PAL_sprintf(msg, fmt_cantOpen, name);
                        db->cb(db->ctx, 1, msg);
                    }
                    ret = 7;
                    state = 5;
                }
                break;
            case 4:
                ret = prvObjectAccessCore_IntegrityCheck(db);
                if (ret == 1)
                    state = 6;
                else if (ret == 15) {
                    if (db->cb != 0)
                        db->cb(db->ctx, 0, msg_integrity);
                    state = 8;
                } else
                    state = 9;
                break;
            case 6:
                if (busyOpt != 0) {
                    if (Unidb_SetBusyTimeout(db->id, busyOpt) != 0) {
                        if (db->cb != 0)
                            db->cb(db->ctx, 0, msg_params);
                    }
                }
                state = 7;
                break;
            case 7:
                ret = sPrvObjectAccessCore_InsertVersion(db, ver);
                if (ret == 1)
                    state = 10;
                else if (ret == 9)
                    state = 8;
                else
                    state = 9;
                break;
            case 10:
                i = 0;
                count = 0;
                if (dsdk_ListSize(db->cbs, &count) != 0) {
                    ret = 7;
                    state = 0;
                } else {
                    for (i = 0; i < count; i++) {
                        if (dsdk_GetAt(db->cbs, i, &cb) != 0) {
                            ret = 7;
                            i = count;
                        } else
                            cb->fn(cb->arg);
                    }
                    state = 0;
                }
                break;
            case 8:
                if (Unidb_Close(db->id) == 0) {
                    db->open = 0;
                    state = 5;
                } else {
                    if (db->cb != 0)
                        db->cb(db->ctx, 1, msg_cantClose);
                    ret = 7;
                    state = 0;
                }
                break;
            case 9:
                if (Unidb_Close(db->id) != 0) {
                    if (db->cb != 0)
                        db->cb(db->ctx, 1, msg_cantClose);
                    ret = 7;
                    state = 0;
                } else {
                    db->open = 0;
                    state = 0;
                }
                break;
            case 5:
                if (db->cb != 0) {
                    StarRec_PAL_sprintf(removeMsg, fmt_remove, path);
                    db->cb(db->ctx, 0, removeMsg);
                }
                if (StarRec_PAL_remove(path) == 0)
                    state = 2;
                else {
                    if (db->cb != 0) {
                        StarRec_PAL_sprintf(failMsg, fmt_cantRemove, path);
                        db->cb(db->ctx, 1, failMsg);
                    }
                    ret = 7;
                    state = 0;
                }
                break;
            default:
                ret = 7;
                state = 0;
                break;
            }
        }
    return ret;
}
