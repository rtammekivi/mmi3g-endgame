/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
#include "CHBString.h"

void constructString(CHBString *text, const char *value) __asm__("FUN_08078040");
void destroyString(CHBString *text) __asm__("FUN_08077774");

extern CHBString phoneNames[2] __asm__("d_09d05618");
extern const char nameNadPhone[] __asm__("s_096ed440");
extern const char nameEol[] __asm__("s_096ec698");

extern const CHBTraceInfo traceConstructor __asm__("d_09d057c4");
extern const char nameConstructor[] __asm__("s_096ecac4");
extern const CHBTraceInfo traceGetVersion __asm__("d_09d057b8");
extern const char nameGetVersion[] __asm__("s_096ecb00");
extern const CHBTraceInfo traceGetImplVersion __asm__("d_09d057ac");
extern const char nameGetImplVersion[] __asm__("s_096ecb3c");
extern const CHBTraceInfo traceRequestReadSMDetails __asm__("d_09d057a0");
extern const char nameRequestReadSMDetails[] __asm__("s_096ecb7c");
extern const CHBTraceInfo traceRequestReadPDU __asm__("d_09d05794");
extern const char nameRequestReadPDU[] __asm__("s_096ecbc4");
extern const CHBTraceInfo traceRequestSetSMStatusRead __asm__("d_09d05788");
extern const char nameRequestSetSMStatusRead[] __asm__("s_096ecc04");
extern const CHBTraceInfo traceRequestSendTextSM __asm__("d_09d0577c");
extern const char nameRequestSendTextSM[] __asm__("s_096ecc4c");
extern const CHBTraceInfo traceRequestSendPDUSM __asm__("d_09d05770");
extern const char nameRequestSendPDUSM[] __asm__("s_096ecc90");
extern const CHBTraceInfo traceRequestStorePDU __asm__("d_09d05764");
extern const char nameRequestStorePDU[] __asm__("s_096eccd4");
extern const CHBTraceInfo traceRequestStoreTextSM __asm__("d_09d05758");
extern const char nameRequestStoreTextSM[] __asm__("s_096ecd14");
extern const CHBTraceInfo traceRequestDeleteSM __asm__("d_09d0574c");
extern const char nameRequestDeleteSM[] __asm__("s_096ecd58");
extern const CHBTraceInfo traceRequestDeleteAllSM __asm__("d_09d05740");
extern const char nameRequestDeleteAllSM[] __asm__("s_096ecd98");
extern const CHBTraceInfo traceRequestGetPDUList __asm__("d_09d05734");
extern const char nameRequestGetPDUList[] __asm__("s_096ecddc");
extern const CHBTraceInfo traceOnDownloadFinished __asm__("d_09d05728");
extern const char nameOnDownloadFinished[] __asm__("s_096ece20");
extern const CHBTraceInfo traceOnConnectionStateChanged __asm__("d_09d0571c");
extern const char nameOnConnectionStateChanged[] __asm__("s_096ece64");
extern const CHBTraceInfo traceOnWriteFinished __asm__("d_09d05710");
extern const char nameOnWriteFinished[] __asm__("s_096eceb0");
extern const CHBTraceInfo tracePrepareSMListAttr __asm__("d_09d05704");
extern const char namePrepareSMListAttr[] __asm__("s_096ecef0");
extern const CHBTraceInfo traceExtractListEntry __asm__("d_09d056f8");
extern const char nameExtractListEntry[] __asm__("s_096ecf34");
extern const CHBTraceInfo traceResolveNumbers __asm__("d_09d056ec");
extern const char nameResolveNumbers[] __asm__("s_096ecf78");
extern const CHBTraceInfo traceCopyNames __asm__("d_09d056e0");
extern const char nameCopyNames[] __asm__("s_096ecfb8");
extern const CHBTraceInfo traceUpdateSMListAttr __asm__("d_09d056d4");
extern const char nameUpdateSMListAttr[] __asm__("s_096ecff4");
extern const CHBTraceInfo traceIncomingSMS __asm__("d_09d056c8");
extern const char nameIncomingSMS[] __asm__("s_096ed038");
extern const CHBTraceInfo traceOverflowIndication __asm__("d_09d056bc");
extern const char nameOverflowIndication[] __asm__("s_096ed074");
extern const CHBTraceInfo traceOnSendFinished __asm__("d_09d056b0");
extern const char nameOnSendFinished[] __asm__("s_096ed0b8");
extern const CHBTraceInfo traceOnDeleteFinished __asm__("d_09d056a4");
extern const char nameOnDeleteFinished[] __asm__("s_096ed0f8");
extern const CHBTraceInfo traceRequestSetCenterNumber __asm__("d_09d05698");
extern const char nameRequestSetCenterNumber[] __asm__("s_096ed13c");
extern const CHBTraceInfo traceRequestSetValidityPeriod __asm__("d_09d0568c");
extern const char nameRequestSetValidityPeriod[] __asm__("s_096ed184");
extern const CHBTraceInfo traceRequestSetDeliveryReport __asm__("d_09d05680");
extern const char nameRequestSetDeliveryReport[] __asm__("s_096ed1d0");
extern const CHBTraceInfo traceRequestSetStoreSMOnSend __asm__("d_09d05674");
extern const char nameRequestSetStoreSMOnSend[] __asm__("s_096ed21c");
extern const CHBTraceInfo traceOnStatusCleared __asm__("d_09d05668");
extern const char nameOnStatusCleared[] __asm__("s_096ed264");
extern const CHBTraceInfo traceRequestReadStatusReportDetails __asm__("d_09d0565c");
extern const char nameRequestReadStatusReportDetails[] __asm__("s_096ed2a4");
extern const CHBTraceInfo traceOnSCAUpdate __asm__("d_09d05650");
extern const char nameOnSCAUpdate[] __asm__("s_096ed2f4");
extern const CHBTraceInfo traceOnSetSCAFinished __asm__("d_09d05644");
extern const char nameOnSetSCAFinished[] __asm__("s_096ed330");
extern const CHBTraceInfo traceGetNameFromSMList __asm__("d_09d05638");
extern const char nameGetNameFromSMList[] __asm__("s_096ed374");
extern const CHBTraceInfo traceRequestShutdown __asm__("d_09d0562c");
extern const char nameRequestShutdown[] __asm__("s_096ed3b8");
extern const CHBTraceInfo traceRequestForceShutdown __asm__("d_09d05620");
extern const char nameRequestForceShutdown[] __asm__("s_096ed3f8");

void staticInitSmsPresentationController(int initialize, int priority) __asm__("FUN_08966e20");

void staticInitSmsPresentationController(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceConstructor, nameConstructor);
    if (int c = g)
        traceInfoInit(&traceGetVersion, nameGetVersion);
    if (int c = g)
        traceInfoInit(&traceGetImplVersion, nameGetImplVersion);
    if (int c = g)
        traceInfoInit(&traceRequestReadSMDetails, nameRequestReadSMDetails);
    if (int c = g)
        traceInfoInit(&traceRequestReadPDU, nameRequestReadPDU);
    if (int c = g)
        traceInfoInit(&traceRequestSetSMStatusRead, nameRequestSetSMStatusRead);
    if (int c = g)
        traceInfoInit(&traceRequestSendTextSM, nameRequestSendTextSM);
    if (int c = g)
        traceInfoInit(&traceRequestSendPDUSM, nameRequestSendPDUSM);
    if (int c = g)
        traceInfoInit(&traceRequestStorePDU, nameRequestStorePDU);
    if (int c = g)
        traceInfoInit(&traceRequestStoreTextSM, nameRequestStoreTextSM);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceRequestDeleteSM, nameRequestDeleteSM);
    if (int c = g)
        traceInfoInit(&traceRequestDeleteAllSM, nameRequestDeleteAllSM);
    if (int c = g)
        traceInfoInit(&traceRequestGetPDUList, nameRequestGetPDUList);
    if (int c = g)
        traceInfoInit(&traceOnDownloadFinished, nameOnDownloadFinished);
    if (int c = g)
        traceInfoInit(&traceOnConnectionStateChanged, nameOnConnectionStateChanged);
    if (int c = g)
        traceInfoInit(&traceOnWriteFinished, nameOnWriteFinished);
    if (int c = g)
        traceInfoInit(&tracePrepareSMListAttr, namePrepareSMListAttr);
    if (int c = g)
        traceInfoInit(&traceExtractListEntry, nameExtractListEntry);
    if (int c = g)
        traceInfoInit(&traceResolveNumbers, nameResolveNumbers);
    if (int c = g)
        traceInfoInit(&traceCopyNames, nameCopyNames);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceUpdateSMListAttr, nameUpdateSMListAttr);
    if (int c = g)
        traceInfoInit(&traceIncomingSMS, nameIncomingSMS);
    if (int c = g)
        traceInfoInit(&traceOverflowIndication, nameOverflowIndication);
    if (int c = g)
        traceInfoInit(&traceOnSendFinished, nameOnSendFinished);
    if (int c = g)
        traceInfoInit(&traceOnDeleteFinished, nameOnDeleteFinished);
    if (int c = g)
        traceInfoInit(&traceRequestSetCenterNumber, nameRequestSetCenterNumber);
    if (int c = g)
        traceInfoInit(&traceRequestSetValidityPeriod, nameRequestSetValidityPeriod);
    if (int c = g)
        traceInfoInit(&traceRequestSetDeliveryReport, nameRequestSetDeliveryReport);
    if (int c = g)
        traceInfoInit(&traceRequestSetStoreSMOnSend, nameRequestSetStoreSMOnSend);
    if (int c = g)
        traceInfoInit(&traceOnStatusCleared, nameOnStatusCleared);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceRequestReadStatusReportDetails, nameRequestReadStatusReportDetails);
    if (int c = g)
        traceInfoInit(&traceOnSCAUpdate, nameOnSCAUpdate);
    if (int c = g)
        traceInfoInit(&traceOnSetSCAFinished, nameOnSetSCAFinished);
    if (int c = g)
        traceInfoInit(&traceGetNameFromSMList, nameGetNameFromSMList);
    if (int c = g)
        traceInfoInit(&traceRequestShutdown, nameRequestShutdown);
    if (int c = g)
        traceInfoInit(&traceRequestForceShutdown, nameRequestForceShutdown);
    if (int c = g) {
        constructString(&phoneNames[0], nameNadPhone);
        constructString(&phoneNames[1], nameEol);
    }
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g) {
        CHBString *text = phoneNames + 2;
        for (;;) {
            if (text == phoneNames)
                break;
            --text;
            destroyString(text);
        }
    }
    k = 0xffff;
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestForceShutdown);
    if (int c = g)
        traceInfoFini(&traceRequestShutdown);
    if (int c = g)
        traceInfoFini(&traceGetNameFromSMList);
    if (int c = g)
        traceInfoFini(&traceOnSetSCAFinished);
    if (int c = g)
        traceInfoFini(&traceOnSCAUpdate);
    if (int c = g)
        traceInfoFini(&traceRequestReadStatusReportDetails);
    if (int c = g)
        traceInfoFini(&traceOnStatusCleared);
    if (int c = g)
        traceInfoFini(&traceRequestSetStoreSMOnSend);
    if (int c = g)
        traceInfoFini(&traceRequestSetDeliveryReport);
    if (int c = g)
        traceInfoFini(&traceRequestSetValidityPeriod);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestSetCenterNumber);
    if (int c = g)
        traceInfoFini(&traceOnDeleteFinished);
    if (int c = g)
        traceInfoFini(&traceOnSendFinished);
    if (int c = g)
        traceInfoFini(&traceOverflowIndication);
    if (int c = g)
        traceInfoFini(&traceIncomingSMS);
    if (int c = g)
        traceInfoFini(&traceUpdateSMListAttr);
    if (int c = g)
        traceInfoFini(&traceCopyNames);
    if (int c = g)
        traceInfoFini(&traceResolveNumbers);
    if (int c = g)
        traceInfoFini(&traceExtractListEntry);
    if (int c = g)
        traceInfoFini(&tracePrepareSMListAttr);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnWriteFinished);
    if (int c = g)
        traceInfoFini(&traceOnConnectionStateChanged);
    if (int c = g)
        traceInfoFini(&traceOnDownloadFinished);
    if (int c = g)
        traceInfoFini(&traceRequestGetPDUList);
    if (int c = g)
        traceInfoFini(&traceRequestDeleteAllSM);
    if (int c = g)
        traceInfoFini(&traceRequestDeleteSM);
    if (int c = g)
        traceInfoFini(&traceRequestStoreTextSM);
    if (int c = g)
        traceInfoFini(&traceRequestStorePDU);
    if (int c = g)
        traceInfoFini(&traceRequestSendPDUSM);
    if (int c = g)
        traceInfoFini(&traceRequestSendTextSM);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestSetSMStatusRead);
    if (int c = g)
        traceInfoFini(&traceRequestReadPDU);
    if (int c = g)
        traceInfoFini(&traceRequestReadSMDetails);
    if (int c = g)
        traceInfoFini(&traceGetImplVersion);
    if (int c = g)
        traceInfoFini(&traceGetVersion);
    if (int c = g)
        traceInfoFini(&traceConstructor);
}
