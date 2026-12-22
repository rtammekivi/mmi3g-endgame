#ifndef CRBLOGDEVCTRLSOFTWAREDOWNLOAD_H
#define CRBLOGDEVCTRLSOFTWAREDOWNLOAD_H

#pragma interface

#include "CHBString.h"
#include "CSGMostSubsystemClientBase.h"
#include "CSGOnOffClientBase.h"

class CSWDataList;
class CSWNotification;
class CSWString;
class CRBLogFblock;

class CRBLogMessageClient {
public:
    CRBLogMessageClient();
    virtual ~CRBLogMessageClient();
    virtual void onNotification(CSWNotification *message) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CRBLogSoftwareDownload {
public:
    CRBLogSoftwareDownload();
    virtual ~CRBLogSoftwareDownload();
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
};

class CRBLogDownloadHandler {
public:
    void start() __asm__("FUN_08634ea0");
    void stop() __asm__("FUN_08634ebe");
};

class CRBLogDevCtrlSoftwareDownload : public CRBLogMessageClient,
                                      public CRBLogSoftwareDownload,
                                      public CHBClient_093d6fb8,
                                      public CSGOnOffClientBase,
                                      public CSGMostSubsystemClientBase {
public:
    CRBLogDevCtrlSoftwareDownload(CRBLogDownloadHandler *handler, unsigned instance);
    virtual ~CRBLogDevCtrlSoftwareDownload();
    virtual void onNotification(CSWNotification *message) __asm__("FUN_0869a6ac");
    virtual void onMessage(CHBMessage *message) __asm__("FUN_0869a72c");
    virtual void readTrain(CSWString &name) __asm__("FUN_08699184");
    virtual void readBlock(CSWString &name, int &device, int &number, int &size, int &offset, int &flags, CSWDataList &data) __asm__("FUN_086991dc");
    virtual void v6() __asm__("FUN_086992d8");
    virtual void v7() __asm__("FUN_0869930c");
    virtual void v8() __asm__("FUN_08699350");
    virtual bool replyFile(const CSWString &name, int error, int idle, int request) __asm__("FUN_086993c0");
    virtual void sendFile(int receiver) __asm__("FUN_08699464");
    virtual void v11() __asm__("FUN_086994a8");
    virtual void v12() __asm__("FUN_08699518");
    virtual void v13() __asm__("FUN_08699590");
    virtual void v14() __asm__("FUN_086995c4");
    virtual void v15() __asm__("FUN_08699608");
    virtual void v16() __asm__("FUN_08699678");
    virtual void readModule(CSWString &name, CSWString &device, int &number, CSWString &version, CSWString &state) __asm__("FUN_08699704");
    virtual void v18() __asm__("FUN_086997e0");
    virtual void v19() __asm__("FUN_08699844");
    virtual void v20() __asm__("FUN_08699888");
    virtual void v21() __asm__("FUN_086998f8");
    virtual void readApplication(CSWString &name, CSWString &device, int &number, CSWString &version) __asm__("FUN_08699914");
    virtual void v23() __asm__("FUN_086999d0");
    virtual void v24() __asm__("FUN_08699a8c");
    virtual void v25() __asm__("FUN_08699a4c");
    virtual void v26() __asm__("FUN_08699afc");
    virtual void readResult(CSWString &name, CSWString &device, int &number, int &result) __asm__("FUN_08699b18");
    virtual void v28() __asm__("FUN_08699bc8");
    virtual void v29() __asm__("FUN_08699c84");
    virtual void v30() __asm__("FUN_08699c44");
    virtual void v31() __asm__("FUN_08699cf4");
    virtual void v32() __asm__("FUN_08699d28");
    virtual void v33() __asm__("FUN_08699d8c");
    virtual void v34() __asm__("FUN_08699dfc");
    virtual void v35() __asm__("FUN_08699e18");
    virtual bool sendData(int receiver, int error, const CSWDataList &data, int request) __asm__("FUN_0869ac30");
    virtual void v37() __asm__("FUN_08699eac");
    virtual void v38() __asm__("FUN_08699e6c");
    virtual void v39() __asm__("FUN_08699f1c");
    virtual void v40() __asm__("FUN_08699f38");
    virtual bool sendBlock(int receiver, int kind, int offset, const CSWDataList &data, int request) __asm__("FUN_0869ab4c");
    virtual void v42() __asm__("FUN_08699fcc");
    virtual void v43() __asm__("FUN_08699f8c");
    virtual void v44() __asm__("FUN_0869a03c");
    virtual void v45() __asm__("FUN_0869a0b4");
    virtual void v46() __asm__("FUN_0869a124");
    virtual void v47() __asm__("FUN_0869a158");
    virtual void v48() __asm__("FUN_0869a19c");
    virtual void v49() __asm__("FUN_0869a1d0");
    virtual void v50() __asm__("FUN_0869a240");
    virtual void v51() __asm__("FUN_0869a274");
    virtual void v52() __asm__("FUN_0869a2a8");
    virtual void v53() __asm__("FUN_0869a2ec");
    virtual void v54() __asm__("FUN_0869a35c");
    virtual bool replyReceiver(int receiver, int error) __asm__("FUN_0869a390");
    virtual void v56() __asm__("FUN_0869a3f0");
    virtual void v57() __asm__("FUN_0869a460");
    virtual void v58() __asm__("FUN_0869a494");
    virtual int vf11() __asm__("FUN_0869a504");
    virtual int vf3() __asm__("FUN_0869a560");

private:
    void subscribe() __asm__("FUN_0869a5a0");
    void replyBroadcast(CSWNotification *message) __asm__("FUN_0869a5e8");

    CRBLogFblock *m_fblock;
    int m_96;
    CRBLogDownloadHandler *m_handler;
    int m_running;
    int m_subsystemReady;
    int m_onOffReady;
};

#endif
