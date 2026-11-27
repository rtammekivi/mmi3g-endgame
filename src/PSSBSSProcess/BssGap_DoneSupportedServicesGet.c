/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_enable_list[] __asm__("s_0835f908");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_ds_init_en[] __asm__("s_0835fc0c");
extern const char s_ds_init_svc[] __asm__("s_0835fc58");
extern const char s_ds_fv_en[] __asm__("s_0835fca4");
extern const char s_ds_fv_svc[] __asm__("s_0835fd00");
extern const char s_ds_common[] __asm__("s_0835fd5c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int BssGap_RespCommon(void **call, const char *error) __asm__("FUN_081aa30c");

int BssGap_DoneSupportedServicesGet(void **call, const char *error, void *enList, void *svcList) __asm__("FUN_081aba6c");

int BssGap_DoneSupportedServicesGet(void **call, const char *error, void *enList, void *svcList)
{
    int ok = 1;

    if (enList == 0 && GCFStruct_InitListFV(&enList, s_enable_list) != 0) {
        ok = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_ds_init_en);
    }
    if (svcList == 0 && GCFStruct_InitListFV(&svcList, s_service_list) != 0) {
        ok = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_ds_init_svc);
    }
    if (ok == 1) {
        if (GCFStruct_AppendFV(*call, enList) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(bssgap.owner, s_ds_fv_en);
        }
        if (GCFStruct_AppendFV(*call, svcList) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(bssgap.owner, s_ds_fv_svc);
        }
    }
    if (BssGap_RespCommon(call, error) == 0) {
        ok = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_ds_common);
    }
    return ok;
}
