/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZThn100_N32CEngineeringAccessPresCtrlConfig12processEventERK32CSPHPersistenceNotificationEvent=0x0893c44c */
#include "CEngineeringAccessPresCtrlConfig.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04960");
extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04954");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d04948");
extern const char sRequestWriteStringKey[] __asm__("s_096dce34");
extern const char sRemoveWasOk[] __asm__("s_096dce74");
extern const char sRemoveWasNotOk[] __asm__("s_096dce84");
extern const char sCreateWasOk[] __asm__("s_096dce98");
extern const char sCreateWasNotOk[] __asm__("s_096dcea8");
extern const char sNotInTheSwitch[] __asm__("s_096dcebc");
extern const char sRequestReadStringKey[] __asm__("s_096dced0");
extern const char sIpDirectory[] __asm__("s_096dcf10");
extern const char sText[] __asm__("s_096dcf20");
extern const char sWith[] __asm__("s_096dcf24");
extern const char sRt[] __asm__("s_096dcf30");
extern const char sCanTOpenSource[] __asm__("s_096dcf34");
extern const char sDhcp[] __asm__("s_096dcf4c");
extern const char sCanOpenSource[] __asm__("s_096dcf54");
extern const char sLanguageHmiSystem[] __asm__("s_096dcf68");
extern const char sLanguageNaviTts[] __asm__("s_096dcf7c");
extern const char sLanguageSds[] __asm__("s_096dcf90");
extern const char sVisibleLanguages[] __asm__("s_096dcfa0");
extern const char sInvalidKey[] __asm__("s_096dcfb4");
extern const char sUpdIdResponseReadBuffer[] __asm__("s_096dcfc0");
extern const char sByte[] __asm__("s_096dcfdc");
extern const char sHmiSystem[] __asm__("s_096dcfe8");
extern const char sNaviTts[] __asm__("s_096dcff4");
extern const char sSds[] __asm__("s_096dd000");
extern const char sProcessEventUnknownSisId[] __asm__("s_096dd004");
extern const char sProcessEventUnknownNotificationId[] __asm__("s_096dd054");

extern const char *sPersistenceDir __asm__("d_09a503a8");
extern const CHBString sDhcpFile __asm__("d_09d0493c");
extern const CHBString sStaticIp __asm__("d_09d04940");
extern const CHBString sDhcpOff __asm__("d_09d04944");
int hbRemoveFile(const CHBString &name, const CHBString &dir) __asm__("FUN_09078924");
int hbCreateFile(const CHBString &name, const CHBString &dir) __asm__("FUN_090787f4");
extern "C" void *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(void *file) __asm__("FUN_0804b98c");

void CEngineeringAccessPresCtrlConfig::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0x90002:
        if (value == sDhcpOff) {
            if (hbRemoveFile(sDhcpFile, CHBString(sPersistenceDir)) == 1)
                trace.info(sRemoveWasOk);
            else
                trace.info(sRemoveWasNotOk);
        } else {
            if (hbCreateFile(sDhcpFile, CHBString(sPersistenceDir)) == 1)
                trace.info(sCreateWasOk);
            else
                trace.info(sCreateWasNotOk);
        }
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlConfig::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    switch (key) {
    case 0x90003: {
        CHBString path(sPersistenceDir);
        if (trace.isEnabled(64))
            trace.debug(sIpDirectory, path.c_str());
        if (path.at(path.length() - 1) != '/') {
            path.append(sText);
            if (trace.isEnabled(64))
                trace.debug(sWith, path.c_str());
        }
        path.append(sDhcpFile);
        void *file = fopen(path.c_str(), sRt);
        CHBString value;
        if (file == 0) {
            if (trace.isEnabled(64))
                trace.debug(sCanTOpenSource, path.c_str());
            value = sDhcp;
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCanOpenSource, path.c_str());
            value = sStaticIp;
            fclose(file);
        }
        m_listener->responseReadString(1, key, value, ENG_OK);
        break;
    }
    case 0x90004:
        trace.info(sLanguageHmiSystem);
        mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x20639);
        break;
    case 0x90005:
        trace.info(sLanguageNaviTts);
        mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x2063a);
        break;
    case 0x90006:
        trace.info(sLanguageSds);
        mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x2063b);
        break;
    case 0x90007:
        trace.info(sVisibleLanguages);
        mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x2063c);
        break;
    default: {
        CHBString value(sInvalidKey);
        m_listener->responseReadString(1, key, value, ENG_INVALID_KEY);
        break;
    }
    }
}

class CSPHPersistenceNotificationEvent : public CEngineeringNotificationEvent {
};

void CEngineeringAccessPresCtrlConfig::processEvent(const CSPHPersistenceNotificationEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event.m_id) {
    case 0x80000003: {
        trace.info(sUpdIdResponseReadBuffer);
        EngKey key = mSPHPersistenceProxyPtr->getKey();
        const CHBList<char> &data = mSPHPersistenceProxyPtr->getData();
        char text[256];
        CHBString value;
        unsigned char count = data.count();
        unsigned char i;
        for (i = 0; i < count; i++) {
            text[i] = data[i];
            trace.info(sByte, i, text[i]);
        }
        text[i] = 0;
        value = text;
        switch (key) {
        case 0x20639:
            trace.info(sHmiSystem);
            m_listener->responseReadString(1, 0x90004, value, ENG_OK);
            break;
        case 0x2063a:
            trace.info(sNaviTts);
            m_listener->responseReadString(1, 0x90005, value, ENG_OK);
            break;
        case 0x2063b:
            trace.info(sSds);
            m_listener->responseReadString(1, 0x90006, value, ENG_OK);
            break;
        case 0x2063c:
            trace.info(sVisibleLanguages);
            m_listener->responseReadString(1, 0x90007, value, ENG_OK);
            break;
        default:
            trace.warning(sProcessEventUnknownSisId, key);
            break;
        }
        break;
    }
    default:
        trace.warning(sProcessEventUnknownNotificationId);
        break;
    }
}
