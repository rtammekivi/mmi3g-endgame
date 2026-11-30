/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct DAEvent {
    struct DataAccess *da;
};

extern const char msg_execute[] __asm__("s_082d8e04");
extern const char msg_aborted[] __asm__("s_082d8e70");
extern const char msg_discarded[] __asm__("s_082d8ecc");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void DataAccess_Handle_IrmcEvntCB(void *pEvent, int type) __asm__("FUN_080ba1a0");

void DataAccess_Handle_IrmcEvntCB(void *pEvent, int type)
{
    struct DAEvent *ev = pEvent;

    if (ev == 0)
        return;
    if (ev->da != 0) {
        if (type == 1)
            CDispatcher_SendInfo2Router(ev->da->owner, msg_execute);
        else if (type == 2)
            CDispatcher_SendInfo2Router(ev->da->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(ev->da->owner, msg_discarded);
    }
    StarRec_PAL_free(ev);
}
