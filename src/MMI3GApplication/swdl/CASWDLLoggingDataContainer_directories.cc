/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringD1Ev=0x08609ae0 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _Znwj=0x0807e738 _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN13CSWDeviceListD1Ev=0x0860caa4 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN28CASWDLLogPostMissingWriterC1Ev=0x08698c14 _ZN26CASWDLLogPostMissingWriterC1Ev=0x08698c14 */
#include "CASWDLLoggingDataContainer.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"
#include "CSWLock.h"

class CSWModeMessage {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();

    char m_4[20];
    int m_mode;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int compareText(const CSWString &left, const CSWString &right, int mode) __asm__("FUN_086e36d8");
CSWModeMessage *createModeMessage() __asm__("FUN_0868a1b4");

extern const char s_empty[] __asm__("d_095bdbe0");
extern const char s_dir[] __asm__("s_095bdbec");
extern const char s_slash[] __asm__("s_095bdab0");
extern const char s_common[] __asm__("s_095bdae8");
extern const char s_release[] __asm__("s_095bdbf0");
extern const char s_unknown[] __asm__("s_095bdbf8");
extern const char s_file[] __asm__("s_095bdb30");

CSWString CASWDLLoggingDataContainer::findDirectory(int store)
{
    CSWLock lock(m_section);
    CSWString directory;
    CSWFileWriter writer;
    CSWFileReader reader;
    reader.openDirectory(logDirectory(CSWString(s_empty)));
    CSWDeviceList directories(maxDirectories(), 1);
    CSWString name;
    CSWString type;
    while (reader.next(name, type)) {
        if (type == s_dir)
            directories.append(name);
    }
    if (!directories.count())
        return CSWString(s_empty);
    CSWString number;
    for (short i = 1; i <= directories.count() + 1; i++) {
        number = CSWString(s_empty);
        number << i;
        bool found = false;
        for (int j = 0; j < directories.count(); j++) {
            if (!compareText(directories.item(j), number, 1)) {
                found = true;
                break;
            }
        }
        if (!found) {
            if (i == 1)
                i = directories.count() + 1;
            else
                i--;
            directory = logDirectory(CSWString(s_empty)) + CSWString(s_slash);
            directory << i;
            break;
        }
    }
    if (store && !directory.empty())
        m_blockDirectory = directory;
    return directory;
}

bool CASWDLLoggingDataContainer::isPostConditionMissing()
{
    CSWLock lock(m_section);
    CSWString directory = findDirectory(0);
    if (!directory.empty())
        return !hasPostFile(directory) && !hasMissingFile(directory);
    return false;
}

void CASWDLLoggingDataContainer::cleanDirectories()
{
    CSWLock lock(m_section);
    CSWFileWriter writer;
    CSWFileReader reader;
    reader.openDirectory(logDirectory(CSWString(s_empty)));
    CSWDeviceList directories(maxDirectories(), 1);
    CSWString name;
    CSWDeviceList obsolete(10, 1);
    CSWString type;
    while (reader.next(name, type)) {
        if (type == s_dir) {
            if (isDirectoryAllowed(name))
                directories.append(name);
            else
                obsolete.append(name);
        }
    }
    int i;
    for (i = 0; i < obsolete.count(); i++)
        writer.removeDirectory(logDirectory(CSWString(s_empty)) + CSWString(s_slash) + obsolete.item(i));
    CSWString number;
    for (i = 1; i <= directories.count() + 1; i++) {
        number = CSWString(s_empty);
        number << i;
        bool found = false;
        for (int j = 0; j < directories.count(); j++) {
            if (!compareText(directories.item(j), number, 1)) {
                found = true;
                break;
            }
        }
        if (!found) {
            m_blockDirectory = logDirectory(CSWString(s_empty)) + CSWString(s_slash);
            m_blockDirectory << i;
            if (directories.count() >= maxDirectories()) {
                if (i > maxDirectories())
                    removeLogDirectory(1);
                else
                    removeLogDirectory(i + 1);
            }
            break;
        }
    }
}

void CASWDLLoggingDataContainer::startPostCondition(int clean)
{
    CSWLock lock(m_section);
    if (isLoggingEnabled()) {
        CASWDownloadCtrlDataContainer *container = swdlContainer();
        CSWFileWriter writer;
        createLogDirectory();
        CSWString release = container->iniFile()->value(CSWString(s_common), CSWString(s_release));
        if (release.length())
            m_release = release;
        else
            m_release = CSWString(s_unknown);
        m_52 = container->trainName();
        if (clean)
            cleanDirectories();
        writer.makeDirectory(m_blockDirectory);
        if (!m_missingWriter) {
            m_missingWriter = new CASWDLLogPostMissingWriter;
        }
        if (!m_missingWriter)
            hbAssertFailed(458, s_file);
        m_missingWriter->write();
    }
}

void CSWLogging::setMode(int mode)
{
    CSWLock lock(m_section);
    if (!mode) {
        if (swdlContainer()->downloadMode() <= 1) {
            CSWModeMessage *message = createModeMessage();
            message->m_mode = 5;
            message->send();
        }
        CSWModeMessage *message = createModeMessage();
        message->m_mode = 7;
        message->send();
    } else {
        CSWModeMessage *message = createModeMessage();
        message->m_mode = 6;
        message->send();
        message = createModeMessage();
        message->m_mode = 8;
        message->send();
    }
    m_mode = mode;
}
