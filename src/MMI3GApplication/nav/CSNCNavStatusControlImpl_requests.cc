/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavStatusControlImpl.h"

extern const CHBTraceInfo traceStateOfOperationChange __asm__("d_09a76a3c");
extern const CHBTraceInfo traceCharacterSet __asm__("d_09a76a30");
extern const CHBTraceInfo traceMetricSystem __asm__("d_09a76a24");
extern const CHBTraceInfo traceSendLanguage __asm__("d_09a769f4");
extern const CHBTraceInfo traceTriggerCommand __asm__("d_09a76a00");
extern const CHBTraceInfo traceACLineCmd __asm__("d_09a76a0c");
extern const CHBTraceInfo traceDiskInfo __asm__("d_09a76a18");
extern const char textStateError[] __asm__("s_09415a2c");
extern const char textStateStored[] __asm__("s_09415a60");
extern const char textCharacterSetError[] __asm__("s_09415aa4");
extern const char textCharacterSetStored[] __asm__("s_09415acc");
extern const char textMetricSystemError[] __asm__("s_09415b08");
extern const char textMetricSystemStored[] __asm__("s_09415b30");
extern const char textLanguageError[] __asm__("s_09415b6c");
extern const char textFile[] __asm__("s_09415a0c");
extern const char textTriggerError[] __asm__("s_09415ee0");
extern const char textTriggerStored[] __asm__("s_09415f0c");
extern const char textACLineError[] __asm__("s_09415f48");
extern const char textACLineStored[] __asm__("s_09415f6c");
extern const char textDiskInfoError[] __asm__("s_09415fa0");
extern const char textDiskInfoStored[] __asm__("s_09415fc4");

enum {
    ACR_ACLINECMD = 2,
    ACR_NAV_STATEOFOPERATION = 4,
    ACR_NAV_CHARACTERSET = 9,
    ACR_NAV_METRICSYSTEM = 12,
    ACR_NAV_TRIGGERCOMMAND = 18,
    ACR_NAV_USERINTERFACELANGUAGE = 3013,
    ACR_NAV_DATABASELANGUAGE = 3015,
    ACR_NAV_DISKINFO = 3025
};

void CSNCNavStatusControlImpl::requestStateOfOperationChange(const CHBMessageAddress &client, const unsigned char &state)
{
    CHBTrace trace(&traceStateOfOperationChange);
    SStatusRequest message;
    int auftragsnummer = statusRingSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_NAV_STATEOFOPERATION;
    clearNavMemory(&message.m_state, 0, sizeof(message.m_state));
    message.m_state.m_state = state;
    if (statusRingSpeicher.storeData(&message, 56)) {
        trace.info(textStateError);
    } else {
        trace.info(textStateStored, auftragsnummer, ACR_NAV_STATEOFOPERATION);
        stateOfOperationChangeResult(client, state);
    }
}

void CSNCNavStatusControlImpl::requestCharacterSet(const unsigned char &characterSet)
{
    CHBTrace trace(&traceCharacterSet);
    SStatusRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_NAV_CHARACTERSET;
    message.m_value.m_value = characterSet;
    if (statusRingSpeicher.storeData(&message, 12))
        trace.info(textCharacterSetError);
    else
        trace.info(textCharacterSetStored, 0, characterSet);
}

void CSNCNavStatusControlImpl::requestMetricSystem(const unsigned char &metricSystem)
{
    CHBTrace trace(&traceMetricSystem);
    SStatusRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_NAV_METRICSYSTEM;
    message.m_value.m_value = metricSystem;
    if (statusRingSpeicher.storeData(&message, 12))
        trace.info(textMetricSystemError);
    else
        trace.info(textMetricSystemStored, 0, metricSystem);
}

void CSNCNavStatusControlImpl::sendLanguageToNavCore(SStatusRequest &message, unsigned char language, unsigned char region, unsigned short variant)
{
    CHBTrace trace(&traceSendLanguage);
    message.m_language.m_language = language;
    message.m_language.m_region = region;
    message.m_language.m_variant = variant;
    bool isFailed = true;
    if (statusRingSpeicher.isInitAndStoreIsOk(0)) {
        if (statusRingSpeicher.storeData(&message, 20))
            hbAssertFailed(372, textFile);
        else
            isFailed = false;
    }
    if (isFailed)
        trace.info(textLanguageError, message.m_auftragstyp);
}

void CSNCNavStatusControlImpl::requestDatabaseLanguage(const CNavLanguageCode &language)
{
    SStatusRequest message;
    unsigned char code = 0;
    unsigned char region = 0;
    unsigned short variant = 0;
    language.get(code, region, variant);
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_NAV_DATABASELANGUAGE;
    sendLanguageToNavCore(message, code, region, variant);
}

void CSNCNavStatusControlImpl::requestUserInterfaceLanguage(const CNavLanguageCode &language)
{
    SStatusRequest message;
    unsigned char code = 0;
    unsigned char region = 0;
    unsigned short variant = 0;
    language.get(code, region, variant);
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_NAV_USERINTERFACELANGUAGE;
    sendLanguageToNavCore(message, code, region, variant);
}

void CSNCNavStatusControlImpl::requestTriggerCommand(const CHBMessageAddress &client, const unsigned short &kind,
                                                     const unsigned short &priority, const CHBString &text)
{
    CHBTrace trace(&traceTriggerCommand);
    SStatusRequest message;
    int auftragsnummer = statusRingSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_NAV_TRIGGERCOMMAND;
    message.m_trigger.m_kind = kind;
    message.m_trigger.m_priority = priority;
    copyNavText(message.m_trigger.m_text, text, sizeof(message.m_trigger.m_text));
    if (statusRingSpeicher.storeData(&message, 272)) {
        trace.info(textTriggerError);
    } else {
        trace.info(textTriggerStored, auftragsnummer, text.c_str());
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}

void CSNCNavStatusControlImpl::requestACLineCmd(const CHBMessageAddress &client, const CHBString &command)
{
    CHBTrace trace(&traceACLineCmd);
    SStatusRequest message;
    int auftragsnummer = statusRingSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_ACLINECMD;
    copyNavText(message.m_command.m_text, command, sizeof(message.m_command.m_text));
    if (statusRingSpeicher.storeData(&message, 520)) {
        trace.info(textACLineError);
    } else {
        trace.info(textACLineStored, auftragsnummer, command.c_str());
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}

void CSNCNavStatusControlImpl::requestDiskInfo(const CHBMessageAddress &client, const unsigned char &disk)
{
    CHBTrace trace(&traceDiskInfo);
    SStatusRequest message;
    int auftragsnummer = statusRingSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_NAV_DISKINFO;
    if (statusRingSpeicher.storeData(&message, 8)) {
        trace.info(textDiskInfoError);
    } else {
        trace.info(textDiskInfoStored, auftragsnummer, disk);
        CHBMessageAddress address(client);
        address.m_instance = disk;
        SNavOrder order(auftragsnummer, address);
        m_auftragVector.append(order);
    }
}
