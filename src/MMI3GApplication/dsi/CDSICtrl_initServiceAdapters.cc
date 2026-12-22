/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN28CInfotainmentRecorderServiceC1EiPKcP15CDSIFrameworkIf=0x090ca048 _ZN16CKeyPanelServiceC1EiPKcP15CDSIFrameworkIf=0x090cc180 _ZN17CAMFMTunerServiceC1EiPKcP15CDSIFrameworkIf=0x09091b10 _ZN16CDABTunerServiceC1EiPKcP15CDSIFrameworkIf=0x090bf33c _ZN20CIconrendererServiceC1EiPKcP15CDSIFrameworkIf=0x090521b4 _ZN18CSDARSTunerServiceC1EiPKcP15CDSIFrameworkIf=0x090f385c _ZN16CTIMTunerServiceC1EiPKcP15CDSIFrameworkIf=0x091136a8 _ZN11CTmcServiceC1EiPKcP15CDSIFrameworkIf=0x0905be3c _ZN18CTmcOnRouteServiceC1EiPKcP15CDSIFrameworkIf=0x0905d8a0 _ZN25CTunerAnnouncementServiceC1EiPKcP15CDSIFrameworkIf=0x091180e0 _ZN15CTVTunerServiceC1EiPKcP15CDSIFrameworkIf=0x0911b1cc _ZN18CNavigationServiceC1EiPKcP15CDSIFrameworkIf=0x090e4328 _ZN17CTelephonyServiceC1EiPKcP15CDSIFrameworkIf=0x0910fb88 _ZN17CCallListsServiceC1EiPKcP15CDSIFrameworkIf=0x0909cc48 _ZN11CTTSServiceC1EiPKcP15CDSIFrameworkIf=0x09115b30 _ZN17CBluetoothServiceC1EiPKcP15CDSIFrameworkIf=0x090972f8 _ZN15CBrowserServiceC1EiPKcP15CDSIFrameworkIf=0x0909a9d4 _ZN11CSSSServiceC1EiPKcP15CDSIFrameworkIf=0x090fe698 _ZN21CSwdlSelectionServiceC1EiPKcP15CDSIFrameworkIf=0x0910a150 _ZN20CSwdlProgressServiceC1EiPKcP15CDSIFrameworkIf=0x0910695c _ZN19CSwdlLoggingServiceC1EiPKcP15CDSIFrameworkIf=0x09104a00 _ZN22CSwdlDeviceInfoServiceC1EiPKcP15CDSIFrameworkIf=0x0910288c _ZN23CAudioManagementServiceC1EiPKcP15CDSIFrameworkIf=0x09094538 _ZN13CSoundServiceC1EiPKcP15CDSIFrameworkIf=0x090fbf88 _ZN19CDataDisplayServiceC1EiPKcP15CDSIFrameworkIf=0x090c2e04 _ZN25CDisplayManagementServiceC1EiPKcP15CDSIFrameworkIf=0x090c7824 _ZN13CMediaServiceC1EiPKcP15CDSIFrameworkIf=0x090cf9d4 _ZN16CMOSTInfoServiceC1EiPKcP15CDSIFrameworkIf=0x090d6998 _ZN18CWavePlayerServiceC1EiPKcP15CDSIFrameworkIf=0x09120ed0 _ZN21CMediaRecorderServiceC1EiPKcP15CDSIFrameworkIf=0x090d4110 _ZN22CProfileManagerServiceC1EiPKcP15CDSIFrameworkIf=0x090f09c8 _ZN26CObexAuthenticationServiceC1EiPKcP15CDSIFrameworkIf=0x090e87f8 _ZN17CPhonoConvServiceC1EiPKcP15CDSIFrameworkIf=0x090e9cdc _ZN17CMapViewerServiceC1EiPKcP15CDSIFrameworkIf=0x0905816c _ZN19CPersistenceServiceC1EiPKcP15CDSIFrameworkIf=0x090ebcc0 _ZN19CAddressbookServiceC1EiPKcP15CDSIFrameworkIf=0x0908e5f4 _ZN18CCarClimateServiceC1EiPKcP15CDSIFrameworkIf=0x090a344c _ZN18CCarComfortServiceC1EiPKcP15CDSIFrameworkIf=0x090a90dc _ZN24CCarParkingSystemServiceC1EiPKcP15CDSIFrameworkIf=0x090b67e0 _ZN28CCarSuspensionControlServiceC1EiPKcP15CDSIFrameworkIf=0x090bc7cc _ZN18CCarServiceServiceC1EiPKcP15CDSIFrameworkIf=0x090b8a14 _ZN27CCarDriverAssistanceServiceC1EiPKcP15CDSIFrameworkIf=0x090ac57c _ZN16CCarLightServiceC1EiPKcP15CDSIFrameworkIf=0x090b3840 _ZN16CCarKombiServiceC1EiPKcP15CDSIFrameworkIf=0x090b08e4 _ZN23CPowerManagementServiceC1EiPKcP15CDSIFrameworkIf=0x090ee958 _ZN21CVCardExchangeServiceC1EiPKcP15CDSIFrameworkIf=0x0911e840 _ZN11CSMSServiceC1EiPKcP15CDSIFrameworkIf=0x090f65ec _ZN15CStartupServiceC1EiPKcP15CDSIFrameworkIf=0x09100a08 _ZN22CDiagHMIAttribsServiceC1EiPKcP15CDSIFrameworkIf=0x090c5488 */
#include "CHBTrace.h"

void *operator new(unsigned) throw();

class CDSIFrameworkIf;

class CDSIServiceAdapter
{
public:
    const char *status() __asm__("FUN_086fcfd8");

private:
    char m_data[0xb8];
};

class CInfotainmentRecorderService : public CDSIServiceAdapter
{
public:
    CInfotainmentRecorderService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CKeyPanelService : public CDSIServiceAdapter
{
public:
    CKeyPanelService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CAMFMTunerService : public CDSIServiceAdapter
{
public:
    CAMFMTunerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CDABTunerService : public CDSIServiceAdapter
{
public:
    CDABTunerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CIconrendererService : public CDSIServiceAdapter
{
public:
    CIconrendererService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSDARSTunerService : public CDSIServiceAdapter
{
public:
    CSDARSTunerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTIMTunerService : public CDSIServiceAdapter
{
public:
    CTIMTunerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTmcService : public CDSIServiceAdapter
{
public:
    CTmcService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTmcOnRouteService : public CDSIServiceAdapter
{
public:
    CTmcOnRouteService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTunerAnnouncementService : public CDSIServiceAdapter
{
public:
    CTunerAnnouncementService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTVTunerService : public CDSIServiceAdapter
{
public:
    CTVTunerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CNavigationService : public CDSIServiceAdapter
{
public:
    CNavigationService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTelephonyService : public CDSIServiceAdapter
{
public:
    CTelephonyService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCallListsService : public CDSIServiceAdapter
{
public:
    CCallListsService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CTTSService : public CDSIServiceAdapter
{
public:
    CTTSService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CBluetoothService : public CDSIServiceAdapter
{
public:
    CBluetoothService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CBrowserService : public CDSIServiceAdapter
{
public:
    CBrowserService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSSSService : public CDSIServiceAdapter
{
public:
    CSSSService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSwdlSelectionService : public CDSIServiceAdapter
{
public:
    CSwdlSelectionService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSwdlProgressService : public CDSIServiceAdapter
{
public:
    CSwdlProgressService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSwdlLoggingService : public CDSIServiceAdapter
{
public:
    CSwdlLoggingService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSwdlDeviceInfoService : public CDSIServiceAdapter
{
public:
    CSwdlDeviceInfoService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CAudioManagementService : public CDSIServiceAdapter
{
public:
    CAudioManagementService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSoundService : public CDSIServiceAdapter
{
public:
    CSoundService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CDataDisplayService : public CDSIServiceAdapter
{
public:
    CDataDisplayService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CDisplayManagementService : public CDSIServiceAdapter
{
public:
    CDisplayManagementService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CMediaService : public CDSIServiceAdapter
{
public:
    CMediaService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CMOSTInfoService : public CDSIServiceAdapter
{
public:
    CMOSTInfoService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CWavePlayerService : public CDSIServiceAdapter
{
public:
    CWavePlayerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CMediaRecorderService : public CDSIServiceAdapter
{
public:
    CMediaRecorderService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CProfileManagerService : public CDSIServiceAdapter
{
public:
    CProfileManagerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CObexAuthenticationService : public CDSIServiceAdapter
{
public:
    CObexAuthenticationService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CPhonoConvService : public CDSIServiceAdapter
{
public:
    CPhonoConvService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CMapViewerService : public CDSIServiceAdapter
{
public:
    CMapViewerService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CPersistenceService : public CDSIServiceAdapter
{
public:
    CPersistenceService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CAddressbookService : public CDSIServiceAdapter
{
public:
    CAddressbookService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarClimateService : public CDSIServiceAdapter
{
public:
    CCarClimateService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarComfortService : public CDSIServiceAdapter
{
public:
    CCarComfortService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarParkingSystemService : public CDSIServiceAdapter
{
public:
    CCarParkingSystemService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarSuspensionControlService : public CDSIServiceAdapter
{
public:
    CCarSuspensionControlService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarServiceService : public CDSIServiceAdapter
{
public:
    CCarServiceService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarDriverAssistanceService : public CDSIServiceAdapter
{
public:
    CCarDriverAssistanceService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarLightService : public CDSIServiceAdapter
{
public:
    CCarLightService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CCarKombiService : public CDSIServiceAdapter
{
public:
    CCarKombiService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CPowerManagementService : public CDSIServiceAdapter
{
public:
    CPowerManagementService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CVCardExchangeService : public CDSIServiceAdapter
{
public:
    CVCardExchangeService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CSMSService : public CDSIServiceAdapter
{
public:
    CSMSService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CStartupService : public CDSIServiceAdapter
{
public:
    CStartupService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CDiagHMIAttribsService : public CDSIServiceAdapter
{
public:
    CDiagHMIAttribsService(int instance, const char *controller, CDSIFrameworkIf *framework);
};

class CDSICtrl
{
public:
    void initServiceAdapters() __asm__("FUN_088d0094");

private:
    void addServiceAdapter(CDSIServiceAdapter *adapter) __asm__("FUN_086fabd0");

    char m_0[0xec];
    CDSIFrameworkIf *m_framework;
};

extern "C" int hbSlog(const char *text) __asm__("FUN_08048fc4");

extern const CHBTraceInfo traceInitServiceAdapters __asm__("d_09d017dc");
extern const char textHeader[] __asm__("s_096a41c4");
extern const char textNewline[] __asm__("s_096a4be0");
extern const char nameInfotainmentRecorderPresCtrl[] __asm__("s_096a41fc");
extern const char formatInfotainmentRecorder[] __asm__("s_096a421c");
extern const char nameKeyPanelDevCtrl[] __asm__("s_096a4240");
extern const char formatKeyPanel[] __asm__("s_096a4250");
extern const char nameAMFMTunerPresCtrl[] __asm__("s_096a4268");
extern const char formatAMFMTuner[] __asm__("s_096a427c");
extern const char nameDABTunerPresCtrl[] __asm__("s_096a4298");
extern const char formatDABTuner[] __asm__("s_096a42ac");
extern const char nameIconrendererImpl0[] __asm__("s_096a42c4");
extern const char formatIconrenderer[] __asm__("s_096a42d8");
extern const char nameIconrendererImpl1[] __asm__("s_096a42f4");
extern const char nameSDARSTunerPresCtrl[] __asm__("s_096a4308");
extern const char formatSDARSTuner[] __asm__("s_096a431c");
extern const char nameTIMTunerPresCtrl[] __asm__("s_096a4338");
extern const char formatTIMTuner[] __asm__("s_096a434c");
extern const char nameTMCPresCtrl[] __asm__("s_096a4364");
extern const char formatTmc[] __asm__("s_096a4370");
extern const char formatTmcOnRoute[] __asm__("s_096a4384");
extern const char nameTunerAnnouncementPresCtrl[] __asm__("s_096a43a0");
extern const char formatTunerAnnouncement[] __asm__("s_096a43bc");
extern const char nameTVTunerPresCtrl[] __asm__("s_096a43e0");
extern const char formatTVTuner[] __asm__("s_096a43f0");
extern const char nameNavPresCtrl[] __asm__("s_096a4408");
extern const char formatNavigation[] __asm__("s_096a4414");
extern const char nameTelephonyPresCtrl[] __asm__("s_096a4430");
extern const char formatTelephony[] __asm__("s_096a4444");
extern const char formatCallLists[] __asm__("s_096a4460");
extern const char nameTTSPresCtrl1[] __asm__("s_096a447c");
extern const char formatTTS[] __asm__("s_096a448c");
extern const char nameTTSPresCtrl[] __asm__("s_096a44a0");
extern const char nameBluetoothPresCtrl[] __asm__("s_096a44ac");
extern const char formatBluetooth[] __asm__("s_096a44c0");
extern const char nameHandbookBrowserPresCtrl[] __asm__("s_096a44dc");
extern const char formatBrowser[] __asm__("s_096a44f4");
extern const char nameDABBrowserPresCtrl[] __asm__("s_096a450c");
extern const char nameTravelguideBrowserPresCtrl[] __asm__("s_096a4520");
extern const char nameSSSPresCtrl[] __asm__("s_096a453c");
extern const char formatSSS[] __asm__("s_096a4548");
extern const char nameSoftwareDownloadSelection[] __asm__("s_096a455c");
extern const char formatSwdlSelection[] __asm__("s_096a4578");
extern const char nameSoftwareDownloadProgress[] __asm__("s_096a4598");
extern const char formatSwdlProgress[] __asm__("s_096a45b4");
extern const char nameSoftwareDownloadLogging[] __asm__("s_096a45d0");
extern const char formatSwdlLogging[] __asm__("s_096a45e8");
extern const char nameSoftwareDownloadDeviceInfo[] __asm__("s_096a4604");
extern const char formatSwdlDeviceInfo[] __asm__("s_096a4620");
extern const char nameAudioManagementPresCtrl[] __asm__("s_096a4640");
extern const char formatAudioManagement[] __asm__("s_096a4658");
extern const char formatSound[] __asm__("s_096a4678");
extern const char nameDataDisplayPresCtrl[] __asm__("s_096a4690");
extern const char formatDataDisplay[] __asm__("s_096a46a4");
extern const char nameDisplayManagementPresCtrl[] __asm__("s_096a46c0");
extern const char formatDisplayManagement[] __asm__("s_096a46dc");
extern const char nameMMEPlayerPresCtrl[] __asm__("s_096a4700");
extern const char formatMedia[] __asm__("s_096a4714");
extern const char nameMOSTInfoPresCtrl[] __asm__("s_096a472c");
extern const char formatMOSTInfo[] __asm__("s_096a4740");
extern const char nameRingerTonePresCtrl[] __asm__("s_096a4758");
extern const char formatWavePlayer[] __asm__("s_096a476c");
extern const char nameSystemTonePresCtrl[] __asm__("s_096a4788");
extern const char nameMediaRecorderPresCtrl[] __asm__("s_096a479c");
extern const char formatMediaRecorder[] __asm__("s_096a47b4");
extern const char nameProfileManagerPresCtrl[] __asm__("s_096a47d4");
extern const char formatProfileManager[] __asm__("s_096a47ec");
extern const char nameObexAuthenticationPresCtrl[] __asm__("s_096a480c");
extern const char formatObexAuthentication[] __asm__("s_096a4828");
extern const char namePhonoConvPresCtrl[] __asm__("s_096a484c");
extern const char formatPhonoConv[] __asm__("s_096a4860");
extern const char nameMapViewerPresCtrl[] __asm__("s_096a487c");
extern const char formatMapViewer[] __asm__("s_096a4890");
extern const char namePersistencePresCtrl[] __asm__("s_096a48ac");
extern const char formatPersistence[] __asm__("s_096a48c0");
extern const char nameAddressbookPresCtrl[] __asm__("s_096a48dc");
extern const char formatAddressbook[] __asm__("s_096a48f0");
extern const char nameTelAddressbookPresCtrl[] __asm__("s_096a490c");
extern const char nameNaviAddressbookPresCtrl[] __asm__("s_096a4924");
extern const char nameKombiAddressbookPresCtrl[] __asm__("s_096a493c");
extern const char nameCarClimatePresCtrl[] __asm__("s_096a4958");
extern const char formatCarClimate[] __asm__("s_096a496c");
extern const char nameCarComfortPresCtrl[] __asm__("s_096a4988");
extern const char formatCarComfort[] __asm__("s_096a499c");
extern const char nameCarParkingSystemPresCtrl[] __asm__("s_096a49b8");
extern const char formatCarParkingSystem[] __asm__("s_096a49d4");
extern const char nameCarSuspensionControlPresCtrl[] __asm__("s_096a49f4");
extern const char formatCarSuspensionControl[] __asm__("s_096a4a14");
extern const char nameCarServicePresCtrl[] __asm__("s_096a4a38");
extern const char formatCarService[] __asm__("s_096a4a4c");
extern const char nameCarDriverAssistancePresCtrl[] __asm__("s_096a4a68");
extern const char formatCarDriverAssistance[] __asm__("s_096a4a84");
extern const char nameCarLightPresCtrl[] __asm__("s_096a4aa8");
extern const char formatCarLight[] __asm__("s_096a4abc");
extern const char nameCarKombiPresCtrl[] __asm__("s_096a4ad4");
extern const char formatCarKombi[] __asm__("s_096a4ae8");
extern const char nameOnOffPresCtrl[] __asm__("s_096a4b00");
extern const char formatPowerManagement[] __asm__("s_096a4b10");
extern const char nameVCardExchangePresCtrl[] __asm__("s_096a4b30");
extern const char formatVCardExchange[] __asm__("s_096a4b48");
extern const char nameNADSmsPresentationController[] __asm__("s_096a4b68");
extern const char formatSMS[] __asm__("s_096a4b88");
extern const char formatStartup[] __asm__("s_096a4b9c");
extern const char nameDiagHMIImpl[] __asm__("s_096a4bb4");
extern const char formatDiagHMIAttribs[] __asm__("s_096a4bc0");

void CDSICtrl::initServiceAdapters()
{
    CHBTrace trace(&traceInitServiceAdapters);
    trace.info(textHeader);

    CDSIServiceAdapter *adapter;

    adapter = new CInfotainmentRecorderService(0, nameInfotainmentRecorderPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatInfotainmentRecorder, adapter->status());

    adapter = new CKeyPanelService(0, nameKeyPanelDevCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatKeyPanel, adapter->status());

    adapter = new CAMFMTunerService(0, nameAMFMTunerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatAMFMTuner, adapter->status());

    adapter = new CDABTunerService(0, nameDABTunerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatDABTuner, adapter->status());

    adapter = new CIconrendererService(0, nameIconrendererImpl0, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatIconrenderer, adapter->status());

    adapter = new CIconrendererService(1, nameIconrendererImpl1, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatIconrenderer, adapter->status());

    adapter = new CSDARSTunerService(0, nameSDARSTunerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSDARSTuner, adapter->status());

    adapter = new CTIMTunerService(0, nameTIMTunerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTIMTuner, adapter->status());

    adapter = new CTmcService(0, nameTMCPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTmc, adapter->status());

    adapter = new CTmcOnRouteService(0, nameTMCPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTmcOnRoute, adapter->status());

    adapter = new CTunerAnnouncementService(0, nameTunerAnnouncementPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTunerAnnouncement, adapter->status());

    adapter = new CTVTunerService(0, nameTVTunerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTVTuner, adapter->status());

    adapter = new CNavigationService(0, nameNavPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatNavigation, adapter->status());

    adapter = new CTelephonyService(0, nameTelephonyPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTelephony, adapter->status());

    adapter = new CCallListsService(0, nameTelephonyPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCallLists, adapter->status());

    adapter = new CTTSService(0, nameTTSPresCtrl1, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTTS, adapter->status());

    adapter = new CTTSService(1, nameTTSPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatTTS, adapter->status());

    adapter = new CBluetoothService(0, nameBluetoothPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatBluetooth, adapter->status());

    adapter = new CBrowserService(0, nameHandbookBrowserPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatBrowser, adapter->status());

    adapter = new CBrowserService(1, nameDABBrowserPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatBrowser, adapter->status());

    adapter = new CBrowserService(2, nameTravelguideBrowserPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatBrowser, adapter->status());

    adapter = new CSSSService(0, nameSSSPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSSS, adapter->status());

    adapter = new CSwdlSelectionService(0, nameSoftwareDownloadSelection, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSwdlSelection, adapter->status());

    adapter = new CSwdlProgressService(0, nameSoftwareDownloadProgress, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSwdlProgress, adapter->status());

    adapter = new CSwdlLoggingService(0, nameSoftwareDownloadLogging, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSwdlLogging, adapter->status());

    adapter = new CSwdlDeviceInfoService(0, nameSoftwareDownloadDeviceInfo, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSwdlDeviceInfo, adapter->status());

    adapter = new CAudioManagementService(0, nameAudioManagementPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatAudioManagement, adapter->status());

    adapter = new CSoundService(0, nameAudioManagementPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSound, adapter->status());

    adapter = new CDataDisplayService(0, nameDataDisplayPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatDataDisplay, adapter->status());

    adapter = new CDisplayManagementService(0, nameDisplayManagementPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatDisplayManagement, adapter->status());

    adapter = new CMediaService(0, nameMMEPlayerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatMedia, adapter->status());

    adapter = new CMOSTInfoService(0, nameMOSTInfoPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatMOSTInfo, adapter->status());

    adapter = new CWavePlayerService(0, nameRingerTonePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatWavePlayer, adapter->status());

    adapter = new CWavePlayerService(1, nameSystemTonePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatWavePlayer, adapter->status());

    adapter = new CMediaRecorderService(0, nameMediaRecorderPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatMediaRecorder, adapter->status());

    adapter = new CProfileManagerService(0, nameProfileManagerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatProfileManager, adapter->status());

    adapter = new CObexAuthenticationService(0, nameObexAuthenticationPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatObexAuthentication, adapter->status());

    adapter = new CPhonoConvService(0, namePhonoConvPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatPhonoConv, adapter->status());

    adapter = new CMapViewerService(0, nameMapViewerPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatMapViewer, adapter->status());

    adapter = new CPersistenceService(0, namePersistencePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatPersistence, adapter->status());

    adapter = new CAddressbookService(0, nameAddressbookPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatAddressbook, adapter->status());

    adapter = new CAddressbookService(1, nameTelAddressbookPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatAddressbook, adapter->status());

    adapter = new CAddressbookService(2, nameNaviAddressbookPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatAddressbook, adapter->status());

    adapter = new CAddressbookService(3, nameKombiAddressbookPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatAddressbook, adapter->status());

    adapter = new CCarClimateService(0, nameCarClimatePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarClimate, adapter->status());

    adapter = new CCarComfortService(0, nameCarComfortPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarComfort, adapter->status());

    adapter = new CCarParkingSystemService(0, nameCarParkingSystemPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarParkingSystem, adapter->status());

    adapter = new CCarSuspensionControlService(0, nameCarSuspensionControlPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarSuspensionControl, adapter->status());

    adapter = new CCarServiceService(0, nameCarServicePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarService, adapter->status());

    adapter = new CCarDriverAssistanceService(0, nameCarDriverAssistancePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarDriverAssistance, adapter->status());

    adapter = new CCarLightService(0, nameCarLightPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarLight, adapter->status());

    adapter = new CCarKombiService(0, nameCarKombiPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatCarKombi, adapter->status());

    adapter = new CPowerManagementService(0, nameOnOffPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatPowerManagement, adapter->status());

    adapter = new CVCardExchangeService(0, nameVCardExchangePresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatVCardExchange, adapter->status());

    adapter = new CSMSService(0, nameNADSmsPresentationController, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatSMS, adapter->status());

    adapter = new CStartupService(0, nameOnOffPresCtrl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatStartup, adapter->status());

    adapter = new CDiagHMIAttribsService(0, nameDiagHMIImpl, m_framework);
    addServiceAdapter(adapter);
    trace.info(formatDiagHMIAttribs, adapter->status());

    hbSlog(textNewline);
}
