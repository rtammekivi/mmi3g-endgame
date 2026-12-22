/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN13CSwdlByteListD1Ev=0x0808588c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN17CSwdlFileLineListC1Eii=0x0860f394 _ZN17CSwdlFileLineListD1Ev=0x0860caa4 _ZN16CSWDLDevCtrlBaseD2Ev=0x080753b4 _ZN17CSwdlUnsignedListC1Ev=0x08099b5c _ZN17CSwdlUnsignedListD1Ev=0x080728e0 _ZN13CSwdlByteListC1ERKS_=0x08085a24 _ZN17CSwdlLogChecksumsD1Ev=0x0860c7a4 _ZTV19CSWDLDevCtrlLogging=0x095a84a8 _ZN19CSWDLDevCtrlLoggingD1Ev=0x08621f7c _ZN19CSWDLDevCtrlLoggingD0Ev=0x08621ee4 _ZThn20_N19CSWDLDevCtrlLoggingD1Ev=0x08621f70 _ZThn20_N19CSWDLDevCtrlLoggingD0Ev=0x08621ed8 _ZN19CSPHSwdlLoggingStubD2Ev=0x08631888 _ZN19CSWDLDevCtrlLogging17requestGetEntriesEv=0x08622ce0 _ZThn20_N19CSWDLDevCtrlLogging17requestGetEntriesEv=0x08622cd4 _ZN19CSWDLDevCtrlLogging18requestSelectEntryERK9CHBString=0x08622094 _ZThn20_N19CSWDLDevCtrlLogging18requestSelectEntryERK9CHBString=0x08622088 _ZN19CSWDLDevCtrlLogging20requestSelectSessionERKt=0x08621bb0 _ZThn20_N19CSWDLDevCtrlLogging20requestSelectSessionERKt=0x08621ba4 _ZN19CSWDLDevCtrlLogging21requestGetGeneralInfoEv=0x08622340 _ZThn20_N19CSWDLDevCtrlLogging21requestGetGeneralInfoEv=0x08622334 _ZN19CSWDLDevCtrlLogging17requestGetDevicesEv=0x08622824 _ZThn20_N19CSWDLDevCtrlLogging17requestGetDevicesEv=0x08622818 _ZN19CSWDLDevCtrlLogging20requestGetDeviceInfoERKt=0x08621c5c _ZThn20_N19CSWDLDevCtrlLogging20requestGetDeviceInfoERKt=0x08621c50 _ZN16CASWDLLogDevicesC1Ev=0x0868cc24 __sdivsi3_i4=0x08048e3c */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlLogging.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiGetGeneralInfo __asm__("d_09ce31b0");

extern const char sHBpersistenceSWDLLogService[] __asm__("s_095a856c");
extern const char sHBpersistenceSWDLLogUser[] __asm__("s_095a858c");
extern const char sDIR[] __asm__("s_095a8538");
extern const char sText0[] __asm__("s_095a8568");
extern const char sUser[] __asm__("s_095a8540");
extern const char sLogGetGeneralInfoFailed[] __asm__("s_095a8548");
extern const char sCSWDLDevCtrlLoggingCpp[] __asm__("s_095a8520");
extern const char sUnsigned[] __asm__("s_095a853c");

enum {
    FIRST_INTERNAL_ERROR = 340,
    LAST_INTERNAL_ERROR = 351,
};

extern "C" int sscanf(const char *s, const char *format, ...);
void *operator new(unsigned) throw();

void CSWDLDevCtrlLogging::requestGetEntries()
{
    acceptGetEntries();
    CSwdlStringList names;
    CSwdlUnsignedList types;
    m_servicePaths.clear();
    m_userPaths.clear();
    m_serviceNames.clear();
    m_userNames.clear();
    CSwdlFileLineList entries(10, 5);
    findEntries(entries, 1);
    readEntries(entries, names, types, 1);
    entries.clear();
    findEntries(entries, 0);
    readEntries(entries, names, types, 0);
    responseGetEntries(names, types);
}

void CSWDLDevCtrlLogging::findEntries(CSwdlFileLineList &entries, int service)
{
    CSwdlString path(service ? sHBpersistenceSWDLLogService : sHBpersistenceSWDLLogUser);
    entries.clear();
    int &start = service ? m_serviceStart : m_userStart;
    start = 1;
    int &count = service ? m_serviceCount : m_userCount;
    count = 0;
    CSwdlInputFile directory;
    directory.openDirectory(path);
    CSwdlString name;
    CSwdlString type;
    while (directory.readDirectory(name, type)) {
        if (type == sDIR) {
            entries.append(name);
            count++;
        }
    }
    CSwdlString number;
    for (int next = 1; next <= entries.count() + 1; next++) {
        int found = 0;
        for (int i = 0; i < entries.count(); i++) {
            number = CSwdlString(sText0);
            number.append(next);
            if (entries.at(i).compare(number, 1) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            start = next + 1;
            if (start > entries.count() + 1)
                start = 1;
            break;
        }
    }
}

void CSWDLDevCtrlLogging::requestGetDevices()
{
    acceptGetDevices();
    CSwdlUnsignedList errors;
    CSwdlStringList names;
    m_devices = new CASWDLLogDevices;
    m_devices->load();
    unsigned count = m_devices->count();
    for (unsigned char i = 0; i < count; i++) {
        names.append(m_devices->name(i).c_str());
        errors.append(errorNumber(m_devices->error(i)));
    }
    responseGetDevices(errors, names);
}

void CSWDLDevCtrlLogging::readEntries(CSwdlFileLineList &entries, CSwdlStringList &names, CSwdlUnsignedList &types,
                                      int service)
{
    CSwdlStringList &paths = service ? m_servicePaths : m_userPaths;
    CSwdlStringList &entryNames = service ? m_serviceNames : m_userNames;
    int next = service ? m_serviceStart : m_userStart;
    CSwdlString number;
    for (int i = 0; i < entries.count(); i++, next++) {
        if (next > entries.count() + 1)
            next = 1;
        number = CSwdlString(sText0);
        number.append(next);
        CSwdlString name;
        int type = 255;
        CSwdlString date;
        CASWDownloadCtrlDataContainer::instance()->readLogInfo(number, name, type, date, service);
        if (!service)
            name = name.mid(0, name.length() - date.length()) + CSwdlString(sUser) + date;
        entryNames.append(name.string());
        paths.append(date.string());
        names.append(name.string());
        types.append(entryType(type));
    }
}

void CSWDLDevCtrlLogging::requestGetGeneralInfo()
{
    CHBTrace trace(&tiGetGeneralInfo);
    acceptGetGeneralInfo();
    CSwdlString path = CASWDownloadCtrlDataContainer::instance()->logFile();
    CASWDLLogFile *file = CASWDLLogFile::open(path);
    if (file) {
        file->read();
        int version = file->version();
        CHBString startTime = file->startTime().string();
        CHBString endTime = file->endTime().string();
        int result = file->result();
        CHBString medium = file->medium().string();
        int source = file->source();
        CSwdlByteList checksumBytes = file->metaInfoChecksum().bytes();
        CSwdlByteList signatureBytes = file->signature().bytes();
        int devices = file->deviceCount();
        CSwdlUnsignedList signature;
        convertChecksum(signatureBytes, signature);
        CSwdlUnsignedList checksum;
        convertChecksum(checksumBytes, checksum);
        responseGetGeneralInfo(version, startTime, endTime, result, medium, source, signature, devices, m_session,
                               checksum);
        delete file;
    } else {
        trace.error(sLogGetGeneralInfoFailed, path.c_str());
        responseError(3);
    }
}

void CSWDLDevCtrlLogging::convertChecksum(const CSwdlByteList &bytes, CSwdlUnsignedList &words)
{
    if (bytes.count() != 128)
        hbAssert(409, sCSWDLDevCtrlLoggingCpp);
    for (int i = 0; i < bytes.count(); i += 4)
        words.append(bytes[i] << 24 | bytes[i + 1] << 16 | bytes[i + 2] << 8 | bytes[i + 3]);
}

void CSWDLDevCtrlLogging::requestSelectEntry(const CHBString &name)
{
    acceptSelectEntry(name);
    int user = name.find(sUser) != name.end();
    CSwdlStringList &names = user ? m_userNames : m_serviceNames;
    int index = names.indexOf(name);
    if (index == -1) {
        for (int i = 0; i < names.count(); i++) {
            CSwdlString entry(names[i]);
            if (entry.startsWith(CSwdlString(name))) {
                index = i;
                break;
            }
        }
    }
    if (index == -1) {
        responseError(0);
        return;
    }
    int start = user ? m_userStart : m_serviceStart;
    int count = user ? m_userCount : m_serviceCount;
    CSwdlStringList &paths = user ? m_userPaths : m_servicePaths;
    int position = start + index;
    if (position > count + 1)
        position %= count + 1;
    CSwdlString number;
    number.append(position);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    container->selectLog(number, user);
    container->setLogEntry(0);
    container->setLogPath(CSwdlString(paths[index]));
    countSessions();
    responseSelectEntry(m_sessions);
}

CSWDLDevCtrlLogging::~CSWDLDevCtrlLogging()
{
    if (m_devices) {
        delete m_devices;
        m_devices = 0;
    }
}

void CSWDLDevCtrlLogging::countSessions()
{
    m_sessions = 0;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlInputFile directory;
    directory.openDirectory(container->logPath());
    CSwdlString name;
    CSwdlString type;
    while (directory.readDirectory(name, type)) {
        if (type == sDIR) {
            unsigned session = 0;
            if (sscanf(name.c_str(), sUnsigned, &session) == 1) {
                CSwdlString number;
                number.append(session);
                if (number == name)
                    m_sessions++;
            }
        }
    }
}

int CSWDLDevCtrlLogging::entryType(int type)
{
    if (type == 0)
        return 1;
    if (type == 1)
        return 2;
    if (type == 2)
        return 3;
    if (type == 3)
        return 4;
    if (type == 4)
        return 5;
    if (type == 255)
        return 0;
    hbAssert(438, sCSWDLDevCtrlLoggingCpp);
    return 0;
}

void CSWDLDevCtrlLogging::requestGetDeviceInfo(const unsigned short &device)
{
    acceptGetDeviceInfo(device);
    CSwdlString name = m_devices->name(device);
    CSwdlString oldVersion = m_devices->oldVersion(device);
    CSwdlString newVersion = m_devices->newVersion(device);
    unsigned char state = m_devices->state(device);
    unsigned error = m_devices->error(device);
    responseGetDeviceInfo(error, name.string(), oldVersion.string(), newVersion.string(), state, error);
}

int CSWDLDevCtrlLogging::errorNumber(int error)
{
    if (error < 128)
        hbAssert(444, sCSWDLDevCtrlLoggingCpp);
    if ((unsigned)(error - FIRST_INTERNAL_ERROR) <= 0x7fffffff - FIRST_INTERNAL_ERROR) {
        if (error > LAST_INTERNAL_ERROR)
            hbAssert(454, sCSWDLDevCtrlLoggingCpp);
        return 0xffff;
    }
    return error;
}

void CSWDLDevCtrlLogging::requestSelectSession(const unsigned short &session)
{
    acceptSelectSession(session);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    m_session = session;
    container->setLogEntry(m_session);
}
