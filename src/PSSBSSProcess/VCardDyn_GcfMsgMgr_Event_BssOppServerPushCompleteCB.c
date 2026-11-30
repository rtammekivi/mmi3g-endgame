/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PDIStats {
    int f0;
    int f4;
    int count;
    int pad[3];
};

struct PDIParser {
    char pad00[0x10];
    int (*GetStatistics)(void *obj, struct PDIStats *st);
    char pad14[0x2c - 0x14];
    void *obj;
};

struct VCardDyn {
    void *owner;
    char pad04[0x20 - 0x04];
    struct PDIParser *parser;
    char pad24[40 - 0x24];
    unsigned int flags;
    char pad2c[0x68 - 0x2c];
    int received;
};

struct VCardDyn_evnt {
    struct VCardDyn *vc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sVCardDyn_ParserDeInit(struct VCardDyn *vc) __asm__("FUN_0809bb4c");

extern const char msg_notOpen[] __asm__("s_082b4ae4");
extern const char msg_stats[] __asm__("s_082b4b54");
extern const char msg_deinit[] __asm__("s_082b4bac");
extern const char msg_state[] __asm__("s_082b4c00");
extern const char msg_aborted[] __asm__("s_082b4c3c");
extern const char msg_discarded[] __asm__("s_082b4c9c");

void VCardDyn_GcfMsgMgr_Event_BssOppServerPushCompleteCB(void *arg, int status) __asm__("FUN_0809bbcc");

static void sVCardDyn_BssOppServerPushCompleteEvent(struct VCardDyn *vc)
{
    struct PDIStats st;
    int state = 1;

    while (state != 0) {
        switch (state) {
        case 1: {
            unsigned int mask = 0x200;

            if ((vc->flags & mask) == 0)
                state = 0;
            else {
                if (vc->parser->GetStatistics(vc->parser->obj, &st) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_stats);
                else
                    vc->received += st.count;
                state = 2;
            }
            break;
        }
        case 2: {
            unsigned int mask = 0x200;

            if ((vc->flags & mask) == 0)
                state = 0;
            else {
                if (sVCardDyn_ParserDeInit(vc) != 1)
                    CDispatcher_SendError2Router(vc->owner, msg_deinit);
                else
                    vc->flags &= ~0x200;
                state = 0;
            }
            break;
        }
        default:
            CDispatcher_SendError2Router(vc->owner, msg_state);
            state = 0;
            break;
        }
    }
}

void VCardDyn_GcfMsgMgr_Event_BssOppServerPushCompleteCB(void *arg, int status)
{
    struct VCardDyn_evnt *d = arg;

    if (d == 0)
        return;
    if (d->vc != 0) {
        if (status == 1) {
            if (!(d->vc->flags & 1))
                CDispatcher_SendError2Router(d->vc->owner, msg_notOpen);
            else
                sVCardDyn_BssOppServerPushCompleteEvent(d->vc);
        } else if (status == 2)
            CDispatcher_SendInfo2Router(d->vc->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->vc->owner, msg_discarded);
    }
    internStarRec_PAL_free(d);
}
