/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceOnAddressBookResolve __asm__("d_09d7845c");

extern const char sNumberList[] __asm__("s_0996436c");
extern const char sOnAddressBookResolveGcfStructIsNull[] __asm__("s_09969774");
extern const char sOnAddressBookResolveNotAbleToParseForNumberlist[] __asm__("s_099697b0");
extern const char sOnAddressBookResolveNotAbleToGetSizeOfList[] __asm__("s_099697f8");
extern const char sOnAddressBookResolveWrongType[] __asm__("s_0996983c");
extern const char sOnAddressBookResolveElementIsFromWrongType[] __asm__("s_09969870");
extern const char sOnAddressBookResolveCallbackDoesNotWorkedCorrect[] __asm__("s_099698b4");

void CtemicBthsApi::onAddressBookResolve(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookResolve);
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookResolveGcfStructIsNull);
        else {
            CBthsStringList numbers;
            register int zero __asm__("r0") = 0;
            GCFFV *list = (GCFFV *)zero;
            unsigned count = zero;
            unsigned i = 0;
            if (GCFStruct_GetNextFV4Name(gcf->params, sNumberList, &list)) {
                trace.error(sOnAddressBookResolveNotAbleToParseForNumberlist);
                return;
            }
            if (GCFFV_GetListSize(list, &count)) {
                trace.error(sOnAddressBookResolveNotAbleToGetSizeOfList);
                return;
            }
            if (list->valueType != 5) {
                trace.error(sOnAddressBookResolveWrongType);
                return;
            }
            numbers = CBthsStringList(count);
            GCFFV *item = (GCFFV *)list->value;
            while (item && i < count) {
                if (item->valueType != 2) {
                    trace.info(sOnAddressBookResolveElementIsFromWrongType);
                    return;
                }
                i++;
                numbers.append(CHBString(item->value));
                item = item->next;
            }
            int failed = callback->onAddressBookResolve(numbers, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnAddressBookResolveCallbackDoesNotWorkedCorrect);
        }
    }
}
