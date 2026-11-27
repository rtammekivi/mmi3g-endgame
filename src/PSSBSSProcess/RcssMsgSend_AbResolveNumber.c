/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbResolveNumber(struct RcssSrv *s, char (*nums)[41], unsigned int count) __asm__("FUN_08113498");

extern const char msg_arnNoServer[] __asm__("s_08302784");
extern const char msg_arnParam[] __asm__("s_083027c0");
extern const char id_arnSuffix[] __asm__("s_082f4a24");
extern const char msg_arnNoGcf[] __asm__("s_083027f0");
extern const char id_numberList[] __asm__("s_082f6b90");
extern const char msg_arnList[] __asm__("s_08302820");
extern const char msg_arnAppend[] __asm__("s_08302868");
extern const char msg_arnAppendFV[] __asm__("s_083028a8");
extern const char msg_arnSend[] __asm__("s_083028ec");

int RcssMsgSend_AbResolveNumber(struct RcssSrv *s, char (*nums)[41], unsigned int count)
{
    unsigned int i;
    char dst[52];
    void *gcf = 0;
    void *list = 0;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_arnNoServer);
        ok = 0;
    } else if (nums == 0 || count == 0) {
        CDispatcher_SendError2Router(s->owner, msg_arnParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_arnSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_arnNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_InitListFV(&list, id_numberList) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_arnList);
            ok = 0;
        } else {
            for (i = 0; i < count; i++) {
                if (StringList_Append(list, nums[i]) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_arnAppend);
                    ok = 0;
                    break;
                }
            }
        }
        if (ok != 0) {
            if (GCFStruct_AppendFV(gcf, list) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_arnAppendFV);
                ok = 0;
            } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_arnSend);
                ok = 0;
            }
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
