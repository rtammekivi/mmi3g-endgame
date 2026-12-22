#ifndef CASWDOWNLOADCTRLDATACONTAINER_H
#define CASWDOWNLOADCTRLDATACONTAINER_H

#pragma interface

#include "CSWDeviceList.h"
#include "CSWString.h"

class CSWDeviceInfo;

class CSWObject {
public:
    virtual void v0();
    virtual void release();
};

class CSWNotifier {
public:
    virtual void v0();
    virtual void v1();
    virtual int region();
    virtual void setRegion(int region);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool isCheckDisabled();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int updateMode();
    virtual void notify(int id, int device, const CSWString &text, int flags);
};

class CSWDeviceControl {
public:
    CSWDeviceControl(void *section);
    virtual ~CSWDeviceControl();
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void requestNextBlock(int size);
    virtual void v26();
    virtual void v27();
    virtual void v28();

private:
    char m_4[164];
};

class CSWLogging {
public:
    CSWLogging(void *section);
    virtual ~CSWLogging();

private:
    char m_4[28];
};

class CSWProgress {
public:
    CSWProgress();
    virtual ~CSWProgress();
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

private:
    char m_4[8];
};

class CSWSelection {
public:
    CSWSelection();
    virtual ~CSWSelection();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

class CSWFileClient {
public:
    CSWFileClient(void *section);
    virtual ~CSWFileClient();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    bool stopTimer() __asm__("FUN_086cd604");
    void selectDevice(int device) __asm__("FUN_086cd744");
    void setHandle(int handle) __asm__("FUN_086cd7cc");

private:
    char m_4[60];
};

class CSWMediaClient {
public:
    CSWMediaClient(void *section);
    virtual ~CSWMediaClient();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();

private:
    char m_4[4];
};

class CSWMediaMonitor {
public:
    CSWMediaMonitor();
    virtual void v0();
    virtual void v1();
    virtual void setClient(CSWMediaClient *client);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void start();

private:
    char m_4[92];
};

class CSWFileAccess {
public:
    CSWFileAccess(CSWFileClient *client);
    virtual void v0();
    virtual void release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int open(int handle);

private:
    char m_4[120];
};

class CSWSemaphore {
public:
    CSWSemaphore();
    virtual void v0();
    virtual void release();

private:
    int m_4;
};

class CSWStatistics {
public:
    CSWStatistics();

private:
    char m_0[60];
};

class CASWDownloadCtrlDataContainer : public CSWDeviceControl,
                                      public CSWLogging,
                                      public CSWProgress,
                                      public CSWSelection,
                                      public CSWFileClient,
                                      public CSWMediaClient {
public:
    CASWDownloadCtrlDataContainer();
    virtual ~CASWDownloadCtrlDataContainer();
    void initialize() __asm__("FUN_08680d98");
    void cleanup(bool shutdown) __asm__("FUN_0868312c");
    CSWNotifier *notifier() __asm__("FUN_08677100");
    int dataBase() __asm__("FUN_08676c88");
    bool isMediaPresent() __asm__("FUN_0867c7d0");
    bool isNetworkPresent() __asm__("FUN_0867c80c");
    CSWString mediaName() __asm__("FUN_08676234");
    CSWString networkName() __asm__("FUN_086762cc");
    void clearTransports() __asm__("FUN_08680704");
    bool isDeviceNeededForUpdate(const CSWString &device) __asm__("FUN_086802f0");
    bool isModuleKnown(const CSWString &device, int number) __asm__("FUN_086803c4");
    void removeModule(const CSWString &name) __asm__("FUN_086804a8");
    CSWDeviceList transports() __asm__("FUN_086807d4");
    void ignoreDevice(const CSWString &device, int number) __asm__("FUN_08680988");
    void setLameClientsAsIgnoredDevices() __asm__("FUN_08680a44");
    void addModule(const CSWString &name) __asm__("FUN_08680c08");
    bool updateTransports(bool network) __asm__("FUN_08680cac");

private:
    int m_288;
    int m_292;
    CSWFileAccess *m_fileAccess;
    int m_300;
    int m_304;
    CSWFileAccess *m_files;
    CSWDeviceList m_transports;
    int m_340;
    CSWSemaphore *m_semaphore;
    int m_348;
    CSWString m_352;
    CSWString m_364;
    bool m_376;
    int m_380;
    int m_384;
    char m_388;
    short m_390;
    CSWString m_392;
    CSWString m_404;
    CSWString m_416;
    CSWDeviceList m_regions;
    CSWDeviceList m_variants;
    int m_errorLine;
    int m_488;
    CSWKeyList m_signature;
    CSWString m_512;
    short m_524;
    int m_528;
    int m_downloadDeviceCount;
    CSWString m_536;
    int m_548;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
    int m_568;
    int m_device;
    int m_576;
    int m_580;
    int m_584;
    int m_588;
    int m_592;
    int m_596;
    int m_600;
    int m_604;
    int m_608;
    int m_612;
    int m_616;
    CSWString m_incomplete;
    CSWString m_632;
    bool m_644;
    int m_648;
    int m_652;
    int m_updateMode;
    int m_660;
    CSWString m_664;
    CSWObject *m_676;
    CSWObject *m_680;
    CSWObject *m_684;
    CSWObject *m_688;
    CSWObject *m_692;
    CSWObject *m_696;
    CSWObject *m_700;
    CSWObject *m_704;
    CSWObject *m_708;
    int m_712;
    int m_716;
    int m_720;
    int m_724;
    bool m_728;
    bool m_present[3];
    CSWString m_names[3];
    int m_768;
    int m_772;
    int m_776;
    int m_sizes[3];
    CSWDeviceList m_neededDevices;
    CSWMediaMonitor *m_mediaMonitor;
    bool m_824;
    CSWIndexList m_828;
    CSWIndexList m_848;
    CSWHandleList m_868;
    CSWDeviceList m_modules;
    CSWDeviceList m_ignored;
    bool m_944;
    char m_945;
    int m_948;
    CSWString m_952;
    CSWStatistics m_964;
    int m_1024;
    int m_1028;
    int m_1032;
    int m_1036;
    int m_1040;
    int m_1044;
    int m_1048;
    int m_1052;
    int m_1056;
    CSWString m_1060;
    CSWString m_1072;
    int m_1084;
    int m_1088;
    int m_1092;
    CSWString m_1096;
    CSWString m_1108;
    CSWObject *m_1120;
};

#endif
