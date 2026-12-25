/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN26CSGMediaDetectorClientBaseC2EPv=0x08fb6ff0 _ZN26CSGMediaDetectorClientBaseD2Ev=0x08fb705c _ZN17CASWDLMountClientC2Ev=0x086a62b0 _ZN17CASWDLMountClientD2Ev=0x086a6290 _ZN12CSWMediaListC1Ev=0x083d0758 _ZN12CSWMediaListD1Ev=0x083d093c _ZTV12CASWDLSource=0x095c12b0 _ZN12CASWDLSourceD1Ev=0x086a64bc _ZN12CASWDLSourceD0Ev=0x086a6344 _ZN12CASWDLSourceC1EP19CASWDLSourceHandleri=0x086a6608 _ZN11CSWDLTestMDC1Ev=0x08636664 _ZN14CSWDLSelectionC1Ev=0x08655338 _ZN11CSWNfsMountC1ERK9CHBStringS2_iiS2_=0x086edacc _ZN11CSWNfsMountD1Ev=0x086edb28 */
#include "CASWDLSource.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"
#include "CSWDeviceList.h"
#include "CSWFile.h"

CSWString trimmed(const CSWString &text) __asm__("FUN_08609e5c");
int runCommand(const char *command) __asm__("FUN_08049bcc");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int appendNumber(CSWString &text, unsigned value) __asm__("FUN_086e3a00");
int startsWith(const CSWString &text, const CSWString &prefix, int from) __asm__("FUN_086e35b0");
int startsWithText(const CSWString &text, const CSWString &prefix, int from) __asm__("FUN_086e3724");
int findText(const CSWString &text, const CSWString &part, int from) __asm__("FUN_086e37c4");
CASWDownloadCtrlDataContainer *swdlContainer() __asm__("FUN_08681224");
void detachMountClient(CASWDLMountClient *client) __asm__("FUN_086a54c8");

extern const CHBTraceInfo s_trace __asm__("d_09ce4bc8");
extern CHBString g_nfsPath __asm__("d_09ce4bbc");
extern CHBString g_nfsServer __asm__("d_09ce4bc0");
extern CHBString g_mountThreadName __asm__("d_09ce4bc4");
extern CSWString g_noTestFile __asm__("d_09ce3120");
extern CSWString g_testMetaInfo __asm__("d_09ce34d4");
extern CSWString g_selectionFile __asm__("d_09ce36a8");
extern int g_testMDRunning __asm__("d_09a38444");
extern int g_selectionRunning __asm__("d_09a38458");

extern const char s_nextPath[] __asm__("s_095c1bd0");
extern const char s_nextReleasePath[] __asm__("s_095c1bdc");
extern const char s_newLine[] __asm__("s_095c1bec");
extern const char s_nextMedium[] __asm__("s_095c1bf0");
extern const char s_exportTarget[] __asm__("s_095c1338");
extern const char s_nfsPathFile[] __asm__("s_095c135c");
extern const char s_openPathFailed[] __asm__("s_095c1378");
extern const char s_readPathFailed[] __asm__("s_095c13bc");
extern const char s_cd[] __asm__("s_095c1404");
extern const char s_fs[] __asm__("s_095c1408");
extern const char s_nfs[] __asm__("s_095c1410");
extern const char s_usb[] __asm__("s_095c1418");
extern const char s_sd1[] __asm__("s_095c141c");
extern const char s_sd2[] __asm__("s_095c1420");
extern const char s_cifs[] __asm__("s_095c1424");
extern const char s_relative[] __asm__("s_095c143c");
extern const char s_slash[] __asm__("s_095c1440");
extern const char s_isAvailable[] __asm__("s_095c1458");
extern const char s_file[] __asm__("s_095c1444");
extern const char s_empty[] __asm__("d_095c1438");
extern const char s_metaInfoFile[] __asm__("s_095c1478");
extern const char s_colon[] __asm__("s_095c1488");
extern const char s_mountCifs[] __asm__("s_095c148c");
extern const char s_mountingCifs[] __asm__("s_095c14b0");
extern const char s_notAvailable[] __asm__("s_095c14d4");
extern const char s_cardLeft[] __asm__("s_095c1550");
extern const char s_cardRight[] __asm__("s_095c1560");
extern const char s_notValid3[] __asm__("s_095c1570");
extern const char s_swUpdate[] __asm__("s_095c1590");
extern const char s_found3[] __asm__("s_095c159c");
extern const char s_devCd[] __asm__("s_095c15b8");
extern const char s_devUsb[] __asm__("s_095c15c4");
extern const char s_devSd1[] __asm__("s_095c15d0");
extern const char s_devSd2[] __asm__("s_095c15e0");
extern const char s_ignored3[] __asm__("s_095c15f0");
extern const char s_nothingFits3[] __asm__("s_095c1610");
extern const char s_notValidFor[] __asm__("s_095c1638");
extern const char s_ignored2[] __asm__("s_095c1658");
extern const char s_nothingFitsFor[] __asm__("s_095c1678");
extern const char s_notValid[] __asm__("s_095c169c");
extern const char s_foundRule[] __asm__("s_095c16b4");
extern const char s_ignoredRule[] __asm__("s_095c16d8");
extern const char s_nothingFits[] __asm__("s_095c1704");
extern const char s_mountIgnored[] __asm__("s_095c1720");
extern const char s_mountOk[] __asm__("s_095c174c");
extern const char s_mountFailed[] __asm__("s_095c177c");
extern const char s_mountPoint[] __asm__("s_095c178c");
extern const char s_nfsSource[] __asm__("s_095c179c");
extern const char s_connecting[] __asm__("s_095c17a4");
extern const char s_threadFailed[] __asm__("s_095c17c4");
extern const char s_keySource[] __asm__("s_095c17e0");
extern const char s_keyPath[] __asm__("s_095c17ec");
extern const char s_keyReleasePath[] __asm__("s_095c17f4");
extern const char s_keyUseSubDir[] __asm__("s_095c1804");
extern const char s_keyCurrentStep[] __asm__("s_095c1818");
extern const char s_keyMaxSubDir[] __asm__("s_095c1828");
extern const char s_keyTargetPath[] __asm__("s_095c1838");
extern const char s_keyMedium[] __asm__("s_095c1850");
extern const char s_unsigned[] __asm__("s_095c1814");
extern const char s_imported[] __asm__("s_095c1864");
extern const char s_importCd[] __asm__("s_095c18ac");
extern const char s_nfsPrefix[] __asm__("s_095c18d0");
extern const char s_importNfs[] __asm__("s_095c18d8");
extern const char s_fsPrefix[] __asm__("s_095c18f8");
extern const char s_importFs[] __asm__("s_095c18fc");
extern const char s_importUsb[] __asm__("s_095c1918");
extern const char s_importSd1[] __asm__("s_095c1930");
extern const char s_importSd2[] __asm__("s_095c194c");
extern const char s_cifsPrefix[] __asm__("s_095c1968");
extern const char s_cifsFormat[] __asm__("s_095c1970");
extern const char s_importCifs[] __asm__("s_095c198c");
extern const char s_importFailed[] __asm__("s_095c19b0");
extern const char s_importUnknown[] __asm__("s_095c19cc");
extern const char s_serverConfig[] __asm__("s_095c19e8");
extern const char s_openConfigFailed[] __asm__("s_095c1a00");
extern const char s_serverFormat[] __asm__("s_095c1a38");
extern const char s_addingServer[] __asm__("s_095c1a4c");
extern const char s_nfsServerFile[] __asm__("s_095c1a68");
extern const char s_openServerFailed[] __asm__("s_095c1a88");
extern const char s_readServerFailed[] __asm__("s_095c1ae8");
extern const char s_readingDirectory[] __asm__("s_095c1b48");
extern const char s_mountingNfs[] __asm__("s_095c1b74");
extern const char s_cifsMountPoint[] __asm__("s_095c1b84");
extern const char s_cifsFailed[] __asm__("s_095c1b98");

class CSWDLTestMD {
public:
    CSWDLTestMD();
    virtual ~CSWDLTestMD();
    void start(int mode, const CHBString &path) __asm__("FUN_08638ab4");

private:
    int m_4[76];
};

class CSWDLSelection {
public:
    CSWDLSelection();
    virtual ~CSWDLSelection();
    int isRunning() __asm__("FUN_0865551c");
    void start(int device) __asm__("FUN_08655498");

private:
    int m_4[14];
};

class CSWNfsMount {
public:
    CSWNfsMount(const CHBString &source, const CHBString &mountPoint, int kind, int retries, const CHBString &options);
    ~CSWNfsMount();

private:
    int m_0[5];
};

extern const char s_clientName[] __asm__("s_095c1504");
extern const char s_timer1[] __asm__("s_095c1514");
extern const char s_timer2[] __asm__("s_095c1524");
extern const char s_timer3[] __asm__("s_095c1534");
extern int g_nextId __asm__("d_09a38488");
void attachMountClient(CASWDLMountClient *client) __asm__("FUN_086a54ac");

static inline int setThread(unsigned short &thread, int id)
{
    thread = id;
    return id;
}

int startMountThread(const int &priority, CSWNfsMount *mount, const char *name) __asm__("FUN_086a67f4");

CASWDLSource::CASWDLSource(CASWDLSourceHandler *handler, int testMode)
    : CSGMediaDetectorClientBase((void *)s_clientName),
      m_mounting(0),
      m_thread(CSWThreadId::None),
      m_handler(handler),
      m_device(2),
      m_serverIndex(-1),
      m_state(0),
      m_active(1),
      m_id(g_nextId++),
      m_timer(this, (CSWString(s_timer1) << m_id).str()),
      m_cifsTimer(this, (CSWString(s_timer2) << m_id).str()),
      m_finalizeTimer(this, (CSWString(s_timer3) << m_id).str()),
      m_subDirectory(0),
      m_step(0),
      m_subDirectoryCount(0),
      m_waiting(0),
      m_useSubDirectory(0),
      m_testMD(0),
      m_selection(0),
      m_testMode(testMode),
      m_cifsMounts(0)
{
    attachMountClient(this);
    request(0xc0000000, true);
}

CASWDLSource::~CASWDLSource()
{
    detachMountClient(this);
    if (m_testMD) {
        delete m_testMD;
        m_testMD = 0;
    }
    if (m_selection) {
        delete m_selection;
        m_selection = 0;
    }
}

CHBString CASWDLSource::nfsPath()
{
    CHBTrace trace(&s_trace);
    CSWString path(s_exportTarget);
    if (!g_nfsPath.isEmpty()) {
        path = CSWString(g_nfsPath);
    } else if (!m_nfsPath.isEmpty()) {
        path = CSWString(m_nfsPath);
    } else {
        CHBString fileName(s_nfsPathFile);
        CSWFileReader reader;
        int failed = reader.open(CSWString(fileName), 1, true) ^ 1;
        if (failed) {
            if (trace.isEnabled(64))
                trace.debug(s_openPathFailed, fileName.c_str(), path.c_str());
            return path.str();
        }
        if (!reader.readLine(path)) {
            if (trace.isEnabled(64))
                trace.debug(s_readPathFailed, fileName.c_str(), path.c_str());
            return path.str();
        }
        trimmed(path);
    }
    return CHBString(path.c_str());
}

bool CASWDLSource::describe(int device, CHBString &text)
{
    if (device == 2) {
        text = s_cd;
        return true;
    }
    if (device == 7) {
        text.format(s_fs, m_directory.c_str());
        return true;
    }
    if (device == 1) {
        text.format(s_nfs, m_currentServer.c_str());
        return true;
    }
    if (device == 3) {
        text = s_usb;
        return true;
    }
    if (device == 4) {
        text = s_sd1;
        return true;
    }
    if (device == 5) {
        text = s_sd2;
        return true;
    }
    if (device == 6) {
        text.format(s_cifs, m_cifsHost.c_str(), m_cifsShare.c_str(), m_cifsUser.c_str(), m_cifsPassword.c_str());
        return true;
    }
    return false;
}

void CASWDLSource::setReleasePath(const CSWString &releasePath)
{
    if (!releasePath.empty())
        m_releasePath = releasePath;
    CSWString path;
    if (m_releasePath.empty())
        path = m_rootPath;
    else if (startsWith(m_releasePath, CSWString(s_relative), 0))
        path = m_rootPath + m_releasePath.from(1);
    else
        path = m_releasePath;
    swdlContainer()->setReleasePath(path);
}

void CASWDLSource::setSubDirectory(int index)
{
    if (index != 0 || m_subDirectory != 0) {
        if (index != 0)
            m_subDirectory = index;
        CSWString path;
        if (m_releasePath.empty())
            path = m_rootPath;
        else if (startsWith(m_releasePath, CSWString(s_relative), 0))
            path = m_rootPath + m_releasePath.from(1);
        else
            path = m_releasePath;
        appendNumber(path += CSWString(s_slash), m_subDirectory);
        swdlContainer()->setReleasePath(path);
    }
}

bool CASWDLSource::isFinalizeTargetAvailable()
{
    CHBTrace trace(&s_trace);
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWString path = container->finalizeTargetPath();
    if (path.empty() || container->downloadMode() == 1)
        return true;
    CSWFileReader reader;
    bool available = reader.directoryExists(path, 0);
    if (trace.isEnabled(64))
        trace.debug(s_isAvailable, path.c_str(), available);
    return available;
}

void CASWDLSource::notify(bool available)
{
    if (available) {
        if (isFinalizeTargetAvailable())
            m_handler->onSourceAvailable(available);
        else
            m_finalizeTimer.start(500, 30);
    } else {
        m_handler->onSourceAvailable(false);
    }
}

void CASWDLSource::onMediaFound(CHBString path)
{
    if (m_device < 2 || m_device > 6)
        hbAssertFailed(1111, s_file);
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    container->setFileAccess(1);
    container->createFileSystem();
    setRootPath(CSWString(path));
    m_path = CSWString(s_slash);
    if (m_useSubDirectory)
        setReleasePath(CSWString(s_empty));
    notify(true);
}

void CASWDLSource::onSourceTimer(const CSWTimer *timer)
{
    CHBTrace trace(&s_trace);
    if (m_timer.matches(timer)) {
        CHBString path;
        if (m_device >= 2 && m_device <= 5) {
            m_state = 8;
            notify(false);
            m_waiting = 0;
        } else {
            hbAssertFailed(422, s_file);
        }
    } else if (m_cifsTimer.matches(timer)) {
        CSWFileReader reader;
        if (m_cifsTimer.remaining() == 0) {
            m_state = 8;
            notify(false);
        } else {
            if (reader.exists(CSWString(m_cifsMount + CHBString(s_metaInfoFile)), 0)) {
                onMediaFound(m_cifsMount);
                m_cifsTimer.stop();
            } else if (m_cifsTimer.remaining() % 20 == 0) {
                CSWString user(m_cifsUser);
                int colon = findText(user, CSWString(s_colon), 0);
                if (colon == -1)
                    hbAssertFailed(445, s_file);
                CHBString domain = user.middle(0, colon).str();
                CHBString name = user.from(colon + 1).str();
                CHBString command;
                command.format(s_mountCifs, domain.c_str(), m_cifsHost.c_str(), m_cifsShare.c_str(), m_cifsMount.c_str(),
                               name.c_str(), m_cifsPassword.c_str());
                runCommand(command.c_str());
                trace.info(s_mountingCifs, command.c_str());
                m_cifsTimer.start(500, 120);
            }
        }
    } else if (m_finalizeTimer.matches(timer)) {
        if (m_finalizeTimer.remaining() == 0) {
            trace.error(s_notAvailable);
            m_state = 8;
            m_handler->onSourceAvailable(false);
        } else if (isFinalizeTargetAvailable()) {
            m_finalizeTimer.stop();
            m_handler->onSourceAvailable(true);
        }
    }
}

void CASWDLSource::notifyCards()
{
    signed char cards = 0;
    for (int i = 0; i < m_media.count(); i++) {
        if (m_media.at(i).m_name == CHBString(s_cardLeft))
            cards++;
        else if (m_media.at(i).m_name == CHBString(s_cardRight))
            cards += 2;
    }
    m_handler->onCardsChanged(cards);
}

int CASWDLSource::findDevice(const CHBString &file)
{
    CHBTrace trace(&s_trace);
    if (mediaState() != 2) {
        trace.error(s_notValid3, file.c_str());
        return 0;
    }
    CSWFileReader reader;
    for (int i = 0; i < m_media.count(); i++) {
        if (m_media.at(i).m_name == CHBString(s_swUpdate)) {
            if (trace.isEnabled(64))
                trace.debug(s_found3, m_media.at(i).m_path.c_str(), m_media.at(i).m_device.c_str(), m_media.at(i).m_name.c_str(),
                            file.c_str());
            int missing = reader.exists(CSWString(m_media.at(i).m_path + file), 0) ^ 1;
            if (!missing) {
                if (m_media.at(i).m_device.find(CHBString(s_devCd)) == m_media.at(i).m_device.begin())
                    return 2;
                else if (m_media.at(i).m_device.find(CHBString(s_devUsb)) == m_media.at(i).m_device.begin())
                    return 3;
                else if (m_media.at(i).m_device.find(CHBString(s_devSd1)) == m_media.at(i).m_device.begin())
                    return 4;
                else if (m_media.at(i).m_device.find(CHBString(s_devSd2)) == m_media.at(i).m_device.begin())
                    return 5;
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_ignored3, m_media.at(i).m_path.c_str(), m_media.at(i).m_device.c_str(), m_media.at(i).m_name.c_str(),
                            file.c_str());
        }
    }
    trace.error(s_nothingFits3, file.c_str());
    return 0;
}

CHBString CASWDLSource::findFile(const CHBString &file)
{
    CHBTrace trace(&s_trace);
    if (mediaState() != 2) {
        trace.error(s_notValidFor, file.c_str());
        return CHBString(s_empty);
    }
    CSWFileReader reader;
    int i;
    for (i = 0; i < m_media.count(); i++) {
        if (m_media.at(i).m_name == CHBString(s_swUpdate)) {
            int missing = reader.exists(CSWString(m_media.at(i).m_path + file), 0) ^ 1;
            if (!missing) {
                const CHBString &device = m_media.at(i).m_device;
                int matches = device.find(CHBString(s_devCd)) == device.begin()
                              || device.find(CHBString(s_devUsb)) == device.begin()
                              || device.find(CHBString(s_devSd1)) == device.begin()
                              || device.find(CHBString(s_devSd2)) == device.begin();
                if (matches)
                    break;
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_ignored2, m_media.at(i).m_path.c_str(), m_media.at(i).m_device.c_str(), m_media.at(i).m_name.c_str(),
                            file.c_str());
        }
    }
    if (i < m_media.count()) {
        if (trace.isEnabled(64))
            trace.debug(s_found3, m_media.at(i).m_path.c_str(), m_media.at(i).m_device.c_str(), m_media.at(i).m_name.c_str(),
                        file.c_str());
        return m_media.at(i).m_path;
    }
    trace.error(s_nothingFitsFor, file.c_str());
    return CHBString(s_empty);
}

CHBString CASWDLSource::findMedium(const int &device, const CHBString &rule)
{
    CHBTrace trace(&s_trace);
    if (mediaState() != 2) {
        trace.error(s_notValid);
        return CHBString(s_empty);
    }
    CHBString name;
    if (device == 2)
        name = s_devCd;
    else if (device == 3)
        name = s_devUsb;
    else if (device == 4)
        name = s_devSd1;
    else if (device == 5)
        name = s_devSd2;
    else
        hbAssertFailed(1079, s_file);
    for (int i = 0; i < m_media.count(); i++) {
        int matches = m_media.at(i).m_device.find(name) == m_media.at(i).m_device.begin() && m_media.at(i).m_name == rule;
        if (matches) {
            if (trace.isEnabled(64))
                trace.debug(s_foundRule, m_media.at(i).m_path.c_str(), m_media.at(i).m_device.c_str(),
                            m_media.at(i).m_name.c_str(), device, rule.c_str());
            return m_media.at(i).m_path;
        }
        if (trace.isEnabled(64))
            trace.debug(s_ignoredRule, m_media.at(i).m_path.c_str(), m_media.at(i).m_device.c_str(),
                        m_media.at(i).m_name.c_str(), device, rule.c_str());
    }
    trace.error(s_nothingFits);
    return CHBString(s_empty);
}

CHBString CASWDLSource::nextServer()
{
    m_serverIndex++;
    if (m_serverIndex < m_servers.count())
        return m_servers.entry(m_serverIndex);
    return CHBString(s_empty);
}

void CASWDLSource::onMount(CASWDLMountEvent *event)
{
    CHBTrace trace(&s_trace);
    if (!m_active) {
        trace.info(s_mountIgnored, m_id);
        return;
    }
    joinThread(m_thread);
    if (event->m_result == 2) {
        if (trace.isEnabled(64))
            trace.debug(s_mountOk, swdlContainer()->metaInfoPath().c_str(), m_id);
        if (m_useSubDirectory)
            setReleasePath(CSWString(s_empty));
        notify(true);
    } else {
        trace.error(s_mountFailed);
        if (!m_mounting)
            hbAssertFailed(363, s_file);
        m_currentServer = nextServer();
        if (!m_currentServer.length()) {
            m_state = 8;
            notify(false);
            m_mounting = 0;
        } else {
            CHBString mountPoint;
            mountPoint = s_mountPoint;
            CHBString path = nfsPath();
            m_path = CSWString(path);
            CHBString source;
            source.format(s_nfsSource, m_currentServer.c_str(), path.c_str());
            if (trace.isEnabled(64))
                trace.debug(s_connecting, source.c_str());
            CSWNfsMount mount(source, mountPoint, 1, 8, CHBString(s_empty));
            if (setThread(m_thread, startMountThread(0, &mount, g_mountThreadName.c_str())) == CSWThreadId::None) {
                trace.error(s_threadFailed);
                m_state = 8;
                notify(false);
                m_mounting = 0;
            }
        }
    }
}

bool CASWDLSource::import(const CSWStringList &lines)
{
    CHBTrace trace(&s_trace);
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CHBString source;
    m_path = CSWString(s_empty);
    CSWString line;
    CSWString unused;
    m_subDirectory = 0;
    m_step = 1;
    m_subDirectoryCount = 0;
    for (int i = 0; i < lines.count(); i++) {
        line = CSWString(lines.at(i));
        trimmed(line);
        if (startsWithText(line, CSWString(s_keySource), 0) == 0) {
            source = line.from(9).c_str();
        } else if (startsWithText(line, CSWString(s_keyPath), 0) == 0) {
            m_path = line.from(7);
        } else if (startsWithText(line, CSWString(s_keyReleasePath), 0) == 0) {
            if (static_cast<unsigned>(line.length()) > 14)
                m_releasePath = line.from(14);
            else
                m_releasePath = CSWString(s_empty);
        } else if (startsWithText(line, CSWString(s_keyUseSubDir), 0) == 0) {
            unsigned value = 0;
            if (static_cast<unsigned>(line.length()) > 12 && scanText(line.from(12).c_str(), s_unsigned, &value) == 1)
                m_subDirectory = value;
        } else if (startsWithText(line, CSWString(s_keyCurrentStep), 0) == 0) {
            unsigned value = 0;
            if (static_cast<unsigned>(line.length()) > 14 && scanText(line.from(14).c_str(), s_unsigned, &value) == 1)
                m_step = value;
        } else if (startsWithText(line, CSWString(s_keyMaxSubDir), 0) == 0) {
            unsigned value = 0;
            if (static_cast<unsigned>(line.length()) > 12 && scanText(line.from(12).c_str(), s_unsigned, &value) == 1)
                m_subDirectoryCount = value;
        } else if (startsWithText(line, CSWString(s_keyTargetPath), 0) == 0) {
            container->setFinalizeTargetPath(line.from(21));
        } else if (startsWithText(line, CSWString(s_keyMedium), 0) == 0) {
            unsigned value = 0;
            if (scanText(line.from(17).c_str(), s_unsigned, &value) == 1)
                container->setFinalizeMedium(value);
        }
    }
    if (!((m_subDirectory && m_subDirectoryCount) || (!m_subDirectory && !m_subDirectoryCount)))
        hbAssertFailed(754, s_file);
    if (trace.isEnabled(64))
        trace.debug(s_imported, m_path.c_str(), m_releasePath.c_str(), m_subDirectory, m_subDirectoryCount, m_step);
    if (source == CHBString(s_cd)) {
        m_device = 2;
        trace.info(s_importCd);
    } else if (source.begin() == source.find(CHBString(s_nfsPrefix))) {
        m_device = 1;
        m_server = source.mid(source.length() - 4);
        m_nfsPath = m_path.c_str();
        if (trace.isEnabled(64))
            trace.debug(s_importNfs, m_server.c_str(), m_nfsPath.c_str());
    } else if (source.begin() == source.find(CHBString(s_fsPrefix))) {
        m_device = 7;
        m_directory = source.mid(source.length() - 3);
        if (trace.isEnabled(64))
            trace.debug(s_importFs, m_directory.c_str());
    } else if (source == CHBString(s_usb)) {
        m_device = 3;
        trace.info(s_importUsb);
    } else if (source == CHBString(s_sd1)) {
        m_device = 4;
        trace.info(s_importSd1);
    } else if (source == CHBString(s_sd2)) {
        m_device = 5;
        trace.info(s_importSd2);
    } else if (source.begin() == source.find(CHBString(s_cifsPrefix))) {
        char user[56];
        char host[200];
        char share[400];
        char password[50];
        if (scanText(source.c_str(), s_cifsFormat, host, share, user, password) == 4) {
            m_device = 6;
            m_cifsHost = host;
            m_cifsShare = share;
            m_cifsUser = user;
            m_cifsPassword = password;
            trace.info(s_importCifs, m_cifsHost.c_str(), m_cifsShare.c_str(), m_cifsUser.c_str(), m_cifsPassword.c_str());
        } else {
            trace.error(s_importFailed, source.c_str());
            return false;
        }
    } else {
        trace.error(s_importUnknown, source.c_str());
        return false;
    }
    return true;
}

void CASWDLSource::onAllMedia(const CSWMediaList &media, const int &state)
{
    CHBTrace trace(&s_trace);
    if (state == 2) {
        m_media = media;
        notifyCards();
        if (m_waiting) {
            CHBString path = findMedium(m_device, CHBString(s_swUpdate));
            if (path.length() != 0) {
                m_timer.stop();
                m_waiting = 0;
                onMediaFound(path);
            }
        } else if (m_testMode && !g_testMDRunning && !g_selectionRunning) {
            CSWFileReader reader;
            if (!reader.exists(g_noTestFile, 0)) {
                CHBString path = findFile(g_testMetaInfo.str());
                if (path.length() != 0) {
                    CSWDLTestMD *test = new CSWDLTestMD;
                    m_testMD = test;
                    test->start(1, path);
                    return;
                }
                int device = findDevice(g_selectionFile.str());
                if (device && !m_selection) {
                    m_selection = new CSWDLSelection;
                    if (!m_selection->isRunning()) {
                        m_selection->start(device);
                    } else if (m_selection) {
                        delete m_selection;
                        m_selection = 0;
                    }
                }
            }
        }
    }
}

CHBString CASWDLSource::firstServer()
{
    CHBTrace trace(&s_trace);
    m_serverIndex = -1;
    m_servers.removeAll();
    CSWFileReader reader;
    CHBString fileName(s_serverConfig);
    int failed = reader.open(CSWString(fileName.c_str()), 1, true) ^ 1;
    if (failed) {
        if (trace.isEnabled(64))
            trace.debug(s_openConfigFailed, fileName.c_str());
        return CHBString(s_empty);
    }
    CSWString line;
    while (reader.readLine(line)) {
        char name[32];
        char space[20];
        char server[32];
        if (scanText(line.c_str(), s_serverFormat, name, space, server) == 3) {
            trace.info(s_addingServer, server);
            m_servers.append(CHBString(server));
        }
    }
    return nextServer();
}

CHBString CASWDLSource::server()
{
    CHBTrace trace(&s_trace);
    m_serverIndex = -1;
    if (!g_nfsServer.isEmpty())
        return g_nfsServer;
    if (!m_server.isEmpty())
        return m_server;
    CSWString fileName(s_nfsServerFile);
    CSWString server;
    CSWFileReader reader;
    if (!reader.open(fileName, 1, true)) {
        server = CSWString(firstServer());
        if (trace.isEnabled(64))
            trace.debug(s_openServerFailed, fileName.c_str(), server.c_str());
        return server.str();
    }
    if (!reader.readLine(server)) {
        server = CSWString(firstServer());
        if (trace.isEnabled(64))
            trace.debug(s_readServerFailed, fileName.c_str(), server.c_str());
        return server.str();
    }
    trimmed(server);
    return CHBString(server.c_str());
}

void CASWDLSource::start(const int &device, int useSubDirectory)
{
    CHBTrace trace(&s_trace);
    m_useSubDirectory = useSubDirectory;
    m_state = 0;
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    m_mounting = 0;
    m_device = device;
    if (device == 7) {
        container->setFileAccess(1);
        container->createFileSystem();
        setRootPath(CSWString(m_directory));
        if (trace.isEnabled(64))
            trace.debug(s_readingDirectory, container->metaInfoPath().c_str());
        if (m_useSubDirectory)
            setReleasePath(CSWString(s_empty));
        notify(true);
        m_path = CSWString(m_directory);
    } else if (device == 1) {
        trace.info(s_mountingNfs);
        m_mounting = 1;
        container->setFileAccess(1);
        container->createFileSystem();
        CHBString mountPoint;
        mountPoint = s_mountPoint;
        setRootPath(CSWString(mountPoint));
        m_currentServer = server();
        CHBString path = nfsPath();
        m_path = CSWString(path);
        CHBString source;
        source.format(s_nfsSource, m_currentServer.c_str(), path.c_str());
        if (trace.isEnabled(64))
            trace.debug(s_connecting, source.c_str());
        CSWNfsMount mount(source, mountPoint, 1, 8, CHBString(s_empty));
        if (setThread(m_thread, startMountThread(0, &mount, g_mountThreadName.c_str())) == CSWThreadId::None) {
            trace.error(s_threadFailed);
            m_state = 8;
            notify(false);
        }
    } else if (device >= 2 && device <= 5) {
        CHBString path = findMedium(device, CHBString(s_swUpdate));
        if (!path.isEmpty()) {
            onMediaFound(path);
        } else {
            if (device == 2)
                m_timer.start(20000, 1);
            else
                m_timer.start(10000, 1);
            m_waiting = 1;
        }
    } else if (device == 6) {
        m_cifsMounts++;
        m_cifsMount.format(s_cifsMountPoint, m_cifsMounts);
        CSWString user(m_cifsUser);
        int colon = findText(user, CSWString(s_colon), 0);
        if (colon != -1) {
            CHBString domain = user.middle(0, colon).str();
            CHBString name = user.from(colon + 1).str();
            CHBString command;
            command.format(s_mountCifs, domain.c_str(), m_cifsHost.c_str(), m_cifsShare.c_str(), m_cifsMount.c_str(),
                           name.c_str(), m_cifsPassword.c_str());
            runCommand(command.c_str());
            trace.info(s_mountingCifs, command.c_str());
            m_cifsTimer.start(500, 120);
        } else {
            hbAssertFailed(293, s_file);
            trace.error(s_cifsFailed, m_cifsUser.c_str());
            m_state = 8;
            notify(false);
        }
    } else {
        m_state = 8;
        notify(false);
    }
}

void CASWDLSource::startKind(const int &kind)
{
    if (kind == 0)
        start(1, 0);
    else if (kind == 1)
        start(2, 0);
    else if (kind == 2 || kind == 3)
        start(3, 0);
}

bool CASWDLSource::exportTo(CSWDeviceList &lines, int useSubDirectory, unsigned subDirectory, unsigned subDirectoryCount)
{
    CHBString source;
    if (!describe(m_device, source))
        return false;
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWString text;
    text << CSWString(s_keySource) << CSWString(source) << CSWString(s_nextPath) << m_path << CSWString(s_nextReleasePath)
         << m_releasePath << CSWString(s_newLine);
    CSWString targetPath = container->finalizeTargetPath();
    if (!targetPath.empty())
        text << CSWString(s_keyTargetPath) << targetPath << CSWString(s_nextMedium) << container->finalizeMedium()
             << CSWString(s_newLine);
    if (useSubDirectory) {
        if (container->downloadMode() == 1)
            text << CSWString(s_keyUseSubDir) << subDirectory << CSWString(s_newLine);
        else
            text << CSWString(s_keyUseSubDir) << m_subDirectory << CSWString(s_newLine);
        text << CSWString(s_keyMaxSubDir) << subDirectoryCount << CSWString(s_newLine);
        text << CSWString(s_keyCurrentStep) << m_step << CSWString(s_newLine);
    }
    lines.append(text);
    return true;
}
