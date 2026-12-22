/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceRespReadOperatorList __asm__("d_09d787ec");

extern const char sStateList[] __asm__("s_099639d8");
extern const char sCodeList[] __asm__("s_099639e4");
extern const char sNameList[] __asm__("s_099639f0");
extern const char sShortNameList[] __asm__("s_099639fc");
extern const char sRespReadOperatorListErrorCannotCreatList[] __asm__("s_09963a0c");
extern const char sOperatorstateUnknown[] __asm__("s_09963a4c");
extern const char sOperatorstateSelected[] __asm__("s_09963a64");
extern const char sOperatorstateForbidden[] __asm__("s_09963a7c");
extern const char sOperatorstateAvailable[] __asm__("s_09963a94");
extern const char sRespReadOperatorListErrorAppendingData[] __asm__("s_09963aac");
extern const char sCount[] __asm__("s_09963ae8");
extern const char sRespReadOperatorListErrorAppendingList[] __asm__("s_09963af0");

int CtemicBthsApi::respReadOperatorList(const SApiOperator *list, unsigned count, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespReadOperatorList);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        GCFFV *states = 0;
        GCFFV *codes = 0;
        GCFFV *names = 0;
        GCFFV *shortNames = 0;
        int ok = 1;
        if (GCFStruct_InitListFV(&states, sStateList) || GCFStruct_InitListFV(&codes, sCodeList) || GCFStruct_InitListFV(&names, sNameList) || GCFStruct_InitListFV(&shortNames, sShortNameList)) {
            trace.error(sRespReadOperatorListErrorCannotCreatList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                const SApiOperator &op = list[i];
                int error = 1;
                switch (op.state) {
                case 0:
                    error = GCFStruct_AppendIdentListFV(states, sOperatorstateUnknown);
                    break;
                case 1:
                    error = GCFStruct_AppendIdentListFV(states, sOperatorstateSelected);
                    break;
                case 2:
                    error = GCFStruct_AppendIdentListFV(states, sOperatorstateForbidden);
                    break;
                case 3:
                    error = GCFStruct_AppendIdentListFV(states, sOperatorstateAvailable);
                    break;
                }
                if (error || GCFStruct_AppendStringListFV(codes, op.code) || GCFStruct_AppendStringListFV(names, op.name) || GCFStruct_AppendStringListFV(shortNames, op.shortName)) {
                    trace.error(sRespReadOperatorListErrorAppendingData);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (GCFStruct_AppendIntFV(gcf, sCount, count) || GCFStruct_AppendFV(gcf, states) || GCFStruct_AppendFV(gcf, codes) || GCFStruct_AppendFV(gcf, names) || GCFStruct_AppendFV(gcf, shortNames)) {
                    trace.error(sRespReadOperatorListErrorAppendingList);
                    ok = 0;
                }
            }
        }
        if (ok)
            return sendResultResp(result, &gcf);
    }
    freeGCF(&gcf);
    return 0;
}
