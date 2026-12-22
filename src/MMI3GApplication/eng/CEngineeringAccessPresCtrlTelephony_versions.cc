/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 _ZN7CHBListI13CPhoneVersionEC1ERKS1_=0x08941fc4 _ZN7CHBListI13CPhoneVersionED1Ev=0x084a65b4 _ZThn116_N35CEngineeringAccessPresCtrlTelephony12processEventERK37CSGVersionInfoClientNotificationEvent=0x08942058 sprintf=0x0804bf58 */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04a6c");
extern const CHBTraceInfo traceProcessVersionInfoClientEvent __asm__("d_09d04a54");
extern const char sRequestWriteStringKey[] __asm__("s_096ddf00");
extern const char sActivate[] __asm__("s_096ddf44");
extern const char sR[] __asm__("s_096ddf50");
extern const char sCp[] __asm__("s_096ddf54");
extern const char sDroppedSystemcommandHopeEverythingWentFine[] __asm__("s_096ddf60");
extern const char sRequestWriteStringTargetfileDoesNotExsist[] __asm__("s_096ddf9c");
extern const char sDEactivate[] __asm__("s_096ddffc");
extern const char sRequestWriteStringCouldNotDelete[] __asm__("s_096de008");
extern const char sDeleted[] __asm__("s_096de05c");
extern const char sDoesNotExist[] __asm__("s_096de068");
extern const char sNotInTheSwitch[] __asm__("s_096de07c");
extern const char sHwVersion[] __asm__("s_096dfba4");
extern const char sSwVersion[] __asm__("s_096dfbb0");
extern const char sProcessEventNotInterestedForTelephonyTheVersionClientMVersionType[] __asm__("s_096dfbbc");
extern const char sProcessEventSomethingWrongBecauseTheStateIs[] __asm__("s_096dfc38");
extern const char sProcessEventGetAEventButWrongId[] __asm__("s_096dfca0");

struct FILE;

extern "C" FILE *fopen(const char *path, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(FILE *file) __asm__("FUN_0804b98c");
extern "C" int sprintf(char *text, const char *format, ...) __asm__("FUN_0804bf58");
extern "C" int system(const char *command) __asm__("FUN_085d08d4");
extern "C" int remove(const char *path) __asm__("FUN_08049c04");

extern const char *traceTemplateFile __asm__("d_09a503e0");
extern const char *traceTargetFile __asm__("d_09a503e4");

class CSGVersionInfoClientNotificationEvent : public CEngineeringNotificationEvent {
};

void CEngineeringAccessPresCtrlTelephony::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0x60010: {
        trace.info(sActivate);
        FILE *file = fopen(traceTemplateFile, sR);
        if (file) {
            fclose(file);
            char command[256];
            sprintf(command, sCp, traceTemplateFile, traceTargetFile);
            system(command);
            trace.info(sDroppedSystemcommandHopeEverythingWentFine, command);
            m_listener->responseWriteString(1, key, 0);
        } else {
            trace.warning(sRequestWriteStringTargetfileDoesNotExsist, traceTemplateFile);
            m_listener->responseWriteString(1, key, 4);
        }
        break;
    }
    case 0x60011: {
        trace.info(sDEactivate);
        FILE *file = fopen(traceTargetFile, sR);
        if (file) {
            fclose(file);
            if (remove(traceTargetFile) != 0) {
                trace.error(sRequestWriteStringCouldNotDelete, traceTargetFile);
                m_listener->responseWriteString(1, key, 4);
            } else {
                trace.info(sDeleted, traceTargetFile);
                m_listener->responseWriteString(1, key, 0);
            }
        } else {
            trace.info(sDoesNotExist, traceTargetFile);
            m_listener->responseWriteString(1, key, 0);
        }
        break;
    }
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlTelephony::processEvent(const CSGVersionInfoClientNotificationEvent &event)
{
    CHBTrace trace(&traceProcessVersionInfoClientEvent);
    switch (event.m_id) {
    case 0x80000000: {
        int state;
        CHBList<CPhoneVersion> versions(mSGVersionInfoClientProxyPtr->getPhoneVersions(state));
        CHBList<char> buffer;
        if (state == 2) {
            CHBString text;
            unsigned char count = versions.count();
            for (unsigned char i = 0; i < count; ++i) {
                const CPhoneVersion &phone = versions[i];
                switch ((signed char)phone.m_type) {
                case 0:
                    hbBufferAppend(&buffer, phone.m_name);
                    hbBufferAppend(&buffer, phone.m_version);
                    hbBufferAppend(&buffer, sHwVersion);
                    break;
                case 1:
                    hbBufferAppend(&buffer, phone.m_name);
                    hbBufferAppend(&buffer, phone.m_version);
                    hbBufferAppend(&buffer, sSwVersion);
                    break;
                default:
                    trace.warning(sProcessEventNotInterestedForTelephonyTheVersionClientMVersionType, phone.m_type);
                    break;
                }
            }
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, 0x60020, buffer, 0);
        } else {
            trace.warning(sProcessEventSomethingWrongBecauseTheStateIs);
            m_listener->responseReadBuffer(1, 0x60020, buffer, 4);
        }
        break;
    }
    default:
        trace.warning(sProcessEventGetAEventButWrongId, event.m_id);
        break;
    }
}
