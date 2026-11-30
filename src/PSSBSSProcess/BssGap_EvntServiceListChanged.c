/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_0835cb2c");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_el_address[] __asm__("s_08368a44");
extern const char s_el_create[] __asm__("s_08368a8c");
extern const char s_el_append[] __asm__("s_08368ac8");
extern const char s_el_params[] __asm__("s_08368b24");
extern const char s_el_send[] __asm__("s_08368b64");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BssGap_AddServiceListParameters(void *gcf, int a, int b, int c, int d) __asm__("FUN_081af60c");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");

int BssGap_EvntServiceListChanged(const char *address, int a, int b, int c, int d) __asm__("FUN_081b2354");

int BssGap_EvntServiceListChanged(const char *address, int a, int b, int c, int d)
{
    int ret = 0;
    void *iter;
    const char *dest;

    if (address == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_el_address);
    else {
        iter = 0;
        ret = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_evnt)) != 0) {
            void *evnt = 0;
            int ok = 0;

            if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_el_create);
            else if (GCFStruct_AppendStringFV(evnt, s_address, address) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_el_append);
            else if (!BssGap_AddServiceListParameters(evnt, a, b, c, d))
                CDispatcher_SendError2Router(bssgap.owner, s_el_params);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_el_send);
            } else
                ok = 1;
            ret = ret && ok;
        }
    }
    return ret;
}
