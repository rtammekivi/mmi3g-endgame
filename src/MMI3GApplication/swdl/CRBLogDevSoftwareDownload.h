#ifndef CRBLOGDEVSOFTWAREDOWNLOAD_H
#define CRBLOGDEVSOFTWAREDOWNLOAD_H

#pragma interface

#include "CHBString.h"

class CHBDataStream;
class CSWDataBuffer;
class CSWDataList;
class CSWString;

class CMostString {
public:
    const CHBString &value() const __asm__("FUN_08c57118");
    int set(const CHBString &value) __asm__("FUN_08c57c08");

private:
    int m_0[4];
};

class CMostInteger {
public:
    int value() const __asm__("FUN_0809d03c");

private:
    int m_0[4];
};

class CMostSize {
public:
    int value() const __asm__("FUN_0809d630");

private:
    int m_0[4];
};

class CMostUnsignedShort {
public:
    unsigned short value() const __asm__("FUN_0809d2a8");

private:
    int m_0[4];
};

class CMostStream {
public:
    const CSWDataBuffer &value() const __asm__("FUN_0809baa4");

private:
    int m_0[4];
};

class CMostFieldMask {
public:
    int isSet(int field) const __asm__("FUN_0809b520");
    void set(int field) __asm__("FUN_0809b566");

private:
    int m_0[4];
};

class CRBLogRequest {
public:
    int send() __asm__("FUN_08c6d43a");
    void addListener(void *listener) __asm__("FUN_08c6dc20");
};

class CRBLogBlockRequest : public CRBLogRequest {
public:
    int setName(const CHBString &name) __asm__("FUN_086cdbbc");
    int setNumber(unsigned char number) __asm__("FUN_086cdc08");
    int setOffset(int offset) __asm__("FUN_086cdc48");
    int setSize(int size) __asm__("FUN_086cdc8c");
    int setId(unsigned short id) __asm__("FUN_086cdcd0");
    int setFlags(unsigned char flags) __asm__("FUN_086cdd10");
    int setData(const CSWDataBuffer &data) __asm__("FUN_086cdd50");

    char m_0[1156];
};

class CRBLogFileStatus : public CRBLogRequest {
public:
    const CHBString &name() const { return m_name.value(); }
    unsigned short error() const { return m_error.value(); }
    int idle() const { return m_idle.value(); }

    char m_0[448];
    CMostUnsignedShort m_error;
    char m_464[8];
    CMostInteger m_idle;
    char m_488[32];
    CMostString m_name;
    char m_536[32];
};

class CRBLogTextRequest : public CRBLogRequest {
public:
    int setName(const CHBString &name) __asm__("FUN_086cddd0");
    int setResult(int result) __asm__("FUN_086cde10");
    int prepare() __asm__("FUN_08763430");

    char m_0[544];
};

class CRBLogStateRequest : public CRBLogRequest {
public:
    int setName(const CHBString &name) __asm__("FUN_086cde54");
    int setNumber(unsigned char number) __asm__("FUN_086cde94");
    int setState(int state) __asm__("FUN_086cded4");

    char m_0[1496];
};

class CRBLogDataRequest : public CRBLogRequest {
public:
    unsigned short error() const { return m_error.value(); }
    const CSWDataBuffer &data() const { return m_stream.value(); }
    int setHandle(int handle) __asm__("FUN_086cdfb0");
    int setSize(int size) __asm__("FUN_086ce008");
    int prepare() __asm__("FUN_087640cc");

    char m_0[480];
    CMostStream m_stream;
    char m_496[100];
    CMostUnsignedShort m_error;
    char m_612[8];
};

class CRBLogBlockStatus : public CRBLogRequest {
public:
    unsigned char kind() const { return m_kind.value(); }
    int offset() const { return m_offset.value(); }
    const CSWDataBuffer &data() const { return m_stream.value(); }
    int setHandle(int handle) __asm__("FUN_086ce060");
    int setSize(int size) __asm__("FUN_086ce0b8");
    int prepare() __asm__("FUN_087644d8");

    char m_0[432];
    CMostInteger m_kind;
    char m_448[32];
    CMostStream m_stream;
    char m_496[52];
    CMostSize m_offset;
    char m_564[512];
};

class CRBLogModuleRequest : public CRBLogRequest {
public:
    int setName(const CHBString &name) __asm__("FUN_086ce110");
    int setDevice(const CHBString &device) __asm__("FUN_086ce150");
    int setNumber(unsigned char number) __asm__("FUN_086ce190");
    int setVersion(const CHBString &version) __asm__("FUN_086ce1d0");
    int setState(const CHBString &state) __asm__("FUN_086ce210");

    char m_0[736];
};

class CRBLogRegisterRequest : public CRBLogRequest {
public:
    int setState(int state) __asm__("FUN_086ce250");
    int setInstance(unsigned short instance) __asm__("FUN_086ce294");
    int setData(const CHBDataStream &data) __asm__("FUN_086ce2d4");
    int prepare() __asm__("FUN_08764fa4");

    char m_0[680];
};

class CRBLogApplicationRequest : public CRBLogRequest {
public:
    int setName(const CHBString &name) __asm__("FUN_086ce314");
    int setDevice(const CHBString &device) __asm__("FUN_086ce36c");
    int setNumber(unsigned char number) __asm__("FUN_086ce3c4");
    int setVersion(const CHBString &version) __asm__("FUN_086ce41c");
    int prepare() __asm__("FUN_08765488");

    char m_0[332];
    CMostFieldMask m_changed;
    char m_348[108];
    CMostString m_device;
    char m_472[80];
    CMostString m_version;
    char m_568[128];
};

class CRBLogResultRequest : public CRBLogRequest {
public:
    int setName(const CHBString &name) __asm__("FUN_086ce474");
    int setDevice(const CHBString &device) __asm__("FUN_086ce4cc");
    int setNumber(unsigned char number) __asm__("FUN_086ce524");
    int setResult(int result) __asm__("FUN_086ce57c");
    int prepare() __asm__("FUN_0876595c");

    char m_0[332];
    CMostFieldMask m_changed;
    char m_348[132];
    CMostString m_device;
    char m_496[672];
};

class CRBLogTrainRequest : public CRBLogRequest {
public:
    int setReceiver(int receiver) __asm__("FUN_086ce614");
    int setName(const CHBString &name) __asm__("FUN_086ce658");

    char m_0[604];
};

class CRBLogModeAttribute : public CRBLogRequest {
public:
    unsigned short receiver() const { return m_receiver.value(); }

    char m_0[448];
    CMostUnsignedShort m_receiver;
    char m_464[8];
    CMostInteger m_mode;
};

class CRBLogPhaseAttribute : public CRBLogRequest {
public:
    char m_0[448];
    CMostInteger m_phase;
};

class CRBLogProgressAttribute : public CRBLogRequest {
public:
    char m_0[432];
    CMostInteger m_kind;
    char m_448[200];
    CMostSize m_progress;
};

class CRBLogStreamAttribute : public CRBLogRequest {
public:
    char m_0[480];
    CMostStream m_stream;
    char m_496[52];
    CMostSize m_size;
};

class CRBLogDevFblock {
public:
    CRBLogRequest *version() __asm__("FUN_08766530");
    CRBLogRequest *status() __asm__("FUN_08766544");
    CRBLogModeAttribute *mode() __asm__("FUN_08766558");
    CRBLogPhaseAttribute *phase() __asm__("FUN_0876656c");
    CRBLogRequest *device() __asm__("FUN_0876651c");
    CRBLogStreamAttribute *dataStatus() __asm__("FUN_08766594");
    CRBLogStreamAttribute *blockStatus() __asm__("FUN_087665a8");
    CRBLogRequest *module() __asm__("FUN_087665bc");
    CRBLogRequest *application() __asm__("FUN_087665d0");
    CRBLogProgressAttribute *progress() __asm__("FUN_087665e4");

    char m_0[1156];
    CRBLogBlockRequest m_block;
    CRBLogFileStatus m_file;
    CRBLogTextRequest m_text;
    CRBLogStateRequest m_state;
    CRBLogDataRequest m_data;
    CRBLogBlockStatus m_blockStatus;
    CRBLogModuleRequest m_module;
    CRBLogRegisterRequest m_registration;
    CRBLogApplicationRequest m_application;
    CRBLogResultRequest m_result;
    CRBLogTrainRequest m_train;
};

class CRBLogDevHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void onStart();
    virtual void onStop();
    virtual void v4();
    virtual void onModeCleared();
    virtual void onIdle();
    virtual void onStopped();
    virtual void onModeDenied();
    virtual void onFinished();
    virtual void onStarted();
    virtual void onStoppedByUser();
    virtual void onPrepare();
    virtual void onDownload();
    virtual int onVerify();
    virtual void onActivate();
    virtual void onCheck();
    virtual void v17();
    virtual void onProgress(unsigned char kind, int progress);
    virtual void onDataStatus(int handle, int error);
    virtual void onBlockStatus(int handle, int error, int size);
    virtual void v21();
    virtual void v22();
    virtual void onAcknowledge();
};

class CRBLogDevEventData {
public:
    unsigned short code() const { return m_code; }

    int m_kind;
    short m_4;
    unsigned short m_code;
};

class CRBLogDevEvent {
public:
    char m_0[20];
    CRBLogDevEventData m_data;
};

class CRBLogDevSoftwareDownload {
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void onModeStatus();
    virtual void onPhaseStatus();
    virtual void onProgressStatus();
    virtual void onFileStatus();
    virtual void onTextResult();
    virtual void onStateResult();
    virtual void onDataResult();
    virtual void onBlockResult();
    virtual void onModuleResult();
    virtual void onTrainResult();
    virtual void onDeviceStatus();
    bool sendBlock(const CSWString &name, int number, int offset, int size, int id, int flags,
                   const CSWDataList &data) __asm__("FUN_086cfcc4");
    void readFile(CSWString &name, int &error, int &idle) __asm__("FUN_086ce84c");
    bool sendText(const CSWString &name, int result) __asm__("FUN_086ce8ec");
    bool sendState(const CSWString &name, int number, int state) __asm__("FUN_086ce9b8");
    bool sendModule(const CSWString &name, const CSWString &device, int number, const CSWString &version,
                    const CSWString &state) __asm__("FUN_086cea50");
    bool sendApplication(const CSWString &name, const CSWString &device, int number, const CSWString &version)
        __asm__("FUN_086ceb84");
    bool sendResult(const CSWString &name, const CSWString &device, int number, int result) __asm__("FUN_086cecb0");
    bool registerDevice() __asm__("FUN_086ce6a4");
    bool requestData(int handle, int size) __asm__("FUN_086cee7c");
    void readData(int &error, CSWDataList &data) __asm__("FUN_086ceef8");
    bool requestBlock(int handle, int size) __asm__("FUN_086cef7c");
    void readBlock(unsigned char &kind, int &offset, CSWDataList &data) __asm__("FUN_086ceff8");
    bool sendTrain(int receiver, const CSWString &name) __asm__("FUN_086cf094");
    void processStatus(CRBLogDevEvent *event) __asm__("FUN_086cf30c");
    void processAcknowledge(CRBLogDevEvent *event) __asm__("FUN_086cf378");
    void processResult(CRBLogDevEvent *event) __asm__("FUN_086cf3d4");
    void processError(CRBLogDevEvent *event) __asm__("FUN_086cf454");
    void subscribe() __asm__("FUN_086cf4c0");
    void processEvent(CRBLogDevEvent *event) __asm__("FUN_086cf600");
    void reportMode() __asm__("FUN_086cf6e8");
    void reportPhase() __asm__("FUN_086cf798");
    void reportProgress() __asm__("FUN_086cf8b0");
    void reportDataStatus() __asm__("FUN_086cf960");
    void reportBlockStatus() __asm__("FUN_086cf9cc");

private:
    char m_4[88];
    CRBLogDevFblock *m_fblock;
    int m_96;
    CRBLogDevHandler *m_handler;
    int m_isSubscribed;
    int m_isRunning;
    int m_isSubsystemReady;
    int m_isOnOffReady;
    int m_instance;
};

#endif
