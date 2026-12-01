/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad04[0x14 - 0x04];
    void *db;
    char pad18[0x24 - 0x18];
    const char *path;
    int busyTimeout;
    int compress;
    char pad30[0x34 - 0x30];
    void *traceFile;
    int trace;
};

struct OAOpenOpts {
    int mode;
    int a;
    int b;
};

struct OATypeEntry {
    const char *name;
    int id;
};

extern const char oa_zero[] __asm__("d_082717bc");
extern const struct OAOpenOpts oa_openOpts __asm__("d_082717bc+64");
extern const struct OATypeEntry oa_types[4] __asm__("d_08271af2+2");
extern const char fmt_busyTimeout[] __asm__("s_08271808");
extern const char msg_recreated[] __asm__("s_0827181c");
extern const char msg_incompatible[] __asm__("s_08271880");
extern const char msg_cannotOpen[] __asm__("s_082718e4");
extern const char msg_paramError[] __asm__("s_08271940");
extern const char msg_memError[] __asm__("s_08271994");
extern const char msg_alreadyOpen[] __asm__("s_082719e8");
extern const char msg_openFailed[] __asm__("s_08271a18");
extern const char msg_compressing[] __asm__("s_08271a5c");
extern const char msg_compressFailed[] __asm__("s_08271a8c");
extern const char msg_getVersion[] __asm__("s_08271b14");
extern const char fmt_version[] __asm__("s_08271b6c");
extern const char str_default[] __asm__("s_08271bb0");
extern const char msg_groupAdd[] __asm__("s_08271bb8");
extern const char msg_groupGetID[] __asm__("s_08271c10");
extern const char msg_typeAdd[] __asm__("s_08271c6c");
extern const char msg_typeGetID[] __asm__("s_08271cc4");
extern const char msg_typeInvalid[] __asm__("s_08271d20");
extern const char msg_checkFailed[] __asm__("s_08271d64");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int prvObjectAccessCore_Open(void *db, const char *path, const char *opts, struct OAOpenOpts o) __asm__("FUN_0807a04c");
int prvObjectAccessCore_TraceOn(void *db, void *file) __asm__("FUN_08079724");
int prvObjectAccessCore_Compress(void *db) __asm__("FUN_0807951c");
int prvObjectAccessCore_GetVersion(void *db, int *ver) __asm__("FUN_080799c0");
int ObjectAccessCore_DevGroup_GetID(void *db, const char *name, int *id) __asm__("FUN_080743f8");
int ObjectAccessCore_DevGroup_Add(void *db, const char *name, int *id) __asm__("FUN_08073f64");
int ObjectAccessCore_ObjType_GetID(void *db, const char *name, int *id) __asm__("FUN_08076e44");
int ObjectAccessCore_ObjType_Add(void *db, int id, const char *name) __asm__("FUN_08076b08");

int ObjectAccess_Open(struct OA *self) __asm__("FUN_0806bd44");

int ObjectAccess_Open(struct OA *const self)
{
    char opts[64];
    struct OAOpenOpts o;
    int ret;

    opts[0] = oa_zero[0];
    memset(opts + 1, 0, sizeof(opts) - 1);
    o = oa_openOpts;
    ret = 4;
    if (self != 0) {
        StarRec_PAL_sprintf(opts, fmt_busyTimeout, self->busyTimeout);
        ret = prvObjectAccessCore_Open(self->db, self->path, opts, o);
        switch (ret) {
        case 15:
            CDispatcher_SendError2Router(self->owner, msg_recreated);
            ret = 1;
            break;
        case 9:
            CDispatcher_SendError2Router(self->owner, msg_incompatible);
            break;
        case 5:
            CDispatcher_SendError2Router(self->owner, msg_cannotOpen);
            break;
        case 4:
            CDispatcher_SendError2Router(self->owner, msg_paramError);
            break;
        case 6:
            CDispatcher_SendError2Router(self->owner, msg_memError);
            break;
        case 14:
            CDispatcher_SendInfo2Router(self->owner, msg_alreadyOpen);
            break;
        case 1:
            break;
        default:
            CDispatcher_SendError2Router(self->owner, msg_openFailed);
            break;
        }
        if (ret == 1) {
            if (self->trace != 0)
                prvObjectAccessCore_TraceOn(self->db, self->traceFile);
            if (self->compress != 0) {
                CDispatcher_SendInfo2Router(self->owner, msg_compressing);
                if (prvObjectAccessCore_Compress(self->db) != 1) {
                    ret = 7;
                    CDispatcher_SendError2Router(self->owner, msg_compressFailed);
                }
            }
            if (ret == 1) {
                _Bool fail = 0;
                int ver[3];
                struct OATypeEntry types[4];
                char msg[128];
                int type = 0;
                int group = 0;
                unsigned int i;
                int r;

                memset(ver, 0, sizeof(ver));
                memcpy(types, oa_types, sizeof(types));
                if (self == 0)
                    fail = 1;
                else {
                    if (prvObjectAccessCore_GetVersion(self->db, ver) != 1) {
                        fail = 1;
                        CDispatcher_SendError2Router(self->owner, msg_getVersion);
                    } else {
                        msg[0] = oa_zero[0];
                        memset(msg + 1, 0, sizeof(msg) - 1);
                        StarRec_PAL_sprintf(msg, fmt_version, ver[0], ver[1], ver[2]);
                        CDispatcher_SendInfo2Router(self->owner, msg);
                    }
                    if (!fail) {
                        r = ObjectAccessCore_DevGroup_GetID(self->db, str_default, &group);
                        if (r == 10) {
                            if (ObjectAccessCore_DevGroup_Add(self->db, str_default, &group) != 1) {
                                fail = 1;
                                CDispatcher_SendError2Router(self->owner, msg_groupAdd);
                            }
                        } else if (r != 1) {
                            fail = 1;
                            CDispatcher_SendError2Router(self->owner, msg_groupGetID);
                        }
                        if (!fail) {
                            i = 0;
                            do {
                                r = ObjectAccessCore_ObjType_GetID(self->db, types[i].name, &type);
                                if (r == 10) {
                                    if (ObjectAccessCore_ObjType_Add(self->db, types[i].id, types[i].name) != 1) {
                                        fail = 1;
                                        CDispatcher_SendError2Router(self->owner, msg_typeAdd);
                                    }
                                } else if (r != 1) {
                                    fail = 1;
                                    CDispatcher_SendError2Router(self->owner, msg_typeGetID);
                                } else if (types[i].id != type) {
                                    fail = 1;
                                    CDispatcher_SendError2Router(self->owner, msg_typeInvalid);
                                }
                                i++;
                            } while (!fail && i < 4);
                        }
                    }
                }
                if (fail) {
                    ret = 7;
                    CDispatcher_SendError2Router(self->owner, msg_checkFailed);
                }
            }
        }
    }
    return ret;
}
