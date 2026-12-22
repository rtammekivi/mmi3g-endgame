/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringD1Ev=0x08609ae0 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZN26CASWDLLoggingDataContainerD2Ev=0x08688538 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN18CSWUnusualEventPtrD1Ev=0x086881dc _ZN18CSWUnusualEventPtrC1EP15CSWUnusualEvent=0x086878f4 _ZN15CSWUnusualEventC1Ev=0x086a908c _ZN15CSWUnusualEventC1ERKS_=0x086a90c4 _ZN27CASWDLLogUnusualEventWriterC1Ev=0x0868ca20 _ZN19CSWUnusualEventListD1Ev=0x08688370 _ZN14CSWLoggingBaseD2Ev=0x0868825c _ZTV26CASWDLLoggingDataContainer=0x095bda50 _ZN26CASWDLLoggingDataContainerD1Ev=0x08688468 _ZN26CASWDLLoggingDataContainerD0Ev=0x08688390 */
#include "CASWDLLoggingDataContainer.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CSWFile.h"
#include "CSWLock.h"

class CASWDLLogDirInfoReader : public CSWObject {
public:
    virtual CSWString date(const CSWString &path);
    virtual CSWString name(const CSWString &path);
};

class CASWDLLogPostConditionReader : public CSWObject {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int state(const CSWString &directory);
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int findText(const CSWString &text, const CSWString &part, int start) __asm__("FUN_086e37c4");
int compareText(const CSWString &left, const CSWString &right, int mode) __asm__("FUN_086e36d8");
CSWString middle(const CSWString &text, int start, int end) __asm__("FUN_08609bb0");
CSWString trimmed(const CSWString &text) __asm__("FUN_08609e5c");
CSWString &appendNumber(const CSWString &text, unsigned number) __asm__("FUN_086e3a00");
void normalizePath(CSWString &path) __asm__("FUN_08686554");
bool operator==(const CSWString &left, const CSWString &right) __asm__("FUN_08609cf4");
CSWEventMessage *createEventMessage() __asm__("FUN_08688e08");
CASWDLLogDirInfoReader *createDirInfoReader(const CSWString &path) __asm__("FUN_0868cfa0");
CASWDLLogPostConditionReader *createPostConditionReader(const CSWString &path) __asm__("FUN_0868d1f0");

extern const char s_slash[] __asm__("s_095bdab0");
extern const char s_postMiss[] __asm__("s_095bdac8");
extern const char s_postSwdl[] __asm__("s_095bdad4");
extern const char s_packed[] __asm__("s_095bdabc");
extern const char s_common[] __asm__("s_095bdae8");
extern const char s_maxDirectories[] __asm__("s_095bdaf4");
extern const char s_decimal[] __asm__("s_095bdb14");
extern const char s_false[] __asm__("s_095bdb18");
extern const char s_enableLogging[] __asm__("s_095bdb20");
extern const char s_eventFile[] __asm__("s_095bdb70");
extern const char s_comma[] __asm__("s_095bdb94");
extern const char s_userDirectory[] __asm__("s_095bdb98");
extern const char s_serviceDirectory[] __asm__("s_095bdbb8");
extern const char s_user[] __asm__("s_095bdbd8");
extern const char s_service[] __asm__("s_095bdbe4");
extern const char s_empty[] __asm__("d_095bdbe0");
extern const char s_dirInfo[] __asm__("s_095bdb50");
extern const char s_file[] __asm__("s_095bdb30");

CASWDLLoggingDataContainer::~CASWDLLoggingDataContainer()
{
    if (m_unusualWriter) {
        delete m_unusualWriter;
        m_unusualWriter = 0;
    }
    if (m_missingWriter) {
        delete m_missingWriter;
        m_missingWriter = 0;
    }
    if (m_144) {
        delete m_144;
        m_144 = 0;
    }
    if (m_148) {
        delete m_148;
        m_148 = 0;
    }
    if (m_152) {
        delete m_152;
        m_152 = 0;
    }
    closeFiles();
}

CSWString CASWDLLoggingDataContainer::missingFile(const CSWString &directory)
{
    CSWLock lock(m_section);
    if (!m_number)
        return (directory.empty() ? m_directory : directory) + CSWString(s_slash) + CSWString(s_postMiss);
    return (((directory.empty() ? m_directory : directory) + CSWString(s_slash) << m_number) += CSWString(s_slash))
        += CSWString(s_postMiss);
}

bool CASWDLLoggingDataContainer::hasMissingFile(const CSWString &directory)
{
    CSWLock lock(m_section);
    CSWFileReader reader;
    return reader.exists(missingFile(directory) + CSWString(s_packed), 0);
}

CSWString CASWDLLoggingDataContainer::postFile(const CSWString &directory)
{
    CSWLock lock(m_section);
    if (!m_number)
        return (directory.empty() ? m_directory : directory) + CSWString(s_slash) + CSWString(s_postSwdl);
    return (((directory.empty() ? m_directory : directory) + CSWString(s_slash) << m_number) += CSWString(s_slash))
        += CSWString(s_postSwdl);
}

bool CASWDLLoggingDataContainer::hasPostFile(const CSWString &directory)
{
    CSWLock lock(m_section);
    CSWFileReader reader;
    return reader.exists(postFile(directory) + CSWString(s_packed), 0);
}

signed char CASWDLLoggingDataContainer::maxDirectories()
{
    CSWLock lock(m_section);
    CSWString text = swdlContainer()->iniFile()->value(CSWString(s_common), CSWString(s_maxDirectories));
    if (text.length()) {
        int number = 0;
        scanText(text.c_str(), s_decimal, &number);
        return number;
    }
    return 20;
}

bool CASWDLLoggingDataContainer::isDirectoryAllowed(const CSWString &number)
{
    CSWLock lock(m_section);
    int value = 0;
    scanText(number.c_str(), s_decimal, &value);
    return maxDirectories() + 1 >= value;
}

bool CASWDLLoggingDataContainer::isLoggingEnabled()
{
    CSWLock lock(m_section);
    CSWString disabled(s_false);
    CSWString value = swdlContainer()->iniFile()->value(CSWString(s_common), CSWString(s_enableLogging));
    return compareText(disabled, value, 1) != 0;
}

void CASWDLLoggingDataContainer::updateTrainName()
{
    CSWLock lock(m_section);
    m_trainName = swdlContainer()->trainName();
}

void CASWDLLoggingDataContainer::removeEventFile()
{
    CSWFileReader reader;
    if (reader.exists(CSWString(s_eventFile), 0)) {
        CSWFileWriter writer;
        writer.remove(CSWString(s_eventFile));
    }
}

void CASWDLLoggingDataContainer::fillModule(CSWUnusualEvent &event, const CSWString &name)
{
    CSWLock lock(m_section);
    CSWController *controller = swdlContainer()->controller();
    CSWString module(name);
    int position = findText(name, CSWString(s_comma), 0);
    if (position != -1) {
        module = middle(name, 0, position - 1);
        module = trimmed(module);
    }
    int index = controller->findModule(module);
    event.setVersion(controller->moduleVersion(index));
    event.setState(controller->moduleState(index));
}

CSWString CASWDLLoggingDataContainer::logDirectory(const CSWString &user)
{
    if (user.empty())
        return CSWString(swdlContainer()->isUserUpdate() ? s_userDirectory : s_serviceDirectory);
    return CSWString(user == s_user ? s_userDirectory : s_serviceDirectory);
}

void CASWDLLoggingDataContainer::createLogDirectory()
{
    CSWLock lock(m_section);
    CSWFileWriter writer;
    writer.makeDirectory(logDirectory(CSWString(s_empty)));
}

void CASWDLLoggingDataContainer::removeLogDirectory(int number)
{
    CSWLock lock(m_section);
    CSWString path = logDirectory(CSWString(s_empty)) + CSWString(s_slash);
    path << number;
    CSWFileWriter writer;
    writer.removeDirectory(path);
}

void CASWDLLoggingDataContainer::readDirectoryInfo(const CSWString &directory, CSWString &date, int *state,
                                                   CSWString &name, int service)
{
    CSWLock lock(m_section);
    CSWString kind(service ? s_service : s_user);
    CSWString path = logDirectory(kind) + CSWString(s_slash) + directory + CSWString(s_slash) + CSWString(s_dirInfo);
    CASWDLLogDirInfoReader *info = createDirInfoReader(path);
    if (info) {
        date = info->date(path);
        name = info->name(path);
        delete info;
    }
    path = logDirectory(kind) + CSWString(s_slash) + directory + CSWString(s_slash) + CSWString(s_postSwdl);
    CASWDLLogPostConditionReader *reader = createPostConditionReader(path);
    if (reader) {
        *state = reader->state(logDirectory(kind) + CSWString(s_slash) + directory);
        delete reader;
    } else {
        *state = 2;
    }
}

void CASWDLLoggingDataContainer::setDirectory(const CSWString &number, bool user)
{
    CSWLock lock(m_section);
    CSWString path = logDirectory(CSWString(user ? s_user : s_service)) + CSWString(s_slash);
    normalizePath(path);
    CSWString name(number);
    normalizePath(name);
    m_directory = path + name;
    normalizePath(m_directory);
}

void CASWDLLoggingDataContainer::setBlock(int device, int number, int written)
{
    m_device = device;
    m_block = number;
    m_written = written;
    if (device) {
        if (!written) {
            if (m_blockDirectory.empty())
                hbAssertFailed(1118, s_file);
            CSWFileWriter writer;
            writer.makeDirectory(appendNumber(m_blockDirectory + CSWString(s_slash), m_block));
        }
    }
}

bool CASWDLLoggingDataContainer::isEventKnown(const CSWUnusualEvent &event)
{
    CSWLock lock(m_section);
    int i;
    for (i = 0; i < m_events.count(); i++) {
        if (m_events.at(i).isValid() && m_events.at(i)->m_code == event.m_code
            && m_events.at(i)->m_version == event.m_version && m_events.at(i)->m_device == event.m_device)
            break;
    }
    return i < m_events.count();
}

void CASWDLLoggingDataContainer::writeEvents()
{
    if (m_events.count() > 0) {
        CSWFileWriter writer;
        bool failed = !writer.open(CSWString(s_eventFile), 0) || !writer.write((unsigned char)0);
        if (!failed) {
            for (int i = 0; i < m_events.count(); i++) {
                CSWUnusualEventPtr &event = m_events.at(i);
                if (event.isValid() && !event->write(writer))
                    break;
            }
        }
    }
}

void CASWDLLoggingDataContainer::writeUnusualEvents()
{
    CSWLock lock(m_section);
    if (isLoggingEnabled()) {
        if (!m_unusualWriter) {
            m_unusualWriter = new CASWDLLogUnusualEventWriter;
            if (!m_unusualWriter)
                hbAssertFailed(1137, s_file);
        }
        m_unusualWriter->write();
    }
    clearEvents();
}

void CASWDLLoggingDataContainer::reportEvent(const CSWString &name, int code, const CSWString &device,
                                             signed char state)
{
    CSWLock lock(m_section);
    if (isLoggingEnabled() && swdlContainer()) {
        CSWEventMessage *message = createEventMessage();
        if (message) {
            CSWUnusualEvent &event = message->m_event;
            message->m_event.m_device = name;
            if (device.empty() && state == -1) {
                fillModule(event, name);
            } else {
                message->m_event.m_version = device;
                message->m_event.m_state = state;
            }
            event.m_code = code;
            message->send();
        }
    }
}

void CASWDLLoggingDataContainer::reportModule(const CSWString &name, int code, const CSWString &device,
                                              signed char state)
{
    reportEvent(name, code, device, state);
}

void CASWDLLoggingDataContainer::readEvents()
{
    m_events.removeAll();
    CSWFileReader reader;
    int missing = reader.exists(CSWString(s_eventFile), 0) ^ 1;
    if (missing)
        return;
    bool failed = !reader.open(CSWString(s_eventFile), 0, true) ? (hbAssertFailed(928, s_file), true) : false;
    if (failed)
        return;
    unsigned char version = 0;
    if (!reader.read(version))
        return;
    if (version) {
        hbAssertFailed(943, s_file);
    } else {
        while (!reader.isEnd()) {
            CSWUnusualEventPtr event(new CSWUnusualEvent);
            if (!event->read(reader))
                break;
            m_events.append(event);
        }
    }
}

void CASWDLLoggingDataContainer::addEvent(const CSWEventMessage &message)
{
    CSWLock lock(m_section);
    if (isLoggingEnabled() && m_events.count() <= 199) {
        const CSWUnusualEvent &event = message.m_event;
        if (event.m_code == 0xfedc) {
            writeUnusualEvents();
        } else if (!isEventStored(event)) {
            CSWUnusualEventPtr copy(new CSWUnusualEvent(event));
            m_events.append(copy);
        }
    }
}
