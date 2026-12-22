/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 */
#include "CHBTrace.h"
#include "Ctemicbluetoothdiagnoseapi.h"

extern const CHBTraceInfo traceBluetoothDiagnoseApi __asm__("d_09d83534");
extern "C" {
void *hbMemset(void *dst, int value, unsigned size) __asm__("FUN_0804b7cc");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_0804c39c");
unsigned hbStrlen(const char *s) __asm__("FUN_08048f00");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sMapGCFMessageToApiS[] __asm__("s_099e8b3c");
extern const char sIntegrityGetVersionList[] __asm__("s_099e8b70");
extern const char sBssDiagOpen[] __asm__("s_099e8b8c");
extern const char sBssDiagClose[] __asm__("s_099e8b9c");
extern const char sBssDiagExecute[] __asm__("s_099e8bac");
extern const char sMapGCFMessageToApiUnknownAddressS[] __asm__("s_099e8bc0");
extern const char sParamList[] __asm__("s_099e8c08");
extern const char sBssDiagModeAntennaStatus[] __asm__("s_099e8c14");
extern const char sOnOpenModeIsNotKnownIWillBeIgnored[] __asm__("s_099e8c34");
extern const char sMode[] __asm__("s_099e8c80");
extern const char sOnOpenNotAbleToAppendMode[] __asm__("s_099e8c88");
extern const char sOnOpenNotAbleToAppendTheParamList[] __asm__("s_099e8cc4");
extern const char sOnOpenNotAbleToFreeListInErrorCase[] __asm__("s_099e8d0c");
extern const char sOnOpenNotAbleToFreeGCFStruct[] __asm__("s_099e8d54");
extern const char sOnOpenGcfstructIsNull[] __asm__("s_099e8d98");
extern const char sNameList[] __asm__("s_099e92a0");
extern const char sValueList[] __asm__("s_099e92ac");
extern const char sRespExecuteCallbackDoesNotWorked[] __asm__("s_099e92b8");

void Ctemicbluetoothdiagnoseapi::mapGCFMessageToApi(CtemicscpapiListener *api, const CHBString &name, GCFStruct *gcf,
                                                    CtemicscpCallback *cookie)
{
    CtemicbluetoothdiagnoseapiListener *listener = 0;
    CHBTrace trace(&traceBluetoothDiagnoseApi);
    trace.info(sMapGCFMessageToApiS, name.c_str());
    if (api)
        listener = (CtemicbluetoothdiagnoseapiListener *)api->listener();
    if (((listener == 0) | (gcf == 0)) == 0) {
        if (gcf->type == 2 && gcf->dest->name && StarRec_PAL_strcmp(gcf->dest->name, sIntegrityGetVersionList) == 0)
            respIntegrityVersionRead(listener, gcf);
        else if (gcf->type == 2 && gcf->dest->name &&
                 StarRec_PAL_strcmp(gcf->dest->name, CHBString(sBssDiagOpen).c_str()) == 0)
            respOpen(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
                 StarRec_PAL_strcmp(gcf->dest->name, CHBString(sBssDiagClose).c_str()) == 0)
            respClose(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
                 StarRec_PAL_strcmp(gcf->dest->name, CHBString(sBssDiagExecute).c_str()) == 0)
            respExecute(listener, gcf, cookie);
        else if (gcf->type == 5) {
        } else if (gcf->type == 1 || gcf->type == 2) {
            if (gcf->dest->name && hbStrlen(gcf->dest->name))
                trace.warning(sMapGCFMessageToApiUnknownAddressS, gcf->dest->name);
        }
    }
}

int Ctemicbluetoothdiagnoseapi::onOpen(CtemicscpCallback *cookie, int mode)
{
    register int zero __asm__("r0") = 0;
    int ok = 1;
    CHBString cmd;
    GCFFV *list = (GCFFV *)zero;
    char modeName[200];
    hbMemset(modeName, 0, sizeof(modeName));
    CHBTrace trace(&traceBluetoothDiagnoseApi);
    cmd = CHBString(sBssDiagOpen);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_InitListFV(&list, sParamList)) {
            ok = 0;
            list = 0;
        }
        if (mode == 0)
            StarRec_PAL_strcpy(modeName, sBssDiagModeAntennaStatus);
        else
            trace.error(sOnOpenModeIsNotKnownIWillBeIgnored, mode);
        if (GCFStruct_AppendIdentFV(gcf, sMode, modeName)) {
            trace.error(sOnOpenNotAbleToAppendMode);
            ok = 0;
        }
        if (list && GCFStruct_AppendFV(gcf, list)) {
            ok = 0;
            trace.error(sOnOpenNotAbleToAppendTheParamList);
            if (GCFStruct_FreeFV(list))
                trace.error(sOnOpenNotAbleToFreeListInErrorCase);
        }
        if (ok == 1) {
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnOpenNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        trace.error(sOnOpenGcfstructIsNull);
    }
    return ok;
}

void Ctemicbluetoothdiagnoseapi::respExecute(CtemicbluetoothdiagnoseapiListener *listener, GCFStruct *gcf,
                                             CtemicscpCallback *cookie)
{
    int rc = 5;
    CHBStringList names(0);
    CHBStringList values(0);
    CHBString value;
    register int zero __asm__("r0") = 0;
    GCFFV *nameList = (GCFFV *)zero;
    GCFFV *valueList = (GCFFV *)zero;
    unsigned valueCount = zero;
    unsigned nameCount = zero;
    unsigned i = 0;
    CHBTrace trace(&traceBluetoothDiagnoseApi);
    if (gcf) {
        rc = getErrorCode(gcf);
        if (GCFStruct_GetNextFV4Name(gcf->params, sNameList, &nameList))
            rc = 5;
        if (GCFStruct_GetNextFV4Name(gcf->params, sValueList, &valueList))
            rc = 5;
        if (!valueList || !nameList) {
            rc = 5;
        } else {
            if (GCFStruct_GetListLength(nameList, &valueCount))
                rc = 5;
            if (GCFStruct_GetListLength(nameList, &nameCount))
                rc = 5;
            if (nameCount != valueCount) {
                rc = 5;
            } else {
                names.resize(nameCount);
                values.resize(nameCount);
            }
            if (nameList->valueType != 5 || valueList->valueType != 5)
                rc = 5;
            GCFFV *fv;
            for (fv = (GCFFV *)nameList->value; fv && ((i < valueCount) & (rc == 1)); i++) {
                if (fv->valueType != 2) {
                    rc = 5;
                } else {
                    value = CHBString(fv->value);
                    names.insert(i, 1, &value);
                }
                fv = fv->next;
            }
            for (fv = (GCFFV *)valueList->value, i = 0; fv && ((i < valueCount) & (rc == 1)); i++) {
                if (fv->valueType != 2) {
                    rc = 5;
                } else {
                    value = CHBString(fv->value);
                    values.insert(i, 1, &value);
                }
                fv = fv->next;
            }
        }
    }
    if (listener) {
        if (listener->respExecute(names, values, rc, cookie))
            trace.error(sRespExecuteCallbackDoesNotWorked);
    }
}
