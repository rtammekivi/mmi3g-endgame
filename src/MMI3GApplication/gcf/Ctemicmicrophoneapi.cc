/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "Ctemicmicrophoneapi.h"

extern const CHBTraceInfo traceModeMicPreProcessing __asm__("d_09d7cca8");

extern const char sAudioMatrixSetModeLayer[] __asm__("s_09970998");
extern const char sModeName[] __asm__("s_099709b4");
extern const char sOnModeMicPreProcessingUnableToAppendTheFvTo[] __asm__("s_099709c0");
extern const char sSetOption[] __asm__("s_09970a20");
extern const char sOnModeMicPreProcessingUnableToFreeTheGCFStruct[] __asm__("s_09970a2c");
extern const char sD[] __asm__("s_09970a78");
extern const char sSseMicClipStats[] __asm__("s_09970a80");
extern const char sOnMicClippingStatisticUnableToBuildTheValueString[] __asm__("s_09970a94");
extern const char sSaipGetSSEParam[] __asm__("s_09970ae4");
extern const char sSseParamId[] __asm__("s_09970af8");
extern const char sOnMicClippingStatisticUnableToAppendTheFvTo[] __asm__("s_09970b08");
extern const char sOnMicClippingStatisticErrorSendingTheSystemcall[] __asm__("s_09970b68");
extern const char sOnMicClippingStatisticUnableToFreeTheGCFStruct[] __asm__("s_09970bb4");
extern const char sSaipSetSSEParam[] __asm__("s_09970c00");
extern const char sSseSendMuteSwitch[] __asm__("s_09970c14");
extern const char sOnSendMuteSwitchUnableToAppendTheFvTo[] __asm__("s_09970c28");
extern const char sSseParam[] __asm__("s_09970c80");
extern const char sOnSendMuteSwitchErrorSendingTheSystemcall[] __asm__("s_09970c8c");
extern const char sOnSendMuteSwitchUnableToFreeTheGCFStruct[] __asm__("s_09970cd4");
extern const char sMapGCFMessageToApi[] __asm__("s_09970d7c");
extern const char sMapGCFMessageToApiUnknownAddress[] __asm__("s_09970dac");

int Ctemicmicrophoneapi::modeMicPreProcessing(CtemicscpCallback *callback, const CHBString &mode,
                                              const CHBString &option)
{
    CHBTrace trace(&traceModeMicPreProcessing);
    int failed = 0;
    GCFStruct *gcf = createGCFStruct(sAudioMatrixSetModeLayer);
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sModeName, mode.c_str())) {
            trace.error(sOnModeMicPreProcessingUnableToAppendTheFvTo,
                        sModeName, mode.c_str());
            failed = 1;
        } else if (GCFStruct_AppendIdentFV(gcf, sSetOption, option.c_str())) {
            trace.error(sOnModeMicPreProcessingUnableToAppendTheFvTo,
                        sSetOption, option.c_str());
            failed = 1;
        } else if (!Ctemicscpapi::send(gcf, callback))
            failed = 1;
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnModeMicPreProcessingUnableToFreeTheGCFStruct);
            failed = 1;
        }
    } else
        failed = 1;
    return failed;
}

int Ctemicmicrophoneapi::micClippingStatistic(CtemicscpCallback *callback, int channel)
{
    int failed = 0;
    CHBTrace trace(&traceModeMicPreProcessing);
    CHBString id;
    if (!id.format(sD, sSseMicClipStats, channel)) {
        trace.error(sOnMicClippingStatisticUnableToBuildTheValueString);
        failed = 1;
    } else {
        GCFStruct *gcf = createGCFStruct(sSaipGetSSEParam);
        if (!gcf)
            failed = 1;
        else {
            if (GCFStruct_AppendStringFV(gcf, sSseParamId, id.c_str())) {
                trace.error(sOnMicClippingStatisticUnableToAppendTheFvTo,
                            sSseParamId, id.c_str());
                failed = 1;
            } else if (!Ctemicscpapi::send(gcf, callback)) {
                trace.error(sOnMicClippingStatisticErrorSendingTheSystemcall);
                failed = 1;
            }
            if (GCFStruct_FreeGCFStruct(gcf)) {
                trace.error(sOnMicClippingStatisticUnableToFreeTheGCFStruct);
                failed = 1;
            }
        }
    }
    return failed;
}

int Ctemicmicrophoneapi::sendMuteSwitch(CtemicscpCallback *callback, const CHBString &value)
{
    int failed = 0;
    CHBTrace trace(&traceModeMicPreProcessing);
    GCFStruct *gcf = createGCFStruct(sSaipSetSSEParam);
    if (!gcf)
        failed = 1;
    else {
        if (GCFStruct_AppendStringFV(gcf, sSseParamId, sSseSendMuteSwitch)) {
            trace.error(sOnSendMuteSwitchUnableToAppendTheFvTo,
                        sSseParamId, sSseSendMuteSwitch);
            failed = 1;
        } else if (GCFStruct_AppendStringFV(gcf, sSseParam, value.c_str())) {
            trace.error(sOnSendMuteSwitchUnableToAppendTheFvTo,
                        sSseParam, value.c_str());
            failed = 1;
        } else if (!Ctemicscpapi::send(gcf, callback)) {
            trace.error(sOnSendMuteSwitchErrorSendingTheSystemcall);
            failed = 1;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnSendMuteSwitchUnableToFreeTheGCFStruct);
            failed = 1;
        }
    }
    return failed;
}

void Ctemicmicrophoneapi::mapGCFMessageToApi(CtemicscpapiListener *source, const CHBString &name, GCFStruct *gcf,
                                             CtemicscpCallback *callback)
{
    CtemicmicrophoneapiListener *listener = 0;
    CHBTrace trace(&traceModeMicPreProcessing);
    trace.info(sMapGCFMessageToApi, name.c_str());
    if (source)
        listener = (CtemicmicrophoneapiListener *)source->listener();
    int invalid = !listener || !gcf;
    if (invalid)
        ;
    else if (gcf->type == 2 && gcf->dest->name) {
        if (!StarRec_PAL_strcmp(gcf->dest->name, sAudioMatrixSetModeLayer))
            onModeMicPreProcessing(listener, gcf, callback);
        else if (!StarRec_PAL_strcmp(gcf->dest->name, sSaipGetSSEParam))
            onMicClippingStatistic(listener, gcf, callback);
        else if (!StarRec_PAL_strcmp(gcf->dest->name, sSaipSetSSEParam))
            onSendMuteSwitch(listener, gcf, callback);
    } else if (gcf->type == 4) {
    } else if (gcf->type == 5) {
    } else if ((gcf->type == 1 || gcf->type == 2) && gcf->dest->name && StarRec_PAL_strlen(gcf->dest->name))
        trace.info(sMapGCFMessageToApiUnknownAddress, gcf->dest->name);
}
