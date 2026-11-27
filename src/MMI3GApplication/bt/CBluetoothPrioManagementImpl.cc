/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CInterfaceVersionC1Ess=0x08084d62 _ZN10C_099d3010C2Ev=0x0913b360 _ZN10C_099d3010D2Ev=0x0913b324 _ZN14C_0964f67c_160C2Ev=0x0808581c _ZN14C_0964f67c_160D2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN7CHBListIiEC1Ei=0x0880ecf8 _ZN7CHBListIiED1Ev=0x0880ed28 _Z10hbListCopyIiEvPT_PKS0_i=0x0880ee70 _ZN7CHBListIiE7reserveEi=0x0880eec0 _ZN7CHBListIiE6resizeEiRKi=0x0880ef30 _ZN7CHBListIiEixEi=0x0880f090 _ZTV28CBluetoothPrioManagementImpl=0x0964f674 _ZN28CBluetoothPrioManagementImplC1EPv=0x0880ef9c _ZN28CBluetoothPrioManagementImplD1Ev=0x0880edf4 _ZN28CBluetoothPrioManagementImplD0Ev=0x0880ed60 _ZThn160_N28CBluetoothPrioManagementImpl12processEventERK8CSGEvent=0x0880e0e0 _ZThn160_N28CBluetoothPrioManagementImplD1Ev=0x0880ede4 _ZThn160_N28CBluetoothPrioManagementImplD0Ev=0x0880ed50 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum { TRACE_DEBUG = 0x40 };
enum {
    TELD_NO_PHONE = 0,
    TELD_INTERNAL_SIM = 1,
    TELD_IN_PROGRESS = 6,
    TELD_COUNT = 7
};
enum { SIM_STATE_REPORTING_DISABLED = 0, SIM_STATE_REPORTING_ENABLED = 1, SIM_STATE_REPORTING_PENDING = 2 };
enum { SIM_REMOVED = 0, SIM_INSERTED = 1 };
enum { SERVICE_TELEPHONY_HANDSET = 0x10 };
enum { UPD_ID_TEL_POWER = 0xc0000000 };

class CHBTraceArg;

class CHBTraceCommand {
public:
    void getArg(const CHBTraceArg &arg, CHBString &value) __asm__("FUN_0807c09c");
};

extern const CHBTraceInfo traceCtor __asm__("d_09cfc1a4");
extern const CHBTraceInfo traceCallback __asm__("d_09cfc198");
extern const CHBTraceInfo traceRequestSimCardStatusChanged __asm__("d_09cfc18c");
extern const CHBTraceInfo traceEvaluateTelDevice __asm__("d_09cfc180");
extern const CHBTraceInfo traceInvalidateSimState __asm__("d_09cfc174");
extern const CHBTraceInfo traceValidateSimState __asm__("d_09cfc168");
extern const CHBTraceInfo traceConnectionChange __asm__("d_09cfc15c");
extern const CHBTraceInfo traceConnectionEvaluated __asm__("d_09cfc150");
extern const CHBTraceInfo traceConnectionChangeFinished __asm__("d_09cfc144");
extern const CHBTraceInfo traceSetActiveTelDeviceAddr __asm__("d_09cfc138");
extern const CHBTraceInfo traceUpdateTelephoneConnection __asm__("d_09cfc12c");
extern const CHBTraceInfo traceProcessEventTimer __asm__("d_09cfc120");
extern const CHBTraceInfo traceSetTelPower __asm__("d_09cfc114");
extern const CHBTraceInfo traceEnableSimStateReporting __asm__("d_09cfc108");
extern const CHBTraceInfo traceRequestTelPower __asm__("d_09cfc0fc");
extern CHBTraceCommand cmdRequestSimCardStatusChanged __asm__("d_09cfc0e0");
extern const CHBTraceArg argTelDevice __asm__("d_09cfc0d0");
extern const CHBTraceArg argSimState __asm__("d_09cfc0c0");
extern CBluetoothPrioManagementImpl *s_prioManagement __asm__("d_09a3ba4c");
extern const CHBString emptyBTDeviceAddress __asm__("d_09a6b4c0");

extern const char *const simStateReportingNames[] __asm__("d_09650bf0");
extern const CEnumName telDeviceNames[] __asm__("d_09650c04");
extern const char strUndefinedReporting[] __asm__("s_0964f744");
extern const char strOne[] __asm__("d_0964f83c");
extern const char strEmpty[] __asm__("d_09650044");
extern const char sourceFilePrioManagement[] __asm__("s_0965031c");
extern const char msgSimInserted[] __asm__("s_0964f840");
extern const char msgCallbackCalling[] __asm__("s_0964f850");
extern const char msgTimerDebouncing[] __asm__("s_0964f8c4");
extern const char msgTimerInvalidSim[] __asm__("s_0964f918");
extern const char msgTimerNotPowerOn[] __asm__("s_0964f964");
extern const char msgInvalidateInProgress[] __asm__("s_0964f9a0");
extern const char msgInvalidateState[] __asm__("s_0964f9f0");
extern const char msgInvalidateTimer90000[] __asm__("s_0964fa38");
extern const char msgInvalidateTimerInternal[] __asm__("s_0964faa4");
extern const char msgInvalidateTimer10000[] __asm__("s_0964fb10");
extern const char strTrue[] __asm__("s_0964fb68");
extern const char strFalse[] __asm__("s_0964fb70");
extern const char msgEnableReporting[] __asm__("s_0964fb78");
extern const char msgValidateState[] __asm__("s_0964fbd4");
extern const char msgChange[] __asm__("s_0964fc1c");
extern const char msgChangeNotPowerOn[] __asm__("s_0964fc84");
extern const char msgChangeUnspecified[] __asm__("s_0964fcc4");
extern const char msgChangeInvalid[] __asm__("s_0964fd14");
extern const char msgChangeFinished[] __asm__("s_0964fd70");
extern const char msgChangeSetAddress[] __asm__("s_0964fdc8");
extern const char msgChangeSetActive[] __asm__("s_0964fe34");
extern const char msgEvaluated[] __asm__("s_0964fea4");
extern const char msgEvaluatedNotPowerOn[] __asm__("s_0964ff0c");
extern const char msgEvaluatedUnspecified[] __asm__("s_0964ff4c");
extern const char msgEvaluatedCalling[] __asm__("s_0964ffa0");
extern const char strInserted[] __asm__("s_0965001c");
extern const char strRemoved[] __asm__("s_09650028");
extern const char strKeepInvalidated[] __asm__("s_09650030");
extern const char msgFinished[] __asm__("s_09650048");
extern const char msgFinishedInvalid[] __asm__("s_096500bc");
extern const char msgUpdate[] __asm__("s_09650184");
extern const char msgUpdateNotPowerOn[] __asm__("s_096501e8");
extern const char msgRequestTelPower[] __asm__("s_09650230");
extern const char strOn[] __asm__("s_09650264");
extern const char strOff[] __asm__("s_09650268");
extern const char msgSetTelPower[] __asm__("s_0965026c");
extern const char msgSetTelPowerOn[] __asm__("s_0965029c");
extern const char msgSetTelPowerOff[] __asm__("s_096502dc");
extern const char msgCtorSetAvailableSim[] __asm__("s_09650340");
extern const char msgEvaluatePrio[] __asm__("s_096503bc");
extern const char msgSimChanged[] __asm__("s_09650404");
extern const char msgSimChangedUnspecified[] __asm__("s_09650454");
extern const char msgSimNotChanged[] __asm__("s_096504b0");
extern const char msgSimHasBeen[] __asm__("s_09650504");
extern const char msgSimSetAvailable[] __asm__("s_0965055c");
extern const char strYes[] __asm__("s_096505d8");
extern const char strNo[] __asm__("s_096505dc");
extern const char msgSimIdle[] __asm__("s_096505e0");

#define SIM_STATE_REPORTING_NAME(state) ((state) < 4 ? simStateReportingNames[state] : strUndefinedReporting)

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFilePrioManagement);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

int cmdRequestSimCardStatusChangedHandler() __asm__("FUN_0880df6c");

int cmdRequestSimCardStatusChangedHandler()
{
    CHBTrace trace(&traceCallback);
    CHBString telDeviceName;
    CHBString simStateName;
    cmdRequestSimCardStatusChanged.getArg(argTelDevice, telDeviceName);
    cmdRequestSimCardStatusChanged.getArg(argSimState, simStateName);
    int telDevice = enumValue(telDeviceNames, telDeviceName);
    int simState = SIM_REMOVED;
    int inserted;
    if ((inserted = simStateName == CHBString(strOne) || simStateName == CHBString(msgSimInserted)))
        simState = SIM_INSERTED;
    if (s_prioManagement) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgCallbackCalling, enumName(telDeviceNames, telDevice), simState);
        s_prioManagement->requestSimCardStatusChanged(telDevice, simState);
    }
    return 0;
}

CInterfaceVersion CBluetoothPrioManagementImpl::getInterfaceVersion()
{
    return CInterfaceVersion(4, 2);
}

void CBluetoothPrioManagementImpl::processEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceProcessEventTimer);
    if (*event.timer == mTimerLocalSimDebouncing) {
        trace.error(msgTimerDebouncing);
        mTimerLocalSimDebouncing.stop();
        requestSimCardStatusChanged(TELD_INTERNAL_SIM, mLocalSimState);
    } else if (*event.timer == mTimerInvalidSim) {
        trace.error(msgTimerInvalidSim);
        mTimerInvalidSim.stop();
        if (!mTelPower) {
            trace.warning(msgTimerNotPowerOn);
        } else {
            for (int i = 0; i < TELD_COUNT; i++) {
                if (mSimInvalid & (1 << i)) {
                    validateSimState(int(i));
                    break;
                }
            }
        }
    }
}

int CBluetoothPrioManagementImpl::invalidateSimState(const int &telDevice, int inProgress)
{
    CHBTrace trace(&traceInvalidateSimState);
    unsigned old = mSimInvalid;
    if (telDevice != TELD_NO_PHONE) {
        unsigned bit = 1 << telDevice;
        if (!(old & bit)) {
            mSimInvalid = bit | old;
            m_presCtrl->onSimStateValidChanged();
        }
        if (inProgress && !(mSimInvalid & (1 << TELD_IN_PROGRESS))) {
            trace.info(msgInvalidateInProgress);
            mSimInvalid |= 1 << TELD_IN_PROGRESS;
            connectionChange(mActiveTelDevice, mActiveTelDeviceAddr);
        }
    }
    if (old != mSimInvalid || telDevice == TELD_NO_PHONE) {
        trace.info(msgInvalidateState, enumName(telDeviceNames, telDevice), mSimInvalid);
        if (mSimInvalid) {
            mTimerInvalidSim.stop();
            if (mSimInvalid & (1 << TELD_IN_PROGRESS)) {
                trace.error(msgInvalidateTimer90000);
                mTimerInvalidSim.start(90000, 1);
            } else if (mSimInvalid & (1 << TELD_INTERNAL_SIM)) {
                trace.error(msgInvalidateTimerInternal);
                mTimerInvalidSim.start(10000, 1);
            } else {
                trace.error(msgInvalidateTimer10000);
                mTimerInvalidSim.start(10000, 1);
            }
        }
    }
    return mSimInvalid;
}

void CBluetoothPrioManagementImpl::enableSimStateReporting(bool enable)
{
    CHBTrace trace(&traceEnableSimStateReporting);
    unsigned old = mSimStateReporting;
    if (enable) {
        if (mSimInvalid == 0)
            mSimStateReporting = SIM_STATE_REPORTING_ENABLED;
        else
            mSimStateReporting = SIM_STATE_REPORTING_PENDING;
    } else {
        mSimStateReporting = SIM_STATE_REPORTING_DISABLED;
    }
    trace.info(msgEnableReporting, enable ? strTrue : strFalse, mSimInvalid, SIM_STATE_REPORTING_NAME(old),
               SIM_STATE_REPORTING_NAME(mSimStateReporting));
    if (mSimStateReporting == SIM_STATE_REPORTING_ENABLED) {
        if (old != SIM_STATE_REPORTING_ENABLED && mActiveTelDevice == mTelDevice)
            connectionChange(mActiveTelDevice, mActiveTelDeviceAddr);
    }
}

int CBluetoothPrioManagementImpl::validateSimState(const int &telDevice)
{
    CHBTrace trace(&traceValidateSimState);
    if (telDevice != TELD_NO_PHONE) {
        unsigned bit = 1 << telDevice;
        if (mSimInvalid & bit) {
            mSimInvalid &= ~bit;
            m_presCtrl->onSimStateValidChanged();
        }
    }
    trace.info(msgValidateState, enumName(telDeviceNames, telDevice), mSimInvalid);
    if ((mSimInvalid & ~(1 << TELD_IN_PROGRESS)) != 0) {
        invalidateSimState(TELD_NO_PHONE, 0);
    } else {
        mTimerInvalidSim.stop();
        mSimInvalid &= ~(1 << TELD_IN_PROGRESS);
        if (mSimStateReporting == SIM_STATE_REPORTING_PENDING)
            enableSimStateReporting(true);
    }
    return mSimInvalid;
}

bool CBluetoothPrioManagementImpl::isSimStateValid(const int &telDevice)
{
    return (mSimInvalid & (1 << telDevice)) == 0;
}

bool CBluetoothPrioManagementImpl::vf_0880e57a()
{
    return mSimInvalid == 0;
}

void CBluetoothPrioManagementImpl::connectionChange(const int &telDevice, CHBString address)
{
    CHBTrace trace(&traceConnectionChange);
    trace.info(msgChange, enumName(telDeviceNames, telDevice), address.c_str(),
               SIM_STATE_REPORTING_NAME(mSimStateReporting), enumName(telDeviceNames, mActiveTelDevice),
               mActiveTelDeviceAddr.c_str(), enumName(telDeviceNames, mTelDevice));
    if (!mTelPower) {
        trace.warning(msgChangeNotPowerOn);
        return;
    }
    if ((unsigned)telDevice >= TELD_COUNT) {
        trace.error(msgChangeUnspecified);
        return;
    }
    if (mSimStateReporting == SIM_STATE_REPORTING_ENABLED) {
        int device = telDevice;
        if (mSimInvalid) {
            trace.info(msgChangeInvalid, mSimInvalid);
            if (mSimInvalid & (1 << TELD_IN_PROGRESS))
                device = TELD_IN_PROGRESS;
            else
                mSimStateReporting = SIM_STATE_REPORTING_PENDING;
        }
        if (mSimStateReporting == SIM_STATE_REPORTING_ENABLED
            && (activeConnectionState() != 2 || activeConnection() != device || btDeviceAddress() != address)) {
            if (!(mSimInvalid & (1 << TELD_IN_PROGRESS)))
                trace.info(msgChangeFinished, enumName(telDeviceNames, device), address.c_str());
            trace.info(msgChangeSetAddress, address.c_str());
            setBTDeviceAddress(address);
            trace.info(msgChangeSetActive, enumName(telDeviceNames, device));
            setActiveConnection(device);
            connectionEvaluated(device);
            if (mSimInvalid)
                mSimStateReporting = SIM_STATE_REPORTING_PENDING;
        }
    }
}

void CBluetoothPrioManagementImpl::connectionEvaluated(const int &telDevice)
{
    CHBTrace trace(&traceConnectionEvaluated);
    trace.info(msgEvaluated, enumName(telDeviceNames, telDevice), SIM_STATE_REPORTING_NAME(mSimStateReporting),
               enumName(telDeviceNames, mActiveTelDevice), mActiveTelDeviceAddr.c_str(),
               enumName(telDeviceNames, mTelDevice));
    if (!mTelPower) {
        trace.warning(msgEvaluatedNotPowerOn);
        return;
    }
    if ((unsigned)telDevice >= TELD_COUNT) {
        trace.error(msgEvaluatedUnspecified);
        return;
    }
    if (mSimStateReporting == SIM_STATE_REPORTING_ENABLED) {
        trace.info(msgEvaluatedCalling, enumName(telDeviceNames, telDevice));
        setActiveConnectionEvaluated(telDevice);
    }
}

int CBluetoothPrioManagementImpl::connectionChangeFinished(const int &telDevice, CHBString address, int inserted,
                                                           int keepInvalidated)
{
    CHBTrace trace(&traceConnectionChangeFinished);
    trace.info(msgFinished, enumName(telDeviceNames, telDevice), address.c_str(), inserted ? strInserted : strRemoved,
               keepInvalidated ? strKeepInvalidated : strEmpty, enumName(telDeviceNames, mActiveTelDevice),
               mActiveTelDeviceAddr.c_str(), enumName(telDeviceNames, mTelDevice));
    if ((unsigned)telDevice >= TELD_COUNT) {
        trace.error(msgFinishedInvalid);
        return 0;
    }
    if (inserted == SIM_INSERTED) {
        if (telDevice == TELD_NO_PHONE)
            address = strEmpty;
        mActiveTelDevice = telDevice;
        mActiveTelDeviceAddr = address;
        if (mActiveTelDevice != mTelDevice)
            requestSimCardStatusChanged(mActiveTelDevice, inserted);
    } else {
        bool wasActive = false;
        if (telDevice == mActiveTelDevice && address == mActiveTelDeviceAddr) {
            wasActive = true;
            mActiveTelDevice = TELD_NO_PHONE;
            mActiveTelDeviceAddr = strEmpty;
        }
        if (m_presCtrl->prioList()->isBTHSDevice(address)) {
            if (!m_presCtrl->isServiceConnected(address, SERVICE_TELEPHONY_HANDSET))
                requestSimCardStatusChanged(telDevice, inserted);
        } else if (wasActive) {
            requestSimCardStatusChanged(telDevice, inserted);
        }
    }
    if (keepInvalidated)
        invalidateSimState(telDevice, 0);
    else
        validateSimState(telDevice);
    return updateTelephoneConnection();
}

void CBluetoothPrioManagementImpl::setTelDeviceActive(int active)
{
    mActiveTelDevice = active;
    if (!active)
        mActiveTelDeviceAddr = strEmpty;
}

int CBluetoothPrioManagementImpl::updateTelephoneConnection()
{
    int ret = 0;
    CHBTrace trace(&traceUpdateTelephoneConnection);
    trace.info(msgUpdate, enumName(telDeviceNames, mTelDevice), enumName(telDeviceNames, mActiveTelDevice),
               mActiveTelDeviceAddr.c_str());
    if (!mTelPower) {
        trace.warning(msgUpdateNotPowerOn);
    } else {
        if (mActiveTelDevice != mTelDevice || mTelDevice == TELD_NO_PHONE)
            ret = m_presCtrl->checkTelephoneConnection(mTelDevice);
        if (mActiveTelDevice == mTelDevice)
            connectionChange(mActiveTelDevice, mActiveTelDeviceAddr);
    }
    return ret;
}

void CBluetoothPrioManagementImpl::requestTelPower(const int &power)
{
    CHBTrace trace(&traceRequestTelPower);
    trace.info(msgRequestTelPower, power);
}

void CBluetoothPrioManagementImpl::setTelPower(const int &on)
{
    CHBTrace trace(&traceSetTelPower);
    trace.info(msgSetTelPower, on ? strOn : strOff);
    if (mTelPower == on)
        return;
    int power = on;
    mTelPower = power;
    if (power) {
        trace.info(msgSetTelPowerOn);
        invalidateSimState(TELD_NO_PHONE, 0);
        updateTelephoneConnection();
    } else {
        trace.info(msgSetTelPowerOff);
        sendUpdate(UPD_ID_TEL_POWER);
        mSimInvalid = 1 << TELD_INTERNAL_SIM;
        m_presCtrl->onSimStateValidChanged();
        m_presCtrl->checkTelephoneConnection(TELD_NO_PHONE);
        setBTDeviceAddress(emptyBTDeviceAddress);
    }
}

template <> CHBList<int>::CHBList(int capacity);
template CHBList<int>::CHBList(int capacity);
template CHBList<int>::~CHBList();

CBluetoothPrioManagementImpl::~CBluetoothPrioManagementImpl()
{
}

template void hbListCopy<int>(int *dst, const int *src, int n);
template void CHBList<int>::reserve(int n);
template void CHBList<int>::resize(int n, const int &fill);

CBluetoothPrioManagementImpl::CBluetoothPrioManagementImpl(void *context)
    : m_presCtrl((CBluetoothPresCtrl *)context), mTimerLocalSimDebouncing((CHBTimerListener *)(C_0964f67c_160 *)this),
      mTimerInvalidSim((CHBTimerListener *)(C_0964f67c_160 *)this), mActiveTelDevice(TELD_NO_PHONE),
      mTelDevice(TELD_NO_PHONE), mTelPower(0), mSimStateReporting(SIM_STATE_REPORTING_DISABLED),
      mSimInvalid(1 << TELD_INTERNAL_SIM), mSimState(TELD_COUNT), mLocalSimState(SIM_REMOVED)
{
    CHBTrace trace(&traceCtor);
    s_prioManagement = this;
    mSimState.resize(TELD_COUNT, SIM_REMOVED);
    trace.info(msgCtorSetAvailableSim);
    setAvailableSim(mSimState);
}

template int &CHBList<int>::operator[](int i);

int CBluetoothPrioManagementImpl::evaluateTelDevice()
{
    int best = 0;
    int result = 0;
    CHBTrace trace(&traceEvaluateTelDevice);
    for (int i = 0; i < TELD_COUNT; i++) {
        if (mSimState[i] == SIM_INSERTED) {
            int priority = m_presCtrl->prioList()->getPriority_2(int(i));
            trace.info(msgEvaluatePrio, enumName(telDeviceNames, i), priority);
            if (priority > best) {
                result = i;
                best = priority;
            }
        }
    }
    return result;
}

void CBluetoothPrioManagementImpl::requestSimCardStatusChanged(const int &telDevice, const int &simState)
{
    CHBTrace trace(&traceRequestSimCardStatusChanged);
    trace.info(msgSimChanged, enumName(telDeviceNames, telDevice), simState);
    if ((unsigned)telDevice >= TELD_COUNT) {
        trace.error(msgSimChangedUnspecified);
        return;
    }
    if (telDevice == TELD_NO_PHONE)
        return;
    if (mSimState[telDevice] == simState) {
        trace.info(msgSimNotChanged, enumName(telDeviceNames, telDevice));
        validateSimState(telDevice);
    } else {
        trace.info(msgSimHasBeen, enumName(telDeviceNames, telDevice), simState ? strInserted : strRemoved);
        mSimState[telDevice] = simState;
        trace.info(msgSimSetAvailable);
        setAvailableSim(mSimState);
        bool isIdle = mActiveTelDevice == mTelDevice;
        mTelDevice = evaluateTelDevice();
        validateSimState(telDevice);
        if (mTelDevice == TELD_INTERNAL_SIM)
            mSimStateReporting = SIM_STATE_REPORTING_ENABLED;
        trace.info(msgSimIdle, isIdle ? strYes : strNo, enumName(telDeviceNames, mTelDevice),
                   enumName(telDeviceNames, mActiveTelDevice));
        if (isIdle) {
            if (mActiveTelDevice != mTelDevice)
                updateTelephoneConnection();
            else
                connectionEvaluated(mTelDevice);
        }
    }
}

typedef int (*CommandHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void commandInit(CHBTraceCommand *cmd, CommandHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void commandFini(CHBTraceCommand *cmd) __asm__("FUN_0807c174");
void argInit(const CHBTraceArg *arg, CHBTraceCommand *cmd, const char *name, int type) __asm__("FUN_0807b720");
void argFini(const CHBTraceArg *arg) __asm__("FUN_0807b794");

extern const char nameCBluetoothPrioManagementImpl[] __asm__("s_0965064c");
extern const char nameCallback[] __asm__("s_096506ac");
extern const char nameRequestSimCardStatusChanged[] __asm__("s_096506f8");
extern const char nameEvaluateTelDevice[] __asm__("s_09650754");
extern const char nameInvalidateSimState[] __asm__("s_096507a8");
extern const char nameValidateSimState[] __asm__("s_096507fc");
extern const char nameConnectionChange[] __asm__("s_09650850");
extern const char nameConnectionEvaluated[] __asm__("s_096508a4");
extern const char nameConnectionChangeFinished[] __asm__("s_096508f8");
extern const char nameSetActiveTelDeviceAddr[] __asm__("s_09650954");
extern const char nameUpdateTelephoneConnection[] __asm__("s_096509ac");
extern const char nameProcessEventTimer[] __asm__("s_09650a08");
extern const char nameSetTelPower[] __asm__("s_09650a5c");
extern const char nameEnableSimStateReporting[] __asm__("s_09650aa8");
extern const char nameRequestTelPower[] __asm__("s_09650b00");
extern const char cmdNameRequestSimCardStatusChanged[] __asm__("s_09650b50");
extern const char cmdHelpRequestSimCardStatusChanged[] __asm__("s_09650b90");
extern const char argNameTelDevice[] __asm__("s_09650bd8");
extern const char argNameSimState[] __asm__("s_09650be4");
void staticInit(int initialize, int priority) __asm__("FUN_0880f334");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceCtor, nameCBluetoothPrioManagementImpl);
    if (int c = g)
        traceInfoInit(&traceCallback, nameCallback);
    if (int c = g)
        traceInfoInit(&traceRequestSimCardStatusChanged, nameRequestSimCardStatusChanged);
    if (int c = g)
        traceInfoInit(&traceEvaluateTelDevice, nameEvaluateTelDevice);
    if (int c = g)
        traceInfoInit(&traceInvalidateSimState, nameInvalidateSimState);
    if (int c = g)
        traceInfoInit(&traceValidateSimState, nameValidateSimState);
    if (int c = g)
        traceInfoInit(&traceConnectionChange, nameConnectionChange);
    if (int c = g)
        traceInfoInit(&traceConnectionEvaluated, nameConnectionEvaluated);
    if (int c = g)
        traceInfoInit(&traceConnectionChangeFinished, nameConnectionChangeFinished);
    if (int c = g)
        traceInfoInit(&traceSetActiveTelDeviceAddr, nameSetActiveTelDeviceAddr);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceUpdateTelephoneConnection, nameUpdateTelephoneConnection);
    if (int c = g)
        traceInfoInit(&traceProcessEventTimer, nameProcessEventTimer);
    if (int c = g)
        traceInfoInit(&traceSetTelPower, nameSetTelPower);
    if (int c = g)
        traceInfoInit(&traceEnableSimStateReporting, nameEnableSimStateReporting);
    if (int c = g)
        traceInfoInit(&traceRequestTelPower, nameRequestTelPower);
    if (int c = g)
        commandInit(&cmdRequestSimCardStatusChanged, (CommandHandler)cmdRequestSimCardStatusChangedHandler, cmdNameRequestSimCardStatusChanged, cmdHelpRequestSimCardStatusChanged);
    if (int c = g)
        argInit(&argTelDevice, &cmdRequestSimCardStatusChanged, argNameTelDevice, 2);
    if (int c = g)
        argInit(&argSimState, &cmdRequestSimCardStatusChanged, argNameSimState, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        argFini(&argSimState);
    if (int c = g)
        argFini(&argTelDevice);
    g = priority == k && initialize == 0;
    if (int c = g)
        commandFini(&cmdRequestSimCardStatusChanged);
    if (int c = g)
        traceInfoFini(&traceRequestTelPower);
    if (int c = g)
        traceInfoFini(&traceEnableSimStateReporting);
    if (int c = g)
        traceInfoFini(&traceSetTelPower);
    if (int c = g)
        traceInfoFini(&traceProcessEventTimer);
    if (int c = g)
        traceInfoFini(&traceUpdateTelephoneConnection);
    if (int c = g)
        traceInfoFini(&traceSetActiveTelDeviceAddr);
    if (int c = g)
        traceInfoFini(&traceConnectionChangeFinished);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceConnectionEvaluated);
    if (int c = g)
        traceInfoFini(&traceConnectionChange);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceValidateSimState);
    if (int c = g)
        traceInfoFini(&traceInvalidateSimState);
    if (int c = g)
        traceInfoFini(&traceEvaluateTelDevice);
    if (int c = g)
        traceInfoFini(&traceRequestSimCardStatusChanged);
    if (int c = g)
        traceInfoFini(&traceCallback);
    if (int c = g)
        traceInfoFini(&traceCtor);
}
