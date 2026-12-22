/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextD1Ev=0x081b086c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11SNavVersionC1Ev=0x081cbe84 _ZN11SNavVersionD1Ev=0x081cbef0 */
#include "CSNCNavStatusControlImpl.h"

extern const CHBTraceInfo traceStateOfOperation __asm__("d_09a769e8");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76a48");
extern const char textNavcoreOkResult[] __asm__("s_09415c40");
extern const char textDebugResult[] __asm__("s_09415c64");
extern const char textCharacterSetResult[] __asm__("s_09415c84");
extern const char textMetricSystemResult[] __asm__("s_09415cac");
extern const char textUserInterfaceLanguageResult[] __asm__("s_09415cd4");
extern const char textDatabaseLanguageResult[] __asm__("s_09415d04");
extern const char textDatabaseAvailableLanguagesResult[] __asm__("s_09415d30");
extern const char textUserInterfaceAvailableLanguagesResult[] __asm__("s_09415d64");
extern const char textStateOfOperationResult[] __asm__("s_09415d9c");
extern const char textDiskInfoResult[] __asm__("s_09415dc8");
extern const char textDiskStatusResult[] __asm__("s_09415dec");
extern const char textTriggerCommandResult[] __asm__("s_09415e10");
extern const char textUpdateStartResult[] __asm__("s_09415e38");
extern const char textUnknown[] __asm__("s_09415e8c");
extern const char textUnknownState[] __asm__("s_09415bbc");
extern const char textFile[] __asm__("s_09415a0c");
extern const char textEmpty[] __asm__("s_09415c0c");

enum {
    ACR_IS_NAVCORE_OK_RESULT = 1,
    ACR_IS_DEBUG_RESULT = 3,
    ACR_NAV_STATEOFOPERATION_RESULT = 5,
    ACR_NAV_DISKSTATUS_RESULT = 7,
    ACR_NAV_CHARACTERSET_RESULT = 10,
    ACR_NAV_METRICSYSTEM_RESULT = 13,
    ACR_NAV_UPDATESTART_RESULT = 15,
    ACR_NAV_TRIGGERCOMMAND_RESULT = 19,
    ACR_NAV_USERINTERFACEAVAILABLELANGUAGES_RESULT = 3010,
    ACR_NAV_DATABASEAVAILABLELANGUAGES_RESULT = 3012,
    ACR_NAV_USERINTERFACELANGUAGE_RESULT = 3014,
    ACR_NAV_DATABASELANGUAGE_RESULT = 3016,
    ACR_NAV_DISKINFO_RESULT = 3026
};

enum {
    MAX_BYTE = 255,
    MAX_DISK_DATA = 1024,
    NO_ADDRESS = 32767,
    STATE_NORMAL = 2,
    CHARACTER_SET_UTF8 = 2
};

enum {
    DISK_PRESENT = 1,
    DISK_VALID = 2,
    DISK_UPDATE = 128
};

void CSNCNavStatusControlImpl::readStateOfOperation(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceStateOfOperation);
    const SStatusResult *result = (const SStatusResult *)message;
    if (result->m_value <= MAX_BYTE) {
        SNavVersion version;
        unsigned char state = result->m_value;
        m_errorCount = 0;
        setStateOfOperation(state);
        if (state == STATE_NORMAL) {
            version.m_major = 128;
            version.m_minor = 128;
            version.m_patch = 128;
            version.m_build = 128;
        }
        setVersion(version);
    } else {
        trace.info(textUnknownState);
    }
}

void CSNCNavStatusControlImpl::readDiskStatus(const SNavCoreMessage *message)
{
    const SStatusResult *result = (const SStatusResult *)message;
    unsigned value = result->m_value;
    unsigned status = 0;
    if ((value >> 7) & 1) {
        status |= DISK_UPDATE;
        value &= ~DISK_UPDATE;
    }
    if ((value >> 1) & 1) {
        status |= DISK_VALID;
        value &= ~DISK_VALID;
    }
    if (value & 1) {
        status |= DISK_PRESENT;
        value &= ~DISK_PRESENT;
    }
    setDiskStatus(status | value);
    setDiskKind(result->m_second);
}

void CSNCNavStatusControlImpl::readCharacterSet(const SNavCoreMessage *message)
{
    unsigned char characterSet = ((const SStatusResult *)message)->m_value;
    if (characterSet == CHARACTER_SET_UTF8)
        setNavTextEncoding(2);
    else
        setNavTextEncoding(1);
    characterSetResult(characterSet);
}

void CSNCNavStatusControlImpl::readDiskInfo(const SNavCoreMessage *message)
{
    CHBMessageAddress everyone;
    CHBMessageAddress client;
    if (message->m_auftragsnummer > 0)
        m_auftragVector.take(client, message->m_auftragsnummer);
    const SStatusDiskList *disks = &((const SStatusDiskResult *)message)->m_disks;
    int count = disks->m_count;
    if ((unsigned)count > MAX_BYTE) {
        if (count < 0)
            hbAssertFailed(576, textFile);
        if (count > MAX_BYTE)
            hbAssertFailed(577, textFile);
        return;
    }
    CNavDataBuffer data(MAX_DISK_DATA);
    unsigned char wanted = 0;
    if (client.m_address != NO_ADDRESS) {
        wanted = client.m_instance;
        client.m_instance = -1;
    }
    int isFound = 0;
    const SStatusDiskEntry *entry = disks->first();
    for (int i = 0; i < count; ++i, entry = entry->next()) {
        unsigned char disk = entry->m_id;
        CNavText name(entry->m_name);
        data.reset(0);
        data.writeText(name);
        diskInfoResult(everyone, disk, data);
        if (wanted) {
            diskInfoResult(client, disk, data);
            isFound = 1;
        }
    }
    if (!isFound) {
        if (wanted) {
            CHBString name(textEmpty);
            data.reset(0);
            data.writeText(name);
            diskInfoResult(client, wanted, data);
        }
    }
}

void CSNCNavStatusControlImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = statusRingSpeicher.peekData(&size, 0);
    if (statusRingSpeicher.isReadOk() && message) {
        switch (message->m_auftragstyp) {
        case ACR_IS_NAVCORE_OK_RESULT:
            trace.info(textNavcoreOkResult);
            break;
        case ACR_IS_DEBUG_RESULT:
            trace.info(textDebugResult);
            readDebug(message);
            break;
        case ACR_NAV_CHARACTERSET_RESULT:
            trace.info(textCharacterSetResult);
            readCharacterSet(message);
            break;
        case ACR_NAV_METRICSYSTEM_RESULT:
            trace.info(textMetricSystemResult);
            readMetricSystem(message);
            break;
        case ACR_NAV_USERINTERFACELANGUAGE_RESULT:
            trace.info(textUserInterfaceLanguageResult);
            readUserInterfaceLanguage(message);
            break;
        case ACR_NAV_DATABASELANGUAGE_RESULT:
            trace.info(textDatabaseLanguageResult);
            readDatabaseLanguage(message);
            break;
        case ACR_NAV_DATABASEAVAILABLELANGUAGES_RESULT:
            trace.info(textDatabaseAvailableLanguagesResult);
            readDatabaseAvailableLanguages(message);
            break;
        case ACR_NAV_USERINTERFACEAVAILABLELANGUAGES_RESULT:
            trace.info(textUserInterfaceAvailableLanguagesResult);
            readUserInterfaceAvailableLanguages(message);
            break;
        case ACR_NAV_STATEOFOPERATION_RESULT:
            trace.info(textStateOfOperationResult);
            readStateOfOperation(message);
            break;
        case ACR_NAV_DISKINFO_RESULT:
            trace.info(textDiskInfoResult);
            readDiskInfo(message);
            break;
        case ACR_NAV_DISKSTATUS_RESULT:
            trace.info(textDiskStatusResult);
            readDiskStatus(message);
            break;
        case ACR_NAV_TRIGGERCOMMAND_RESULT:
            trace.info(textTriggerCommandResult);
            readTriggerCommand(message);
            break;
        case ACR_NAV_UPDATESTART_RESULT:
            trace.info(textUpdateStartResult);
            break;
        default:
            trace.info(textUnknown, message->m_auftragstyp, message->m_auftragsnummer);
            break;
        }
    }
}
