/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Dun {
    void *owner;
};

struct DunChannel {
    char name[0x44];
    char peer[0x48];
    int writeId;
    int writeDone;
};

struct GCFResp {
    char pad0[8];
    int id;
    const char **sender;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");

extern const char msg_noResp[] __asm__("s_08354638");
extern const char msg_inconsistent[] __asm__("s_08354674");
extern const char str_error[] __asm__("s_083546a8");
extern const char msg_getError[] __asm__("s_083546b0");
extern const char str_writeErrorNone[] __asm__("s_083546e4");
extern const char msg_error[] __asm__("s_083546f8");

int check_write_answer(struct GCFResp *resp, struct Dun *m, struct DunChannel *c) __asm__("FUN_081669f0");

int check_write_answer(struct GCFResp *resp, struct Dun *m, struct DunChannel *c)
{
    int ret = 0;
    const char *error;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(m->owner, msg_noResp);
        else if (StarRec_PAL_strcmp(c->peer, *resp->sender) == 0) {
            error = 0;
            if (c->writeId != resp->id)
                CDispatcher_SendError2Router(m->owner, msg_inconsistent);
            else if (GCFStruct_GetIdentifier(resp, str_error, &error) != 0)
                CDispatcher_SendError2Router(m->owner, msg_getError);
            else if (StarRec_PAL_strcmp(error, str_writeErrorNone) != 0)
                CDispatcher_SendInfo2Router(m->owner, msg_error);
            else {
                ret = 1;
                c->writeDone = 1;
            }
        }
    }
    return ret;
}
