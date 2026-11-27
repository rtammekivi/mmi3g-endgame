/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
    const char *name;
};

struct TTYdev;

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int TTYdev_GetModems(struct TTYdev *t, void *arg, void *cb) __asm__("FUN_0815f4e8");
int sTTYdev_GetModemsCallback(void *ctx, void *a, void *b, void *c) __asm__("FUN_0815f140");
int sTTYdev_EvntMsgCallback(struct TTYdev *t, struct GCFStruct *msg) __asm__("FUN_0815f19c");

extern const char str_startup[] __asm__("s_08351450");

int sTTYdev_EvntMsgCallback(struct TTYdev *t, struct GCFStruct *msg)
{
    if (t == 0 || msg == 0)
        return 1;
    if (StarRec_PAL_strcmp(msg->name, str_startup) == 0
        && TTYdev_GetModems(t, t, sTTYdev_GetModemsCallback) == 0)
        return 1;
    return 0;
}
