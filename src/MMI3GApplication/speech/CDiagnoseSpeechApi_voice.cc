/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiDeleteVoice __asm__("d_09ce2ee4");
extern const CHBTraceInfo tiSyncVoice __asm__("d_09ce2ef0");

extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsPars[] __asm__("s_095a0540");
extern const char sPatternNr[] __asm__("s_095a057c");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsErro[] __asm__("s_095a0588");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsErro2[] __asm__("s_095a05d8");
extern const char sRulename[] __asm__("s_095a0248");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsNotA[] __asm__("s_095a0628");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsNotA2[] __asm__("s_095a0670");
extern const char sVoiceVeCd[] __asm__("s_095a02e8");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsVoic[] __asm__("s_095a06c4");
extern const char sVoiceVeTu[] __asm__("s_095a0334");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsVoic2[] __asm__("s_095a0704");
extern const char sVoiceVeAd[] __asm__("s_095a0380");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsVoic3[] __asm__("s_095a0744");
extern const char sCDiagnoseSpeechApiDeleteVoiceEnrollmentsUnkn[] __asm__("s_095a0784");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsParser[] __asm__("s_095a07c4");
extern const char sListOfPatterns[] __asm__("s_095a07fc");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsErrorR[] __asm__("s_095a0810");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsErrorR2[] __asm__("s_095a0864");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsERRORG[] __asm__("s_095a08b4");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsListOf[] __asm__("s_095a0908");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsNotAbl[] __asm__("s_095a094c");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsNotAbl2[] __asm__("s_095a0994");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsVoiceV[] __asm__("s_095a09e4");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsVoiceV2[] __asm__("s_095a0a20");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsVoiceV3[] __asm__("s_095a0a5c");
extern const char sCDiagnoseSpeechApiSyncVoiceEnrollmentsUnknow[] __asm__("s_095a0a98");

int findField(int fields, const char *name, CSssField **field) __asm__("FUN_0804a3c8");
int fieldCount(CSssField *field, int *count) __asm__("FUN_0804d27c");
int compareName(const char *a, const char *b) __asm__("FUN_0804b60c");
int findText(CSssField *event, const char *name, const char **value) __asm__("FUN_0804b874");

int CDiagnoseSpeechApi::deleteVoiceEnrollments(CSssField *event, CDiagnoseSpeechListener *listener)
{
    CHBTrace trace(&tiDeleteVoice);
    CHBString text;
    int error = 0;
    const char *rule = 0;
    CSssField *pattern = 0;
    int result = 0;
    int isAll = 0;
    if ((!event || !listener) != 0) {
        trace.error(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsPars);
        return 0;
    }
    error = findField(event->m_params, sPatternNr, &pattern);
    if (error) {
        trace.error(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsErro, error);
    } else if (!pattern || pattern->m_type != 3) {
        trace.error(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsErro2);
    } else {
        if (pattern->m_value == -1)
            isAll = 1;
        if (findText(event, sRulename, &rule)) {
            trace.error(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsNotA);
        } else if (!rule) {
            trace.error(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsNotA2);
        } else if (compareName(sVoiceVeCd, rule) == 0) {
            if (isAll)
                m_commandCount = 0;
            else if (m_commandCount)
                m_commandCount--;
            trace.info(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsVoic, m_commandCount);
            result = listener->storeCommandCount(m_commandCount);
        } else if (compareName(sVoiceVeTu, rule) == 0) {
            if (isAll)
                m_tunerCount = 0;
            else if (m_tunerCount)
                m_tunerCount--;
            trace.info(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsVoic2, m_tunerCount);
            result = listener->storeTunerCount(m_tunerCount);
        } else if (compareName(sVoiceVeAd, rule) == 0) {
            if (isAll)
                m_addressCount = 0;
            else if (m_addressCount)
                m_addressCount--;
            trace.info(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsVoic3, m_addressCount);
            result = listener->storeAddressCount(m_addressCount);
        } else {
            trace.info(sCDiagnoseSpeechApiDeleteVoiceEnrollmentsUnkn);
        }
    }
    return result;
}

int CDiagnoseSpeechApi::syncVoiceEnrollments(CSssField *event, CDiagnoseSpeechListener *listener)
{
    CHBTrace trace(&tiSyncVoice);
    CHBString text;
    int error = 0;
    const char *rule = 0;
    CSssField *patterns = 0;
    int count = 0;
    int result = 0;
    if ((!event || !listener) != 0) {
        trace.error(sCDiagnoseSpeechApiSyncVoiceEnrollmentsParser);
        return 0;
    }
    error = findField(event->m_params, sListOfPatterns, &patterns);
    if (error) {
        trace.info(sCDiagnoseSpeechApiSyncVoiceEnrollmentsErrorR, error);
    } else if (!patterns) {
        trace.error(sCDiagnoseSpeechApiSyncVoiceEnrollmentsErrorR2);
    } else if (fieldCount(patterns, &count)) {
        trace.error(sCDiagnoseSpeechApiSyncVoiceEnrollmentsERRORG);
    } else {
        trace.info(sCDiagnoseSpeechApiSyncVoiceEnrollmentsListOf, count);
        if (findText(event, sRulename, &rule)) {
            trace.error(sCDiagnoseSpeechApiSyncVoiceEnrollmentsNotAbl);
        } else if (!rule) {
            trace.error(sCDiagnoseSpeechApiSyncVoiceEnrollmentsNotAbl2);
        } else if (compareName(sVoiceVeCd, rule) == 0) {
            m_commandCount = count;
            trace.info(sCDiagnoseSpeechApiSyncVoiceEnrollmentsVoiceV, m_commandCount);
            result = listener->storeCommandCount(m_commandCount);
        } else if (compareName(sVoiceVeTu, rule) == 0) {
            m_tunerCount = count;
            trace.info(sCDiagnoseSpeechApiSyncVoiceEnrollmentsVoiceV2, m_tunerCount);
            result = listener->storeTunerCount(m_tunerCount);
        } else if (compareName(sVoiceVeAd, rule) == 0) {
            m_addressCount = count;
            trace.info(sCDiagnoseSpeechApiSyncVoiceEnrollmentsVoiceV3, m_addressCount);
            result = listener->storeAddressCount(m_addressCount);
        } else {
            trace.info(sCDiagnoseSpeechApiSyncVoiceEnrollmentsUnknow);
        }
    }
    return result;
}
