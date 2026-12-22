/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 _ZN26CSmsPresentationControllerC1Ev=0x0896440c _ZTV26CSmsPresentationController=0x096ec0f8 _ZTV18CSmsDeviceListener=0x096ec2c4 _ZN14CConsoleClientC2Ev=0x08075388 _ZN8CSmsStubC2Ev=0x091a6f34 _ZN14CSmsFolderStubC2Ev=0x08968cf4 _ZN18CSmsShutdownClientC2Ev=0x091c9214 _ZN17CSmsSubmitMessageC1Ev=0x08f78a10 _ZN17CSmsStorageBufferC1Ev=0x08962e24 _ZN26CSmsPresCntrlActionHandlerC1EP26CSmsPresentationController=0x089696a4 _ZN16CSmsPresCntrlFSMC1EP26CSmsPresCntrlActionHandler=0x08972cd4 _ZN16CSmsNameResolverC1EP26CSmsPresentationController=0x08969fb0 _ZN13CSmsFolderMapC1Ev=0x089624f8 _ZN13CSmsEntryListC1Ev=0x08961f24 _ZN14CSmsRequestMapC1Ev=0x08964330 _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListC1ERKS_=0x0806c508 _ZN11CStringListD1Ev=0x0804d4b0 _ZN20CSmsDeviceControllerC1EP18CSmsDeviceListener11CStringListP19CSmsGenObjectAccess=0x089681d0 _ZN16CSmsSendSettingsC1Ev=0x091a5e90 _ZN16CSmsSendSettingsD1Ev=0x091a5edc _ZN12CSmsValidityD1Ev=0x08f775c8 */
#include "CHBTrace.h"
#include "CHBString.h"

void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceConstructor __asm__("d_09d057c4");
extern const char sConstructorCalled[] __asm__("s_096ec668");
extern const char sSourceFile[] __asm__("s_096ec2fc");
extern const char nameEol[] __asm__("s_096ec698");
extern CHBString phoneNames[2] __asm__("d_09d05618");

class CSmsPresentationController;
class CSmsGenObjectAccess;

class CStringList {
public:
    CStringList();
    CStringList(const CStringList &other);
    ~CStringList();
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_data[4];
};

class CSmsSendSettings {
public:
    CSmsSendSettings();
    ~CSmsSendSettings();

    unsigned char m_validity;
    int m_statusReport;
    int m_storeOnSend;
};

class CSmsValidity {
public:
    ~CSmsValidity();
    int relativePeriod(unsigned char &period) const __asm__("FUN_08f7772a");

private:
    void *m_vtable;
    int m_data[7];
};

class CSmsSubmitMessage {
public:
    CSmsSubmitMessage();
    CSmsValidity validity() const __asm__("FUN_08f78b5c");

private:
    int m_data[20];
};

class CSmsStorageBuffer {
public:
    CSmsStorageBuffer();

private:
    int m_data[14];
};

class CSmsPresCntrlActionHandler {
public:
    CSmsPresCntrlActionHandler(CSmsPresentationController *controller);

private:
    int m_data[3];
};

class CSmsPresCntrlFSM {
public:
    CSmsPresCntrlFSM(CSmsPresCntrlActionHandler *actions);
    void start() __asm__("FUN_08973688");
    void setConnections(int device, int service, int active)
    {
        m_deviceConnected = device;
        m_serviceConnected = service;
        m_active = active;
    }

private:
    int m_0[14];
    int m_deviceConnected;
    int m_serviceConnected;
    int m_active;
};

class CSmsNameResolver {
public:
    CSmsNameResolver(CSmsPresentationController *controller);

private:
    int m_data[8];
};

class CSmsFolderMap {
public:
    CSmsFolderMap();

private:
    int m_data[5];
};

class CSmsEntryList {
public:
    CSmsEntryList();

private:
    int m_data[12];
};

class CSmsRequestMap {
public:
    CSmsRequestMap();

private:
    int m_data[7];
};

class CSmsDeviceListener {
public:
    virtual void centerNumberChanged(const CHBString &number);
    virtual void deviceReady(int device);
    virtual void selected(int valid);
    virtual void messageReceived(int device, int storage, int objectId, const void *object);
    virtual void listener4();
    virtual void deviceDownloadFinished(int request, const CSmsStorageBuffer &storages, int valid);
    virtual void messageStored(unsigned request, int valid, int device, int storage, const void *object);
    virtual void messageSent(unsigned request, bool sent, bool stored, int device, int storage, const void *objects);
    virtual void messagesDeleted(unsigned request, int valid, const void *objects);
    virtual void deviceStatusChanged(int request, int valid, int oldDevice, int objectId, int newDevice,
                                     const void *object);
    virtual void centerNumberSet(int request, int valid);
    virtual const CSmsSubmitMessage &submitMessage();
};

class CSmsDeviceController {
public:
    CSmsDeviceController(CSmsDeviceListener *listener, CStringList roles, CSmsGenObjectAccess *access);

private:
    int m_data[91];
};

class CConsoleClient {
public:
    CConsoleClient();
    virtual ~CConsoleClient();

private:
    int m_data[4];
};

class CSmsStub {
public:
    CSmsStub();
    virtual ~CSmsStub();
    virtual void stub2();
    virtual void stub3();
    virtual void responseSelect(const int &error);
    virtual void setSendSettings(const CSmsSendSettings &settings) __asm__("FUN_091a7b48");
    virtual void stub6();
    virtual void stub7();
    virtual void stub8();
    virtual void stub9();
    virtual void stub10();
    virtual void stub11();
    virtual void stub12();
    virtual void stub13();
    virtual void stub14();
    virtual void stub15();
    virtual void stub16();
    virtual void stub17();
    virtual void stub18();
    virtual void stub19();
    virtual void stub20();
    virtual void stub21();
    virtual void stub22();
    virtual void stub23();
    virtual void stub24();
    virtual void stub25();
    virtual void stub26();
    virtual void stub27();
    virtual void stub28();
    virtual void stub29();
    virtual void stub30();
    virtual void stub31();
    virtual void stub32();
    virtual void stub33();
    virtual void stub34();

private:
    int m_data[57];
};

class CSmsFolderStub {
public:
    CSmsFolderStub();
    virtual ~CSmsFolderStub();
    virtual void stub2();
    virtual void stub3();
    virtual void updateBusy(int busy);
    virtual void stub5();
    virtual void stub6();
    virtual void stub7();
    virtual void stub8();
    virtual void stub9();
    virtual void responseSendPdu(const int &error);
    virtual void responseStorePdu(const int &error);
    virtual void entryChanged(const int &change, const int &storage, const int &index, const int &status,
                              const CHBString &name, const CHBString &number);
    virtual void responseList(const int &error, const void *items);
    virtual void stub14();
    virtual void stub15();

private:
    int m_data[28];
};

class CSmsShutdownClient {
public:
    CSmsShutdownClient();
    virtual ~CSmsShutdownClient();
    virtual void stub2();
    virtual void stub3();
    virtual void setState(const int &state) __asm__("FUN_091c955c");

private:
    int m_data[28];
};

class CSmsPresentationController : public CConsoleClient,
                                   public CSmsStub,
                                   public CSmsFolderStub,
                                   public CSmsDeviceListener,
                                   public CSmsShutdownClient {
public:
    CSmsPresentationController();
    virtual ~CSmsPresentationController();
    virtual void getVersion();
    virtual void readMessage(const int &index);
    virtual void readStatusReport(const int &index);
    virtual void readPdu(const int &index);
    virtual void setRead(const int &index);
    virtual void requestSendText(const CHBString &number, const CHBString &text);
    virtual void requestSendPdu(const CHBString &data);
    virtual void requestStoreText(const CHBString &number, const CHBString &text, const int &storage);
    virtual void requestDelete(const int &index);
    virtual void requestDeleteAll(const int &storage, const int &status);
    virtual void setCenterNumber(const CHBString &number);
    virtual void setValidity(const unsigned char &validity);
    virtual void setStatusReport(const int &requested);
    virtual void setStoreOnSend(const int &store);
    virtual void requestStorePdu(const CHBString &data, const int &storage);
    virtual void requestList(const int &storage);
    virtual void requestShutdown();
    virtual void shutdownDone();
    virtual void centerNumberChanged(const CHBString &number);
    virtual void deviceReady(int device);
    virtual void selected(int valid);
    virtual void deviceDownloadFinished(int request, const CSmsStorageBuffer &storages, int valid);
    virtual void messageReceived(int device, int storage, int objectId, const void *object);
    virtual void listener4();
    virtual void messageStored(unsigned request, int valid, int device, int storage, const void *object);
    virtual void messageSent(unsigned request, bool sent, bool stored, int device, int storage, const void *objects);
    virtual void messagesDeleted(unsigned request, int valid, const void *objects);
    virtual void centerNumberSet(int request, int valid);
    virtual void deviceStatusChanged(int request, int valid, int oldDevice, int objectId, int newDevice,
                                     const void *object);
    virtual const CSmsSubmitMessage &submitMessage();
    void clear() __asm__("FUN_08962f8c");
    CSmsDeviceListener *listener() { return this; }

private:
    CSmsDeviceController *m_device;
    CSmsSubmitMessage m_submit;
    CSmsStorageBuffer m_storages;
    CSmsPresCntrlActionHandler m_actions;
    CSmsPresCntrlFSM m_fsm;
    CSmsNameResolver m_names;
    int m_indication;
    CSmsFolderMap m_folders;
    CSmsEntryList m_entries;
    int m_trigger;
    CSmsRequestMap m_requests;
    int m_shutdown;
};

inline int differs(const CHBString &a, const CHBString &b)
{
    return (a == b) ^ 1;
}

CSmsPresentationController::CSmsPresentationController()
    : m_device(0), m_actions(this), m_fsm(&m_actions), m_names(this), m_shutdown(0)
{
    CHBTrace trace(&traceConstructor);
    trace.info(sConstructorCalled);
    CStringList names;
    const CHBString *name = phoneNames;
    while (differs(*name, CHBString(nameEol))) {
        names.append(*name);
        name++;
    }
    m_device = new CSmsDeviceController(listener(), names, 0);
    if (m_device == 0)
        hbAssertFailed(102, sSourceFile);
    m_fsm.setConnections(1, 0, 0);
    m_fsm.start();
    CSmsSendSettings settings;
    settings.m_statusReport = 0;
    settings.m_storeOnSend = 1;
    CSmsValidity validity = m_submit.validity();
    validity.relativePeriod(settings.m_validity);
    CSmsStub::setSendSettings(settings);
    CSmsShutdownClient::setState(0);
    clear();
}
