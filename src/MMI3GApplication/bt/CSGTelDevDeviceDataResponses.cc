/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CStorageList {
public:
    int size() const { return m_count; }

private:
    int m_count;
    void *m_items;
};

class CDeviceDataObject {
public:
    virtual void v0();
    virtual void v1();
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
    virtual void v25();
    virtual int resultCode(int result, int error) const;

private:
    int m_4[4];
};

class CDeviceDataStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void onDownloadState(int state);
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
    virtual void availableStoragesResponse(const int &result, const CStorageList &types, const CStorageList &devices);
    virtual void supportedStoragesResponse(const int &result, const CStorageList &types);
    virtual void downloadResponse(const int &result, const CStorageList &types, const int &handle);
    virtual void switchResponse(const int &result, const CStorageList &devices);
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void authenticateResponse(const int &service, const int &result);

private:
    int m_4[71];
};

class CSGTelDevDeviceData : public CDeviceDataObject, public CDeviceDataStub {
public:
    void Resp_GetAvailableStorages(const CStorageList &types, const CStorageList &devices, const int &result, int error)
        __asm__("FUN_084bd028");
    void Resp_GetSupportedStorages(const CStorageList &types, const CStorageList &devices, const int &result, int error)
        __asm__("FUN_084bd12c");
    void Resp_Download(const CStorageList &types, const int &handle, const int &result, int error) __asm__("FUN_084bd2b4");
    void Resp_Switch(const CStorageList &devices, const int &result, int error) __asm__("FUN_084bd3d8");
    void Resp_Authenticate(const int &service, const int &result, int error) __asm__("FUN_084bd86c");

private:
    int m_downloadHandle;
};

extern const CHBTraceInfo traceDeviceData __asm__("d_09cde298");
extern const int sNoDownload __asm__("d_09931fc8");
extern const char s_09537d20[] __asm__("s_09537d20");
extern const char s_09537dcc[] __asm__("s_09537dcc");
extern const char s_09537eb0[] __asm__("s_09537eb0");
extern const char s_09537f48[] __asm__("s_09537f48");
extern const char s_095381d0[] __asm__("s_095381d0");

void CSGTelDevDeviceData::Resp_GetAvailableStorages(const CStorageList &types, const CStorageList &devices,
                                                    const int &result, int error)
{
    CHBTrace trace(&traceDeviceData);
    trace.info(s_09537d20, types.size(), devices.size(), result, error);
    availableStoragesResponse(resultCode(result, error), types, devices);
}

void CSGTelDevDeviceData::Resp_GetSupportedStorages(const CStorageList &types, const CStorageList &devices,
                                                    const int &result, int error)
{
    CHBTrace trace(&traceDeviceData);
    trace.info(s_09537dcc, types.size(), devices.size(), result, error);
    supportedStoragesResponse(resultCode(result, error), types);
}

void CSGTelDevDeviceData::Resp_Download(const CStorageList &types, const int &handle, const int &result, int error)
{
    CHBTrace trace(&traceDeviceData);
    trace.info(s_09537eb0, types.size(), result, error);
    m_downloadHandle = sNoDownload;
    onDownloadState(0);
    downloadResponse(resultCode(result, error), types, handle);
}

void CSGTelDevDeviceData::Resp_Switch(const CStorageList &devices, const int &result, int error)
{
    CHBTrace trace(&traceDeviceData);
    trace.info(s_09537f48, devices.size(), result, error);
    switchResponse(resultCode(result, error), devices);
}

void CSGTelDevDeviceData::Resp_Authenticate(const int &service, const int &result, int error)
{
    CHBTrace trace(&traceDeviceData);
    trace.info(s_095381d0, service, result, error);
    authenticateResponse(service, resultCode(result, error));
}
