/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN25CSPHPersistenceClientBaseC2EPv=0x08718948 _ZN25CSPHPersistenceClientBaseD2Ev=0x087189b4 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN17CBTPasskeyRequestC1Ev=0x08807614 _ZN17CBTPasskeyRequestD1Ev=0x0880762c _ZN11CHandleListD1Ev=0x080728e0 _ZN11CHandleListC1Ev=0x08099b5c _ZN19CSPHPersistenceDataC1Ei=0x08386b84 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 _ZTV11CBthsCradle=0x0964a370 _ZN11CBthsCradleC1EP18CBluetoothPresCtrl=0x08807c3c _ZN11CBthsCradleD1Ev=0x08807ba0 _ZN11CBthsCradleD0Ev=0x08807ae4 _ZThn16_N11CBthsCradle15responseReadIntEixiRKi=0x08807988 memset=0x0804b7cc sprintf=0x0804bf58 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum { UPD_ID_PERSISTENCE_READ_INT = 0x80000001 };
enum { KEY_VBATT = 0x300003, KEY_ONOFF_CONNECTED_HUC_BTHS = 0x300007 };
enum { NAMESPACE_ONOFF = 3 };
enum { MEASSUREMENT_HUC = 1, MEASSUREMENT_BATT = 2 };
enum { AUTOPAIRING_IDLE = 0, AUTOPAIRING_MEASSUREMENT = 1, AUTOPAIRING_RUNNING = 2 };
enum { IOCTRL_HUC = 3, IOCTRL_ON_PULSE = 4, IOCTRL_START = 5, IOCTRL_DATAGRAM = 6 };
enum { DATAGRAM_SIZE = 18 };
enum { EPSILON = 4 };

extern const CHBTraceInfo traceRequestBthsAutopairing __asm__("d_09cfbd64");
extern const CHBTraceInfo traceStartAutopairing __asm__("d_09cfbd58");
extern const CHBTraceInfo traceStopAutopairing __asm__("d_09cfbd4c");
extern const CHBTraceInfo traceOnBthsConnected __asm__("d_09cfbd40");
extern const CHBTraceInfo traceOnPasskeyReq __asm__("d_09cfbd34");
extern const CHBTraceInfo traceOnPasskeyResp __asm__("d_09cfbd28");
extern const CHBTraceInfo traceProcessEventTimer __asm__("d_09cfbd1c");
extern const CHBTraceInfo traceRequestCradleCount __asm__("d_09cfbd10");
extern const CHBTraceInfo traceRequestBthsInCradleCount __asm__("d_09cfbd04");
extern const CHBTraceInfo traceRequestMeassurement __asm__("d_09cfbcf8");
extern const CHBTraceInfo traceResponseMeassurement __asm__("d_09cfbcec");
extern const CHBTraceInfo traceResponseVBatt __asm__("d_09cfbce0");
extern const CHBTraceInfo traceResponseCradleCount __asm__("d_09cfbcd4");
extern const CHBTraceInfo traceMeassurementFsm __asm__("d_09cfbcc8");
extern const CHBTraceInfo traceSwitchOn __asm__("d_09cfbcbc");
extern const CHBTraceInfo traceGetCounts __asm__("d_09cfbcb0");

extern const char sourceFileCradle[] __asm__("s_0964a44c");
extern const char strEmpty[] __asm__("d_0964a4e8");
extern const char strPersistencePresCtrl[] __asm__("s_0964a5c4");
extern const char msgPasskeyReq[] __asm__("s_0964a45c");
extern const char msgGetCounts[] __asm__("s_0964a57c");
extern const char msgResponseUnexpected[] __asm__("s_0964abe8");
extern const char msgResponseItem[] __asm__("s_0964ac48");
extern const char msgResponseAd[] __asm__("s_0964ac4c");
extern const char msgResponseAdIndex[] __asm__("s_0964ac84");
extern const char msgPasskeyReqNotRunning[] __asm__("s_0964a4a8");
extern const char msgSwitchOn[] __asm__("s_0964a5d8");
extern const char msgMeassurementTimer[] __asm__("s_0964a608");
extern const char msgMeassurementRead[] __asm__("s_0964a648");
extern const char msgPairingRunning[] __asm__("s_0964a6ac");
extern const char msgVBatt[] __asm__("s_0964ab64");
extern const char msgVBattUnexpected[] __asm__("s_0964ab8c");
extern const char msgBthsConnected[] __asm__("s_0964acb4");
extern const char msgEventExpired[] __asm__("s_0964ad78");
extern const char msgEventMeassurement[] __asm__("s_0964adb0");
extern const char msgEventRetrail[] __asm__("s_0964adf8");
extern const char msgRequestAutopairing[] __asm__("s_0964ae28");

bool CBthsCradle::isAutopairingRunning()
{
    return mAutopairingState != AUTOPAIRING_IDLE;
}

class CSPHIOControllerBroker {
public:
    void requestIoctrl(int type, int id, int command, const CSPHPersistenceData &data) __asm__("FUN_09181874");
};

void CSPHIOControllerClientBase::requestIoctrl(int type, int id, int command, const CSPHPersistenceData &data)
{
    CSPHIOControllerBroker *broker = (CSPHIOControllerBroker *)m_20[0];
    if (!broker)
        hbAssertFailed(187, sourceFileCradle);
    else
        broker->requestIoctrl(type, id, command, data);
}

CBTPasskeyRequest::CBTPasskeyRequest()
{
}

const CBTPasskeyRequest *CBthsCradle::onPasskeyReq(const CHBString &address)
{
    CHBTrace trace(&traceOnPasskeyReq);
    trace.info(msgPasskeyReq, address.c_str(), mCurrentPasskeyReq.address.c_str(),
               mPendingPasskeyReq.address.c_str());
    if (!mAutopairingState) {
        trace.error(msgPasskeyReqNotRunning);
        mCurrentPasskeyReq.address = strEmpty;
        mPendingPasskeyReq.address = strEmpty;
        return 0;
    }
    if (mCurrentPasskeyReq.address.isEmpty()) {
        mCurrentPasskeyReq.address = address;
        mCurrentPasskeyReq.passkey = mPassKey;
        return &mCurrentPasskeyReq;
    }
    mPendingPasskeyReq.address = address;
    mPendingPasskeyReq.passkey = mPassKey;
    return 0;
}

void CBthsCradle::responseReadInt(int nameSpace, long long key, int value, const int &error)
{
    if (nameSpace == NAMESPACE_ONOFF && error == 0) {
        if (key == KEY_VBATT)
            responseVBatt(value);
        else if (key == KEY_ONOFF_CONNECTED_HUC_BTHS)
            responseCradleCount(value);
    }
}

unsigned CBthsCradle::difference(unsigned a, unsigned b)
{
    return a > b ? a - b : b - a;
}

CBthsCradle::~CBthsCradle()
{
}

CBthsCradle::CBthsCradle(CBluetoothPresCtrl *presCtrl)
    : CSPHPersistenceClientBase((void *)strPersistencePresCtrl), m_presCtrl(presCtrl), mTimerCradle(this),
      mCountExpected(0), mRetrailCounter(0), mMeassurementCounter(0), mSequence(0), mIsMeassurementRunning(0),
      mTimerRunning(0), mAutopairingState(AUTOPAIRING_IDLE), mWaitForPowerUp(0), mCradleCount(0), mBthsCount(0)
{
    request(UPD_ID_PERSISTENCE_READ_INT, true);
}

void CBthsCradle::switchOn()
{
    CHBTrace trace(&traceSwitchOn);
    CSPHPersistenceData data(DATAGRAM_SIZE);
    trace.info(msgSwitchOn);
    m_presCtrl->requestIoctrl(IOCTRL_HUC, 1, IOCTRL_ON_PULSE, data);
}

void CBthsCradle::requestMeassurement(unsigned mask)
{
    CHBTrace trace(&traceRequestMeassurement);
    unsigned char unused[16];
    if (mIsMeassurementRunning == 0) {
        mRetrailCounter = 0;
        mMeassurementCounter = 0;
    }
    trace.error(msgMeassurementTimer, 5000);
    mTimerCradle.start(5000, 1);
    mTimerRunning = 1;
    if (mask == 0 || (mask & MEASSUREMENT_HUC)) {
        mIsMeassurementRunning |= MEASSUREMENT_HUC;
        trace.info(msgMeassurementRead);
        requestReadInt(NAMESPACE_ONOFF, KEY_ONOFF_CONNECTED_HUC_BTHS);
    }
}

int CBthsCradle::addAutopairingRequest(int handle)
{
    mAutopairingRequests.append(handle);
    return 0;
}

void CBthsCradle::getBthsInCradleCount(int handle)
{
    CHBTrace trace(&traceRequestBthsInCradleCount);
    if (mAutopairingState) {
        trace.info(msgPairingRunning);
        m_presCtrl->responseGetBthsInCradleCount(handle, mBthsCount);
    } else {
        mBthsCountRequests.append(handle);
        if (mIsMeassurementRunning == 0)
            requestMeassurement(0);
    }
}

void CBthsCradle::getCradleCount(int handle)
{
    CHBTrace trace(&traceRequestCradleCount);
    if (mAutopairingState) {
        trace.info(msgPairingRunning);
        m_presCtrl->responseGetCradleCount(handle, mCradleCount);
    } else {
        mCradleCountRequests.append(handle);
        if (mIsMeassurementRunning == 0)
            requestMeassurement(0);
    }
}

void CBthsCradle::responseVBatt(unsigned value)
{
    CHBTrace trace(&traceResponseVBatt);
    trace.info(msgVBatt, value);
    int unexpected = (mIsMeassurementRunning & MEASSUREMENT_BATT) == 0;
    if (unexpected) {
        trace.error(msgVBattUnexpected);
    } else {
        mIsMeassurementRunning &= ~MEASSUREMENT_BATT;
        mVBatt = value;
        meassurementFsm();
    }
}

void CBthsCradle::onBthsConnected(const CHBString &address, unsigned short connectedBths)
{
    CHBTrace trace(&traceOnBthsConnected);
    if (mAutopairingState) {
        mConnectedBths = connectedBths;
        trace.info(msgBthsConnected, address.c_str(), connectedBths, mCountExpected);
        if (mConnectedBths >= mCountExpected)
            onIoctrlError();
    }
}

void CBthsCradle::processEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceProcessEventTimer);
    if (*event.timer == mTimerCradle) {
        if (!mTimerRunning)
            return;
        trace.error(msgEventExpired);
        if (mWaitForPowerUp) {
            mWaitForPowerUp = 0;
            startAutopairing();
        } else if (mIsMeassurementRunning != 0) {
            trace.error(msgEventMeassurement);
            if (mRetrailCounter++ >= 5) {
                onIoctrlError();
            } else {
                trace.info(msgEventRetrail, mRetrailCounter);
                requestMeassurement(mIsMeassurementRunning);
            }
        } else if (mRetrailCounter++ >= 7 || !mAutopairingState) {
            onIoctrlError();
        } else {
            trace.info(msgEventRetrail, mRetrailCounter);
            startAutopairing();
        }
    }
}

int CBthsCradle::requestBthsAutopairing(int handle, const char *address, const char *passkey, unsigned short connected)
{
    CHBTrace trace(&traceRequestBthsAutopairing);
    trace.info(msgRequestAutopairing, handle, address, passkey, connected);
    int invalid = address == 0 || passkey == 0;
    if (invalid) {
        onIoctrlError();
        return 2;
    }
    mAutopairingRequests.append(handle);
    if (mAutopairingState != AUTOPAIRING_IDLE)
        return 0;
    mAutopairingState = AUTOPAIRING_MEASSUREMENT;
    mBtDevAddress = address;
    mPassKey = passkey;
    mConnectedBths = connected;
    mRetrailCounter = 0;
    mCurrentPasskeyReq.address = strEmpty;
    mPendingPasskeyReq.address = strEmpty;
    if (mIsMeassurementRunning == 0)
        requestMeassurement(0);
    return 0;
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char nameRequestBthsAutopairing[] __asm__("s_0964ae8c");
extern const char nameStartAutopairing[] __asm__("s_0964aed4");
extern const char nameStopAutopairing[] __asm__("s_0964af14");
extern const char nameOnBthsConnected[] __asm__("s_0964af54");
extern const char nameOnPasskeyReq[] __asm__("s_0964af94");
extern const char nameOnPasskeyResp[] __asm__("s_0964afd0");
extern const char nameProcessEventTimer[] __asm__("s_0964b010");
extern const char nameRequestCradleCount[] __asm__("s_0964b054");
extern const char nameRequestBthsInCradleCount[] __asm__("s_0964b098");
extern const char nameRequestMeassurement[] __asm__("s_0964b0e0");
extern const char nameResponseMeassurement[] __asm__("s_0964b124");
extern const char nameResponseVBatt[] __asm__("s_0964b168");
extern const char nameResponseCradleCount[] __asm__("s_0964b1a8");
extern const char nameMeassurementFsm[] __asm__("s_0964b1ec");
extern const char nameSwitchOn[] __asm__("s_0964b22c");
extern const char nameGetCounts[] __asm__("s_0964b264");
void staticInit(int initialize, int priority) __asm__("FUN_08808b18");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceRequestBthsAutopairing, nameRequestBthsAutopairing);
    if (int c = g)
        traceInfoInit(&traceStartAutopairing, nameStartAutopairing);
    if (int c = g)
        traceInfoInit(&traceStopAutopairing, nameStopAutopairing);
    if (int c = g)
        traceInfoInit(&traceOnBthsConnected, nameOnBthsConnected);
    if (int c = g)
        traceInfoInit(&traceOnPasskeyReq, nameOnPasskeyReq);
    if (int c = g)
        traceInfoInit(&traceOnPasskeyResp, nameOnPasskeyResp);
    if (int c = g)
        traceInfoInit(&traceProcessEventTimer, nameProcessEventTimer);
    if (int c = g)
        traceInfoInit(&traceRequestCradleCount, nameRequestCradleCount);
    if (int c = g)
        traceInfoInit(&traceRequestBthsInCradleCount, nameRequestBthsInCradleCount);
    if (int c = g)
        traceInfoInit(&traceRequestMeassurement, nameRequestMeassurement);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceResponseMeassurement, nameResponseMeassurement);
    if (int c = g)
        traceInfoInit(&traceResponseVBatt, nameResponseVBatt);
    if (int c = g)
        traceInfoInit(&traceResponseCradleCount, nameResponseCradleCount);
    if (int c = g)
        traceInfoInit(&traceMeassurementFsm, nameMeassurementFsm);
    if (int c = g)
        traceInfoInit(&traceSwitchOn, nameSwitchOn);
    if (int c = g)
        traceInfoInit(&traceGetCounts, nameGetCounts);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceGetCounts);
    if (int c = g)
        traceInfoFini(&traceSwitchOn);
    if (int c = g)
        traceInfoFini(&traceMeassurementFsm);
    if (int c = g)
        traceInfoFini(&traceResponseCradleCount);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceResponseVBatt);
    if (int c = g)
        traceInfoFini(&traceResponseMeassurement);
    if (int c = g)
        traceInfoFini(&traceRequestMeassurement);
    if (int c = g)
        traceInfoFini(&traceRequestBthsInCradleCount);
    if (int c = g)
        traceInfoFini(&traceRequestCradleCount);
    if (int c = g)
        traceInfoFini(&traceProcessEventTimer);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceOnPasskeyResp);
    if (int c = g)
        traceInfoFini(&traceOnPasskeyReq);
    if (int c = g)
        traceInfoFini(&traceOnBthsConnected);
    if (int c = g)
        traceInfoFini(&traceStopAutopairing);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceStartAutopairing);
    if (int c = g)
        traceInfoFini(&traceRequestBthsAutopairing);
}

extern "C" {
void *memset(void *, int, unsigned);
int sprintf(char *, const char *, ...);
}

extern const char msgPasskeyResp[] __asm__("s_0964a4ec");
extern const char msgPasskeyRespNotRunning[] __asm__("s_0964a53c");
extern const char msgStopTimer[] __asm__("s_0964a6e4");
extern const char msgStopStillRunning[] __asm__("s_0964a71c");
extern const char msgStopCradleCount[] __asm__("s_0964a768");
extern const char msgStopBthsCount[] __asm__("s_0964a7c0");
extern const char msgFsmRunning[] __asm__("s_0964a81c");
extern const char msgFsmStopTimer[] __asm__("s_0964a858");
extern const char msgFsmStillRunning[] __asm__("s_0964a890");
extern const char msgFsmCounts[] __asm__("s_0964a8dc");
extern const char msgFsmCradleCount[] __asm__("s_0964a918");
extern const char msgFsmBthsCount[] __asm__("s_0964a970");
extern const char msgFsmConnected[] __asm__("s_0964a9cc");
extern const char msgFsmWait[] __asm__("s_0964aa0c");
extern const char msgFsmStartTimer[] __asm__("s_0964aa50");
extern const char msgCradleCount[] __asm__("s_0964aa90");
extern const char msgCradleCountUnexpected[] __asm__("s_0964aac0");
extern const char msgCradleCountShortCut[] __asm__("s_0964ab20");
extern const char msgStartTimer[] __asm__("s_0964acfc");
extern const char msgStartByte[] __asm__("s_0964ad38");
extern const char msgStartDatagram[] __asm__("s_0964ad40");

void hbSleep(int ms) __asm__("FUN_08080784");

static inline int cradleAddrMore(const char *text, unsigned char index)
{
    return *text && index;
}

void CBthsCradle::parseAddress(const char *text, unsigned char *out)
{
    unsigned char value = 0;
    unsigned char index = 6;
    while (cradleAddrMore(text, index)) {
        if (*text >= '0' && *text <= '9') {
            value = value * 16 + *text - '0';
        } else if (*text >= 'A' && *text <= 'F') {
            value = value * 16 + *text - 'A' + 10;
        } else if (*text >= 'a' && *text <= 'f') {
            value = value * 16 + *text - 'a' + 10;
        } else {
            out[--index] = value;
            value = 0;
        }
        text++;
    }
    if (index == 1)
        out[0] = value;
}

int CBthsCradle::parseHex(const char *text, int count, unsigned char *out)
{
    int ret = 0;
    for (int i = 0; i < count; i++) {
        if (*text >= '0' && *text <= '9')
            *out = ((*text - '0') & 15) * 16;
        else if (*text >= 'A' && *text <= 'F')
            *out = ((*text - 'A' + 10) & 15) * 16;
        else
            ret = 4;
        text++;
        if (*text >= '0' && *text <= '9')
            *out++ += (*text - '0') & 15;
        else if (*text >= 'A' && *text <= 'F')
            *out++ += (*text - 'A' + 10) & 15;
        else
            ret = 4;
        text++;
    }
    return ret;
}

int CBthsCradle::getCounts(unsigned adHuc, unsigned vBatt)
{
    int count = 5;
    vBatt -= 3;
    {
        CHBTrace trace(&traceGetCounts);
        unsigned vHuc = adHuc * 330000 / 255;
        unsigned value = vHuc / vBatt;
        if (value <= 2162) {
            if (value > 1219)
                count = 0;
            if (value > 1313)
                count = 1;
            if (value > 1426)
                count = 2;
            if (value > 1582)
                count = 3;
            if (value > 1795)
                count = 4;
        }
        trace.info(msgGetCounts, adHuc, vHuc, vBatt, value, count);
    }
    return count;
}

const CBTPasskeyRequest *CBthsCradle::onPasskeyResp(const CHBString &address)
{
    CHBTrace trace(&traceOnPasskeyResp);
    trace.info(msgPasskeyResp, address.c_str(), mCurrentPasskeyReq.address.c_str(),
               mPendingPasskeyReq.address.c_str());
    if (!mAutopairingState) {
        trace.error(msgPasskeyRespNotRunning);
        mCurrentPasskeyReq.address = strEmpty;
        mPendingPasskeyReq.address = strEmpty;
        return 0;
    }
    if (mCurrentPasskeyReq.address == address) {
        if (mPendingPasskeyReq.address.isEmpty()) {
            mCurrentPasskeyReq.address = strEmpty;
        } else {
            mCurrentPasskeyReq = mPendingPasskeyReq;
            mPendingPasskeyReq.address = strEmpty;
            return &mCurrentPasskeyReq;
        }
    }
    return 0;
}

void CBthsCradle::onIoctrlError()
{
    CHBTrace trace(&traceStopAutopairing);
    int i;
    mIsMeassurementRunning = 0;
    trace.error(msgStopTimer);
    mTimerCradle.stop();
    mTimerRunning = 0;
    if (mTimerCradle.isActive())
        trace.error(msgStopStillRunning);
    mPassKey = strEmpty;
    if (mAutopairingState) {
        m_presCtrl->onFinishedBthsAutopairing();
        for (i = 0; i < mAutopairingRequests.count(); i++) {
            int &handle = mAutopairingRequests[i];
            m_presCtrl->responseBthsAutopairing(handle);
        }
        mAutopairingRequests.resize(0, 0);
        mAutopairingState = AUTOPAIRING_IDLE;
    }
    for (i = 0; i < mCradleCountRequests.count(); i++) {
        trace.info(msgStopCradleCount, mCradleCountRequests[i], mCradleCount);
        int &handle = mCradleCountRequests[i];
        m_presCtrl->responseGetCradleCount(handle, mCradleCount);
    }
    if (mCradleCountRequests.count())
        mCradleCountRequests.resize(0, 0);
    for (i = 0; i < mBthsCountRequests.count(); i++) {
        trace.info(msgStopBthsCount, mBthsCountRequests[i], mBthsCount);
        int &handle = mBthsCountRequests[i];
        m_presCtrl->responseGetBthsInCradleCount(handle, mBthsCount);
    }
    if (mBthsCountRequests.count())
        mBthsCountRequests.resize(0, 0);
}

int CBthsCradle::meassurementFsm()
{
    CHBTrace trace(&traceMeassurementFsm);
    int i;
    if (mIsMeassurementRunning != 0) {
        trace.info(msgFsmRunning, mIsMeassurementRunning);
    } else {
        trace.error(msgFsmStopTimer);
        mTimerCradle.stop();
        mTimerRunning = 0;
        if (mTimerCradle.isActive())
            trace.error(msgFsmStillRunning);
        trace.info(msgFsmCounts, mCradleCount, mBthsCount);
        for (i = 0; i < mCradleCountRequests.count(); i++) {
            trace.info(msgFsmCradleCount, mCradleCountRequests[i], mCradleCount);
            int &handle = mCradleCountRequests[i];
            m_presCtrl->responseGetCradleCount(handle, mCradleCount);
        }
        if (mCradleCountRequests.count())
            mCradleCountRequests.resize(0, 0);
        for (i = 0; i < mBthsCountRequests.count(); i++) {
            trace.info(msgFsmBthsCount, mBthsCountRequests[i], mBthsCount);
            int &handle = mBthsCountRequests[i];
            m_presCtrl->responseGetBthsInCradleCount(handle, mBthsCount);
        }
        if (mBthsCountRequests.count())
            mBthsCountRequests.resize(0, 0);
        if (mAutopairingState == AUTOPAIRING_MEASSUREMENT) {
            trace.info(msgFsmConnected, mConnectedBths, mBthsCount);
            mAutopairingState = AUTOPAIRING_RUNNING;
            if (mConnectedBths >= mBthsCount) {
                onIoctrlError();
            } else {
                mWaitForPowerUp = 1;
                mRetrailCounter = 0;
                switchOn();
                trace.info(msgFsmWait);
                trace.error(msgFsmStartTimer);
                mTimerCradle.start(5000, 1);
                mTimerRunning = 1;
            }
        }
    }
    return 1;
}

void CBthsCradle::responseCradleCount(const unsigned value)
{
    CHBTrace trace(&traceResponseCradleCount);
    trace.info(msgCradleCount, value);
    int unexpected = (mIsMeassurementRunning & MEASSUREMENT_HUC) == 0;
    if (unexpected) {
        trace.error(msgCradleCountUnexpected);
    } else {
        mIsMeassurementRunning &= ~MEASSUREMENT_HUC;
        if (value == 0xff) {
            trace.error(msgCradleCountShortCut);
            mCradleCount = 0;
            mBthsCount = 0;
        } else {
            mCradleCount = (int)value >> 4;
            mBthsCount = value & 15;
        }
        meassurementFsm();
    }
}

int CBthsCradle::onIoctrlResponse(int value)
{
    const CSPHPersistenceData &data = *(const CSPHPersistenceData *)value;
    CHBTrace trace(&traceResponseMeassurement);
    unsigned ad = 0;
    int i;
    CHBString text;
    CHBString item;
    int unexpected = (mIsMeassurementRunning & MEASSUREMENT_HUC) == 0;
    if (unexpected) {
        trace.error(msgResponseUnexpected);
        return 0;
    }
    if (0) {
    matched:
        mMeassurementCount = 0;
        mIsMeassurementRunning &= ~MEASSUREMENT_HUC;
        meassurementFsm();
        return 0;
    }
    mMeassurementCount++;
    for (i = 0; i < data.count(); i++) {
        item.format(msgResponseItem, (unsigned char)data[i]);
        text.append(item);
        ad += (unsigned char)data[i];
    }
    trace.info(msgResponseAd, text.c_str(), ad, EPSILON);
    for (i = 0; i < 2; i++) {
        trace.info(msgResponseAdIndex, i, mAd[i]);
        if (difference(ad, mAd[i]) < EPSILON && getCounts(ad, 138) == getCounts(mAd[i], 138))
            goto matched;
    }
    if (mMeassurementCounter++ >= 30) {
        onIoctrlError();
    } else {
        mAd[mAdIndex++] = ad;
        if (mAdIndex > 1)
            mAdIndex = 0;
        requestMeassurement(MEASSUREMENT_HUC);
    }
    return 1;
}

int CBthsCradle::startAutopairing()
{
    CHBTrace trace(&traceStartAutopairing);
    int i;
    unsigned char datagram[20];
    unsigned short words[10];
    unsigned char address[8];
    CSPHPersistenceData data(DATAGRAM_SIZE);
    char text[100];
    mAutopairingState = AUTOPAIRING_RUNNING;
    mCountExpected = mBthsCount;
    m_presCtrl->requestIoctrl(IOCTRL_HUC, 1, IOCTRL_START, data);
    hbSleep(1000);
    parseAddress(mBtDevAddress.c_str(), address);
    memset(datagram, 0, DATAGRAM_SIZE);
    datagram[0] = ((mSequence++ & 7) << 2) | 0x10;
    datagram[1] = 14;
    if (parseHex(mPassKey.c_str(), 8, datagram + 4) != 0) {
        onIoctrlError();
        return 4;
    }
    for (i = 0; i < 6; i++)
        datagram[12 + i] = address[5 - i];
    unsigned short sum = 0;
    for (i = 0; i < 9; i++) {
        words[i] = (datagram[2 * i] << 8) | datagram[2 * i + 1];
        sum += ~words[i];
    }
    datagram[2] = ~sum >> 8;
    datagram[3] = ~sum;
    trace.error(msgStartTimer, 6000);
    mTimerCradle.start(6000, 1);
    mTimerRunning = 1;
    for (i = 0; i < DATAGRAM_SIZE; i++)
        sprintf(text + 5 * i, msgStartByte, datagram[i]);
    trace.info(msgStartDatagram, text);
    data.insert(0, DATAGRAM_SIZE, datagram);
    m_presCtrl->requestIoctrl(IOCTRL_HUC, 1, IOCTRL_DATAGRAM, data);
    return 0;
}
