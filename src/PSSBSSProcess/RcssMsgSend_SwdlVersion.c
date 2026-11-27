/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SwdlVersion(struct RcssSrv *s, void *gcf, struct SwdlVersion *v) __asm__("FUN_08113610");

extern const char msg_svNoGcf[] __asm__("s_08302924");
extern const char id_svModId[] __asm__("s_0830295c");
extern const char id_svModName[] __asm__("s_08302964");
extern const char id_svAppVer[] __asm__("s_08302970");
extern const char msg_svList[] __asm__("s_08302978");
extern const char msg_svListAppend[] __asm__("s_083029a8");
extern const char id_svProtocol[] __asm__("s_083029e0");
extern const char id_svSysName[] __asm__("s_083029ec");
extern const char id_svHwNum[] __asm__("s_083029f8");
extern const char id_svHwVer[] __asm__("s_08302a00");
extern const char id_svSwNum[] __asm__("s_08302a08");
extern const char id_svSwVer[] __asm__("s_08302a10");
extern const char id_svSerNum[] __asm__("s_08302a18");
extern const char id_svSparePartNum[] __asm__("s_08302a20");
extern const char id_svInfo[] __asm__("s_08302a30");
extern const char id_svEcuOriginHw[] __asm__("s_08302a38");
extern const char id_svSuppIdHw[] __asm__("s_08302a48");
extern const char id_svDiagVerHw[] __asm__("s_08302a54");
extern const char id_svReservedHw[] __asm__("s_08302a60");
extern const char id_svHwVerHw[] __asm__("s_08302a6c");
extern const char id_svSwVerHw[] __asm__("s_08302a78");
extern const char id_svPartNoHw[] __asm__("s_08302a84");
extern const char id_svNoModulesSw[] __asm__("s_08302a90");
extern const char id_svEcuOriginSw[] __asm__("s_08302aa0");
extern const char id_svSuppIdSw[] __asm__("s_08302ab0");
extern const char id_svDiagVerSw[] __asm__("s_08302abc");
extern const char id_svReservedSw[] __asm__("s_08302ac8");
extern const char id_svSwVerSw[] __asm__("s_08302ad4");
extern const char id_svPartNoSw[] __asm__("s_08302ae0");
extern const char msg_svAppend[] __asm__("s_08302aec");
extern const char msg_svSend[] __asm__("s_08302b1c");

int RcssMsgSend_SwdlVersion(struct RcssSrv *s, void *gcf, struct SwdlVersion *v)
{
    int ok = 1;
    void *ids = 0;
    void *names = 0;
    void *vers = 0;
    unsigned int i;

    if (s == 0)
        return 0;
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_svNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_InitListFV(&ids, id_svModId) != 0
            || GCFStruct_InitListFV(&names, id_svModName) != 0
            || GCFStruct_InitListFV(&vers, id_svAppVer) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_svList);
            ok = 0;
        } else {
            for (i = 0; i < 7; i++) {
                if (StarRec_PAL_strlen(v->mod[i].name) != 0) {
                    if (GCFStruct_AppendIntListFV(ids, v->mod[i].id) != 0
                        || StringList_Append(names, v->mod[i].name) != 0
                        || GCFStruct_AppendIntListFV(vers, v->mod[i].ver) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_svListAppend);
                        ok = 0;
                    }
                }
            }
        }
        if (ok != 0) {
            if (v->ecu_origin_hw == 0 && v->supp_id_hw == 0 && v->diag_ver_hw == 0 && v->reserved_hw == 0
                && v->no_modules_sw == 0 && v->ecu_origin_sw == 0 && v->supp_id_sw == 0
                && v->diag_ver_sw == 0 && v->reserved_sw == 0) {
                if (GCFStruct_AppendIntFV(gcf, id_svProtocol, v->protocol) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSysName, v->sys_name) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svHwNum, v->hw_num) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svHwVer, v->hw_ver) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSwNum, v->sw_num) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSwVer, v->sw_ver) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSerNum, v->ser_num) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSparePartNum, v->spare_part_num) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svInfo, v->info) != 0
                    || GCFStruct_AppendFV(gcf, ids) != 0
                    || GCFStruct_AppendFV(gcf, names) != 0
                    || GCFStruct_AppendFV(gcf, vers) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_svAppend);
                    ok = 0;
                }
            } else {
                if (GCFStruct_AppendIntFV(gcf, id_svProtocol, v->protocol) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSysName, v->sys_name) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svEcuOriginHw, v->ecu_origin_hw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svSuppIdHw, v->supp_id_hw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svDiagVerHw, v->diag_ver_hw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svReservedHw, v->reserved_hw) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svHwVerHw, v->hw_ver_hw) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSwVerHw, v->sw_ver_hw) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svPartNoHw, v->part_no_hw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svNoModulesSw, v->no_modules_sw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svEcuOriginSw, v->ecu_origin_hw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svSuppIdSw, v->supp_id_sw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svDiagVerSw, v->diag_ver_sw) != 0
                    || GCFStruct_AppendIntFV(gcf, id_svReservedSw, v->reserved_sw) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svSwVerSw, v->sw_ver_sw) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svPartNoSw, v->part_no_sw) != 0
                    || GCFStruct_AppendStringFV(gcf, id_svInfo, v->info) != 0
                    || GCFStruct_AppendFV(gcf, ids) != 0
                    || GCFStruct_AppendFV(gcf, names) != 0
                    || GCFStruct_AppendFV(gcf, vers) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_svAppend);
                    ok = 0;
                }
            }
        }
        if (ok != 0 && RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_svSend);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    if (gcf != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return 0;
}
