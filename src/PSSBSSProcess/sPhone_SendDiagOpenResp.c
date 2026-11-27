/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SendDiagOpenResp(struct sPhone *p, void *gcf, const char *result) __asm__("FUN_08134ae8");

extern const char id_result[] __asm__("s_08318674");
extern const char msg_doResp[] __asm__("s_0832b800");

int sPhone_SendDiagOpenResp(struct sPhone *p, void *gcf, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0)
        err = 1;
    else if (result == 0)
        err = 1;
    else if (sPhone_SendGCFResp(p, gcf, id_result, result) != 0)
        CDispatcher_SendError2Router(p->owner, msg_doResp);
    return err;
}
