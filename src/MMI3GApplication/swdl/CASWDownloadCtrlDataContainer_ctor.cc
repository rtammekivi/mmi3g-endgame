/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN13CSWDeviceListD1Ev=0x0860caa4 _ZN10CSWKeyListC1Eii=0x0860f3d4 _ZN10CSWKeyListD1Ev=0x0860c7a4 _ZN12CSWIndexListC1Eii=0x0867db08 _ZN12CSWIndexListD1Ev=0x0867d824 _ZN13CSWHandleListC1Eii=0x08656300 _ZN13CSWHandleListD1Ev=0x085569d4 _ZN13CSWStatisticsC1Ev=0x0867bbd8 _ZN16CASWDLLoggingDataContainerC2EPv=0x08688698 _ZN16CASWDLLoggingDataContainerD2Ev=0x08688538 _ZN10CSWLoggingC2EPv=0x08689e54 _ZN10CSWLoggingD2Ev=0x08689e7c _ZN11CSWProgressC2Ev=0x086c7710 _ZN11CSWProgressD2Ev=0x086c7734 _ZN12CSWSelectionC2Ev=0x086c7780 _ZN12CSWSelectionD2Ev=0x086c7798 _ZN13CSWFileClientC2EPv=0x086cd550 _ZN13CSWFileClientD2Ev=0x086cd520 _ZN14CSWMediaClientC2EPv=0x086cd854 _ZN14CSWMediaClientD2Ev=0x086cd86c _ZTV29CASWDownloadCtrlDataContainer=0x095b7614 _ZN29CASWDownloadCtrlDataContainerC1Ev=0x08680ed4 _ZN29CASWDownloadCtrlDataContainerD1Ev=0x086835f8 _ZN29CASWDownloadCtrlDataContainerD0Ev=0x08683360 _ZN15CSWMediaMonitorC1Ev=0x086ea830 _ZN13CSWFileAccessC1EP13CSWFileClient=0x086a9c48 _ZN12CSWSemaphoreC1Ev=0x086eb158 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _ZN26CASWDLLoggingDataContainerC2EPv=0x08688698 _ZN26CASWDLLoggingDataContainerD2Ev=0x08688538 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWLock.h"

extern const CHBTraceInfo s_traceCtor __asm__("d_09ce4808");
extern const CHBTraceInfo s_traceDtor __asm__("d_09ce47fc");
extern const char s_file[] __asm__("s_095b7760");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");
void registerSelection(CSWSelection *selection) __asm__("FUN_08659c00");
void registerLogging(CSWLogging *logging) __asm__("FUN_08659c18");
void unregisterSelection(CSWSelection *selection) __asm__("FUN_08659bd0");
void unregisterLogging(CSWLogging *logging) __asm__("FUN_08659be8");
extern const CHBTraceInfo s_traceCleanup __asm__("d_09ce41cc");

CASWDownloadCtrlDataContainer::CASWDownloadCtrlDataContainer()
    : CASWDLLoggingDataContainer(g_swdlSection), CSWLogging(g_swdlSection), CSWFileClient(g_swdlSection), CSWMediaClient(g_swdlSection),
      m_288(0), m_292(0), m_fileAccess(0), m_304(0), m_files(0), m_transports(4, 4), m_340(0), m_semaphore(0), m_348(0),
      m_376(true), m_380(0), m_384(0), m_388(0), m_390(0), m_regions(1, 1), m_variants(1, 1), m_errorLine(-1), m_488(0),
      m_signature(1, 1), m_524(0), m_528(0), m_downloadDeviceCount(0), m_548(0), m_552(0), m_556(0), m_560(0), m_564(0),
      m_568(0), m_moduleUpdate(0), m_576(0), m_580(0), m_584(0), m_588(0), m_592(0), m_userDefinedMode(0), m_600(0), m_604(0), m_608(0),
      m_612(0), m_644(false), m_648(0), m_652(255), m_660(0), m_676(0), m_680(0), m_moduleList(0), m_688(0), m_692(0), m_696(0),
      m_700(0), m_704(0), m_708(0), m_712(0), m_716(0), m_720(0), m_724(0), m_728(false), m_neededDevices(1, 1),
      m_mediaMonitor(0), m_824(true), m_828(1, 1), m_848(1, 1), m_868(1, 1), m_modules(1, 1), m_ignored(1, 1), m_944(true),
      m_945(-1), m_948(0), m_1024(0), m_1028(0), m_1032(0), m_1036(0), m_1040(0), m_1044(1), m_1048(1), m_1052(0),
      m_1056(0), m_1084(0), m_1088(0), m_1092(0), m_1120(0)
{
    CHBTrace trace(&s_traceCtor);
    initialize();
}

CASWDownloadCtrlDataContainer::~CASWDownloadCtrlDataContainer()
{
    CHBTrace trace(&s_traceDtor);
    controller()->stopAll();
    cleanup(true);
}

void CASWDownloadCtrlDataContainer::initialize()
{
    m_mediaMonitor = new CSWMediaMonitor;
    m_mediaMonitor->setClient(this);
    m_updateMode = notifier()->updateMode();
    updateTransports(false);
    m_fileAccess = new CSWFileAccess(this);
    if (!m_fileAccess)
        hbAssertFailed(841, s_file);
    m_semaphore = new CSWSemaphore;
    registerSelection(this);
    registerLogging(this);
    dataBase();
    clearMemory(m_present, 0, sizeof(m_present));
    clearMemory(m_sizes, 0, sizeof(m_sizes));
    m_768 = 0;
    m_772 = 0;
    m_776 = 0;
    m_mediaMonitor->start();
}

void CASWDownloadCtrlDataContainer::cleanup(bool shutdown)
{
    CHBTrace trace(&s_traceCleanup);
    CSWLock lock(g_swdlSection);
    if (shutdown)
        stopDownload();
    iniFile()->close();
    clearTransports();
    stopNotifications();
    if (m_files) {
        delete m_files;
        m_files = 0;
    }
    if (m_676) {
        delete m_676;
        m_676 = 0;
    }
    unregisterSelection(0);
    if (m_680) {
        delete m_680;
        m_680 = 0;
    }
    unregisterLogging(m_680);
    if (m_moduleList) {
        delete m_moduleList;
        m_moduleList = 0;
    }
    if (m_708) {
        delete m_708;
        m_708 = 0;
    }
    if (m_688) {
        delete m_688;
        m_688 = 0;
    }
    if (m_692) {
        delete m_692;
        m_692 = 0;
    }
    if (m_696) {
        delete m_696;
        m_696 = 0;
    }
    if (m_700) {
        delete m_700;
        m_700 = 0;
    }
    if (m_704) {
        delete m_704;
        m_704 = 0;
    }
    if (m_fileAccess) {
        delete m_fileAccess;
        m_fileAccess = 0;
    }
    if (m_semaphore) {
        delete m_semaphore;
        m_semaphore = 0;
    }
    if (m_mediaMonitor) {
        delete m_mediaMonitor;
        m_mediaMonitor = 0;
    }
    if (m_1120) {
        delete m_1120;
        m_1120 = 0;
    }
}
