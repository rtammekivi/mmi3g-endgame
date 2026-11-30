/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x248 - 0x04];
    int searchState;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_0835ca44");
extern const char s_name_list[] __asm__("s_0835d6e0");
extern const char s_address_list[] __asm__("s_08362e20");
extern const char s_cod_list[] __asm__("s_083639b0");
extern const char s_security_list[] __asm__("s_08363a18");
extern const char s_connection_list[] __asm__("s_08363a70");
extern const char s_create[] __asm__("s_0836869c");
extern const char s_init_name[] __asm__("s_083686d4");
extern const char s_init_address[] __asm__("s_0836871c");
extern const char s_init_cod[] __asm__("s_08368768");
extern const char s_init_security[] __asm__("s_083687bc");
extern const char s_init_connection[] __asm__("s_08368808");
extern const char s_set[] __asm__("s_08368854");
extern const char s_append_name[] __asm__("s_08368890");
extern const char s_append_address[] __asm__("s_083688d4");
extern const char s_append_cod[] __asm__("s_0836891c");
extern const char s_append_security[] __asm__("s_0836896c");
extern const char s_append_connection[] __asm__("s_083689b4");
extern const char s_send[] __asm__("s_08368a00");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BssGap_SetDeviceListParameters(void *names, void *addrs, void *cods, void *secs, void *conns)
    __asm__("FUN_081adec8");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");

int BssGap_EvntDeviceListChanged(void) __asm__("FUN_081b2160");

int BssGap_EvntDeviceListChanged(void)
{
    int ok = 0;
    int sent;
    void *iter;
    void *evnt;
    void *names;
    void *addrs;
    void *cods;
    void *secs;
    void *conns;
    const char *dest;

    if (bssgap.searchState != 3) {
        iter = 0;
        ok = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_evnt)) != 0) {
            evnt = 0;
            names = 0;
            addrs = 0;
            cods = 0;
            secs = 0;
            conns = 0;
            sent = 0;
            if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_create);
            else if (GCFStruct_InitListFV(&names, s_name_list) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_init_name);
            else if (GCFStruct_InitListFV(&addrs, s_address_list) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_init_address);
            else if (GCFStruct_InitListFV(&cods, s_cod_list) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_init_cod);
            else if (GCFStruct_InitListFV(&secs, s_security_list) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_init_security);
            else if (GCFStruct_InitListFV(&conns, s_connection_list) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_init_connection);
            else if (BssGap_SetDeviceListParameters(names, addrs, cods, secs, conns) == 0)
                CDispatcher_SendError2Router(bssgap.owner, s_set);
            else if (GCFStruct_AppendFV(evnt, names) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_name);
            else if (GCFStruct_AppendFV(evnt, addrs) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_address);
            else if (GCFStruct_AppendFV(evnt, cods) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_cod);
            else if (GCFStruct_AppendFV(evnt, secs) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_security);
            else if (GCFStruct_AppendFV(evnt, conns) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_connection);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_send);
            } else
                sent = 1;
            ok = ok && sent;
        }
    }
    return ok;
}
