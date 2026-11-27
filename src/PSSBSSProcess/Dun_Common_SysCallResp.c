/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Dun {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");

extern const char msg_noResp[] __asm__("s_08354344");
extern const char msg_noName[] __asm__("s_08354384");
extern const char msg_noValue[] __asm__("s_083543c0");
extern const char msg_append[] __asm__("s_083543fc");
extern const char msg_send[] __asm__("s_08354448");

int Dun_Common_SysCallResp(struct Dun *m, void *resp, const char *name, const char *value) __asm__("FUN_08166834");

int Dun_Common_SysCallResp(struct Dun *m, void *resp, const char *name, const char *value)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noResp);
    } else if (name == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noName);
    } else if (value == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noValue);
    } else if (GCFStruct_AppendIdentFV(resp, name, value) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_append);
    } else if (CDispatcher_SendGCFStruct2Router(m->owner, resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_send);
    }
    return ret;
}
