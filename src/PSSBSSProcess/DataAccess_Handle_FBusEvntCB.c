/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0xf8 - 0x04];
    void *fbusCb;
    void *fbusUserdata;
};

struct DAEvent {
    struct DataAccess *da;
    char name[1];
};

extern const char msg_cb[] __asm__("s_082d8f28");
extern const char msg_userdata[] __asm__("s_082d8f64");
extern const char s_received[] __asm__("s_082d8fa8");
extern const char msg_aborted[] __asm__("s_082d8fcc");
extern const char msg_discarded[] __asm__("s_082d9028");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void DataAccess_Handle_FBusEvntCB(void *pEvent, int type) __asm__("FUN_080ba200");

void DataAccess_Handle_FBusEvntCB(void *pEvent, int type)
{
    struct DAEvent *ev = pEvent;

    if (pEvent == 0)
        return;
    if (ev->da != 0) {
        if (ev->da->fbusCb == 0)
            CDispatcher_SendError2Router(ev->da->owner, msg_cb);
        else if (ev->da->fbusUserdata == 0)
            CDispatcher_SendError2Router(ev->da->owner, msg_userdata);
        else if (type == 1)
            StarRec_PAL_strcmp(ev->name, s_received);
        else if (type == 2)
            CDispatcher_SendInfo2Router(ev->da->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(ev->da->owner, msg_discarded);
    }
    StarRec_PAL_free(ev);
}
