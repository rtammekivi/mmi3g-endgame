/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHddMgrIntBaseC2Ev=0x0853a3c4 _ZN10CHddMgrIntC1Ev=0x08530840 _ZTV10CHddMgrInt=0x09550ae4 _ZN17CHddDriveIdentityC1Ev=0x08539868 _ZN18CHddTimingSettingsC1Ev=0x08539918 _ZN17CHddMgrInt_AccessC1Ev=0x0853399c _ZN12CHddSmartLogC1Ev=0x08539984 _ZN12CHddSmartLogD1Ev=0x085399a8 _ZN9CHddModesC1ERKS_=0x08539a64 _ZN9CHddModesD1Ev=0x08539a78 _ZN13CHddOperationC1Ev=0x08539424 _ZN13CHddOperationD1Ev=0x08539454 _ZN15CHddTemperatureC1Ev=0x085393ac _ZN15CHddTemperatureD1Ev=0x085393f0 _ZN15CHddSmartValuesC1ERKS_=0x0853968c _ZN15CHddSmartValuesD1Ev=0x08539728 */
#include "CHddMgrInt.h"

const char *hddStateName(int state) __asm__("FUN_0853059c");
const char *smartStateName(const int &state) __asm__("FUN_08530600");
int hddDriveStatus(int value) __asm__("FUN_08530658");
int hddMountMode(int value) __asm__("FUN_085306b4");
void updateSmartState(CHddSmartAttribute &attribute, int flags, int failed, int warning) __asm__("FUN_08530710");
void setSmartLimits(int flags, int mask, int threshold, int value, float *scale,
                    CHddSmartAttribute *attribute) __asm__("FUN_08530758");
void setSmartValue(const float *scale, CHddSmartAttribute &attribute, int value) __asm__("FUN_085307dc");

extern const CHBTraceInfo traceResult __asm__("d_09cdf9d8");
extern const CHBTraceInfo tracePowerMode __asm__("d_09cdf990");
extern const CHBTraceInfo traceSettings __asm__("d_09cdf9a8");
extern const CHBTraceInfo traceIdentity __asm__("d_09cdf978");
extern const CHBTraceInfo traceState __asm__("d_09cdf9cc");
extern const CHBTraceInfo traceSmart __asm__("d_09cdf9e4");
extern const char s_notInitialized[] __asm__("s_09550c98");
extern const char s_wrongRequest[] __asm__("s_09550ccc");
extern const char s_unknownPowerMode[] __asm__("s_09550ce0");
extern const char s_cantDecodeResult[] __asm__("s_09550d00");
extern const char s_settings[] __asm__("s_09550d18");
extern const char s_scales[] __asm__("s_09550ed0");
extern const char s_identity[] __asm__("s_0955107c");
extern const char s_noSettings[] __asm__("s_0955116c");
extern const char s_state[] __asm__("s_095511a8");
extern const char s_unknownState[] __asm__("s_095511e8");
extern const char s_normal[] __asm__("s_09550c44");
extern const char s_bad[] __asm__("s_095511fc");
extern const char s_driveStatus[] __asm__("s_09551200");
extern const char s_noValue[] __asm__("s_095515c8");
extern const char s_empty[] __asm__("s_095515e0");
extern const char s_temperature[] __asm__("s_095515e4");
extern const char s_temperatureRange[] __asm__("s_0955160c");
extern const char s_seekErrorRate[] __asm__("s_09551218");
extern const char s_readErrorRate[] __asm__("s_09551258");
extern const char s_throughputPerformance[] __asm__("s_09551298");
extern const char s_seekTimePerformance[] __asm__("s_095512dc");
extern const char s_spinUpTime[] __asm__("s_09551320");
extern const char s_spinRetryCount[] __asm__("s_09551364");
extern const char s_reallocatedSectors[] __asm__("s_095513a8");
extern const char s_powerOffRetractCount[] __asm__("s_095513ec");
extern const char s_loadCycleCount[] __asm__("s_09551430");
extern const char s_pendingSectorCount[] __asm__("s_09551474");
extern const char s_startStopCount[] __asm__("s_095514b8");
extern const char s_powerCycleCount[] __asm__("s_095514fc");
extern const char s_loadedHours[] __asm__("s_09551540");
extern const char s_powerOnHours[] __asm__("s_09551584");

void setSmartLimits(int flags, int mask, int threshold, int value, float *scale, CHddSmartAttribute *attribute)
{
    if ((flags & mask) == 0) {
        *scale = threshold ? 203.0f / threshold : 0.0f;
        attribute->m_critical = threshold ? 253 - (int)(value * *scale) : 0;
        if (attribute->m_critical < 0)
            attribute->m_critical = 0;
        attribute->m_warning = threshold ? 50 : 0;
    } else {
        attribute->m_critical = value;
        attribute->m_warning = threshold;
        *scale = -1.0f;
    }
}

static inline int isNegative(int value, int level)
{
    return value < 0 || level < 0;
}

void setSmartValue(const float *scale, CHddSmartAttribute &attribute, int value)
{
    if (*scale != -1.0f) {
        int level = 253 - (int)(*scale * value);
        attribute.m_level = level;
        if (isNegative(level, value))
            attribute.m_level = 0;
        attribute.m_value = value < -1 ? -1 : value;
    } else {
        attribute.m_level = value;
        attribute.m_value = -2;
    }
}

CHddMgrInt::CHddMgrInt()
    : m_540(0), m_544(-1), m_connected(0), m_identityValid(0), m_access(0), m_settingsValid(1)
{
    m_access = new CHddMgrInt_Access;
    m_identity.m_model = m_identity.m_serial = m_identity.m_firmware = s_notInitialized;
}

void CHddMgrInt::adjustError(int &error)
{
    bool notReady = error == HDDMGR_NOT_READY && m_driveStateValid == 2;
    if (notReady) {
        switch (driveState()) {
        case 3:
        case 4:
        case 5:
        case 6:
            error = 2;
            break;
        }
    }
}

static inline int powerMode(int value)
{
    CHBTrace trace(&tracePowerMode);
    int mode = -1;
    switch (value) {
    case 1:
        mode = 0;
        break;
    case 0:
        mode = 255;
        break;
    case 0xffff:
        break;
    default:
        trace.error(s_unknownPowerMode, value);
        break;
    }
    return mode;
}

void CHddMgrInt::handleResult(const CHddMgrResult &result)
{
    CHBTrace trace(&traceResult);
    int command = result.m_command;
    int error = result.m_error;
    int data = result.m_data;
    adjustError(error);
    const CHddMgrRequester &requester = result.m_requester;
    if (requester.m_client == HDDMGR_CLIENT_PROXY) {
        setJob(requester.m_job);
    } else if (requester.m_client != 1) {
        trace.error(s_wrongRequest);
        return;
    }
    CHddSmartLog log;
    switch (command) {
    case HDDMGR_SET_STRATEGY:
        if (error)
            responseSetStrategy(HDDMGR_FAILED, error);
        else
            responseSetStrategy(HDDMGR_OK, error);
        break;
    case HDDMGR_SET_STATE:
        if (error)
            responseSetState(HDDMGR_FAILED, error);
        else
            responseSetState(HDDMGR_OK, error);
        break;
    case HDDMGR_GET_PATH_IN_SCOPE:
        if (result.m_data)
            responseGetPathInScope(1, error);
        else
            responseGetPathInScope(0, error);
        break;
    case HDDMGR_GET_DRIVE_STATUS:
        responseGetPowerMode(powerMode(result.m_data), error);
        break;
    case HDDMGR_START_SELF_TEST:
        if (error) {
            responseStartSelfTest(HDDMGR_OK_SMART, error);
            if (data != -1)
                updateSelfTest(data, error);
        } else {
            responseStartSelfTest(HDDMGR_OK, error);
            if (data != -1)
                updateSelfTest(data, error);
        }
        break;
    case HDDMGR_READ_SMART_THRESHOLDS:
        if (error)
            log.m_result = HDDMGR_FAILED;
        else
            log.m_result = HDDMGR_OK;
        log = result.m_payload;
        responseSmartThresholds(log, error);
        break;
    case HDDMGR_READ_SMART_DATA:
        if (error)
            log.m_result = HDDMGR_FAILED;
        else
            log.m_result = HDDMGR_OK;
        log = result.m_payload;
        responseSmartData(log, error);
        break;
    case HDDMGR_READ_SMART_LOG:
        if (error)
            log.m_result = HDDMGR_FAILED;
        else
            log.m_result = HDDMGR_OK;
        log = result.m_payload;
        responseSmartLog(log, error);
        break;
    case HDDMGR_GET_DRIVE_READY:
        responseGetDriveReady(hddDriveStatus(result.m_data), error);
        break;
    case HDDMGR_ENTER_DEBUG_MODE:
        responseDebugMode(error);
        break;
    case HDDMGR_REMOUNT_PARTITION:
        responseRemountPartition(hddMountMode(data), 0, error);
        break;
    case HDDMGR_GET_MOUNT_MODE:
        responseGetMountMode(hddMountMode(data), 0, error);
        break;
    default:
        trace.error(s_cantDecodeResult);
        break;
    }
}

void CHddMgrInt::updateDriveState(const CHddDriveState &state)
{
    switch (state.m_state.m_state) {
    case 0:
        setDriveState(0);
        break;
    case 1:
        setDriveState(1);
        break;
    case 2:
        setDriveState(2);
        break;
    case 4:
        setDriveState(7);
        break;
    case 3:
        if (state.m_state.m_flags >> 8 & 1)
            setDriveState(4);
        else if (state.m_state.m_flags >> 9 & 1)
            setDriveState(5);
        else if (state.m_state.m_flags >> 10 & 1)
            setDriveState(6);
        else
            setDriveState(3);
        break;
    default:
        setDriveState(-1);
        break;
    }
}

void CHddMgrInt::handleSettings(const CHddDriveSettings &settings)
{
    CHBTrace trace(&traceSettings);
    m_settingsValid = 1;
    m_timing = settings.m_timing;
    CHddSmartValues &smart = m_smartValues;
    setSmartLimits(settings.m_settings[28], 256, settings.m_settings[17], settings.m_settings[16], &m_scales.m_values[8],
                   &smart.m_throughputPerformance);
    setSmartLimits(settings.m_settings[28], 1024, settings.m_settings[21], settings.m_settings[20], &m_scales.m_values[10],
                   &smart.m_seekErrorRate);
    setSmartLimits(settings.m_settings[28], 128, settings.m_settings[15], settings.m_settings[14], &m_scales.m_values[7],
                   &smart.m_readErrorRate);
    setSmartLimits(settings.m_settings[28], 2048, settings.m_settings[23], settings.m_settings[22], &m_scales.m_values[11],
                   &smart.m_seekTimePerformance);
    setSmartLimits(settings.m_settings[28], 512, settings.m_settings[19], settings.m_settings[18], &m_scales.m_values[9],
                   &smart.m_spinUpTime);
    setSmartLimits(settings.m_settings[28], 4096, settings.m_settings[25], settings.m_settings[24], &m_scales.m_values[12],
                   &smart.m_spinRetryCount);
    setSmartLimits(settings.m_settings[28], 2, settings.m_settings[3], settings.m_settings[2], &m_scales.m_values[1],
                   &smart.m_reallocatedSectors);
    setSmartLimits(settings.m_settings[28], 64, settings.m_settings[13], settings.m_settings[12], &m_scales.m_values[6],
                   &smart.m_powerOffRetractCount);
    setSmartLimits(settings.m_settings[28], 32, settings.m_settings[11], settings.m_settings[10], &m_scales.m_values[5],
                   &smart.m_loadCycleCount);
    setSmartLimits(settings.m_settings[28], 8192, settings.m_settings[27], settings.m_settings[26], &m_scales.m_values[13],
                   &smart.m_pendingSectorCount);
    setSmartLimits(settings.m_settings[28], 1, settings.m_settings[1], settings.m_settings[0], &m_scales.m_values[0],
                   &smart.m_startStopCount);
    setSmartLimits(settings.m_settings[28], 16, settings.m_settings[9], settings.m_settings[8], &m_scales.m_values[4],
                   &smart.m_powerCycleCount);
    setSmartLimits(settings.m_settings[28], 8, settings.m_settings[7], settings.m_settings[6], &m_scales.m_values[3],
                   &smart.m_loadedHours);
    setSmartLimits(settings.m_settings[28], 4, settings.m_settings[5], settings.m_settings[4], &m_scales.m_values[2],
                   &smart.m_powerOnHours);
    trace.info(s_settings, settings.m_settings[1], settings.m_settings[3], settings.m_settings[5], settings.m_settings[7], settings.m_settings[9], settings.m_settings[11], settings.m_settings[13], settings.m_settings[15], settings.m_settings[17], settings.m_settings[19], settings.m_settings[21], settings.m_settings[23], settings.m_settings[25], settings.m_settings[27]);
    trace.info(s_scales, m_scales.m_values[0], m_scales.m_values[1], m_scales.m_values[2], m_scales.m_values[3], m_scales.m_values[4], m_scales.m_values[5], m_scales.m_values[6], m_scales.m_values[7], m_scales.m_values[8], m_scales.m_values[9], m_scales.m_values[10], m_scales.m_values[11], m_scales.m_values[12], m_scales.m_values[13]);
}

void CHddMgrInt::handleIdentity(const CHddDriveIdentity &identity)
{
    CHBTrace trace(&traceIdentity);
    m_identity = identity;
    m_identityValid = 1;
    trace.warning(s_identity, m_identity.m_model.c_str(), m_identity.m_serial.c_str(), m_identity.m_firmware.c_str());
}

void CHddMgrInt::updateModes(const CHddDriveState &state)
{
    CHddModes modes(m_modes);
    if (state.m_state.m_flags & 1)
        modes.m_operable = 0;
    else if (state.m_state.m_flags >> 1 & 1)
        modes.m_operable = 1;
    else
        modes.m_operable = 2;
    if (state.m_state.m_flags >> 2 & 1)
        modes.m_writable = 0;
    else if (state.m_state.m_flags >> 3 & 1)
        modes.m_writable = 1;
    else
        modes.m_writable = 2;
    if (state.m_state.m_flags >> 4 & 1) {
        if (state.m_temperature.m_temperature[1] < 0)
            modes.m_error = 0;
        else
            modes.m_error = 1;
    } else {
        modes.m_error = 2;
    }
    if (state.m_state.m_flags >> 11 & 1)
        modes.m_debug = 1;
    else
        modes.m_debug = 0;
    if (state.m_state.m_flags >> 12 & 1)
        modes.m_simulation = 1;
    else if (state.m_state.m_flags >> 13 & 1)
        modes.m_simulation = 2;
    else
        modes.m_simulation = 0;
    setModes(modes);
}

static inline int operationMode(int value)
{
    CHBTrace trace(&tracePowerMode);
    int mode = -1;
    switch (value) {
    case -1:
        break;
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 7;
        break;
    default:
        trace.error(s_unknownState, value);
        break;
    }
    return mode;
}

void CHddMgrInt::handleState(const CHddDriveState &state)
{
    CHBTrace trace(&traceState);
    if (m_settingsValid == 0) {
        trace.warning(s_noSettings);
        return;
    }
    CHddOperation operation;
    if (trace.isEnabled(64))
        trace.debug(s_state, hddStateName(state.m_state.m_state), hddStateName(state.m_state.m_reserved2[3]),
                    state.m_state.m_reserved2[2]);
    CHddTemperature temperature;
    temperature.m_value = state.m_temperature.m_temperature[0];
    temperature.m_rate = state.m_temperature.m_temperature[1] * 100000 / state.m_temperature.m_temperature[2];
    setTemperature(temperature);
    updateDriveState(state);
    updateModes(state);
    operation.m_state = state.m_state.m_reserved2[2];
    operation.m_mode = operationMode(state.m_state.m_reserved2[3]);
    setOperation(operation);
    int flags = state.m_status.m_status[1];
    if (flags & 0x807f00fe)
        setPowerState(3);
    else if (flags & 0x7f00fe00)
        setPowerState(2);
    else
        setPowerState(1);
    CHddSmartValues values(m_smartValues);
    CHddSmartScales &scales = m_scales;
    setSmartValue(&scales.m_values[0], values.m_startStopCount, state.m_parameters.m_parameters[0]);
    setSmartValue(&scales.m_values[1], values.m_reallocatedSectors, state.m_parameters.m_parameters[1]);
    setSmartValue(&scales.m_values[2], values.m_powerOnHours, state.m_parameters.m_parameters[2]);
    setSmartValue(&scales.m_values[3], values.m_loadedHours, state.m_parameters.m_parameters[3]);
    setSmartValue(&scales.m_values[4], values.m_powerCycleCount, state.m_parameters.m_parameters[4]);
    setSmartValue(&scales.m_values[5], values.m_loadCycleCount, state.m_parameters.m_parameters[5]);
    setSmartValue(&scales.m_values[6], values.m_powerOffRetractCount, state.m_parameters.m_parameters[6]);
    setSmartValue(&scales.m_values[7], values.m_readErrorRate, state.m_parameters.m_parameters[7]);
    setSmartValue(&scales.m_values[8], values.m_throughputPerformance, state.m_parameters.m_parameters[8]);
    setSmartValue(&scales.m_values[9], values.m_spinUpTime, state.m_parameters.m_parameters[9]);
    setSmartValue(&scales.m_values[10], values.m_seekErrorRate, state.m_parameters.m_parameters[10]);
    setSmartValue(&scales.m_values[11], values.m_seekTimePerformance, state.m_parameters.m_parameters[11]);
    setSmartValue(&scales.m_values[12], values.m_spinRetryCount, state.m_parameters.m_parameters[12]);
    setSmartValue(&scales.m_values[13], values.m_pendingSectorCount, state.m_parameters.m_parameters[13]);
    values.m_lowestTemperature = state.m_parameters.m_parameters[14];
    values.m_highestTemperature = state.m_parameters.m_parameters[15];
    values.m_status = hddDriveStatus(state.m_status.m_status[0]);
    trace.info(s_driveStatus, values.m_status == 0 ? s_normal : s_bad);
    updateSmartState(values.m_startStopCount, flags, 0x1000000, 0x10000);
    updateSmartState(values.m_reallocatedSectors, flags, 0x2000000, 0x20000);
    updateSmartState(values.m_powerOnHours, flags, 0x4000000, 0x40000);
    updateSmartState(values.m_loadedHours, flags, 0x8000000, 0x80000);
    updateSmartState(values.m_powerCycleCount, flags, 0x10000000, 0x100000);
    updateSmartState(values.m_powerOffRetractCount, flags, 0x40000000, 0x400000);
    updateSmartState(values.m_readErrorRate, flags, 0x200, 0x2);
    updateSmartState(values.m_throughputPerformance, flags, 0x400, 0x4);
    updateSmartState(values.m_spinUpTime, flags, 0x800, 0x8);
    updateSmartState(values.m_seekErrorRate, flags, 0x1000, 0x10);
    updateSmartState(values.m_seekTimePerformance, flags, 0x2000, 0x20);
    updateSmartState(values.m_spinRetryCount, flags, 0x4000, 0x40);
    updateSmartState(values.m_pendingSectorCount, flags, 0x8000, 0x80);
    updateSmartState(values.m_loadCycleCount, flags, 0x20000000, 0x200000);
    setSmartValues(values);
    const CHddSmartValues &smart = m_smartValues;
    {
        CHBTrace smartTrace(&traceSmart);
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_seekErrorRate, smart.m_seekErrorRate.m_value, smart.m_seekErrorRate.m_level,
                        smart.m_seekErrorRate.m_warning, smart.m_seekErrorRate.m_critical,
                        smartStateName(smart.m_seekErrorRate.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_readErrorRate, smart.m_readErrorRate.m_value, smart.m_readErrorRate.m_level,
                        smart.m_readErrorRate.m_warning, smart.m_readErrorRate.m_critical,
                        smartStateName(smart.m_readErrorRate.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_throughputPerformance, smart.m_throughputPerformance.m_value, smart.m_throughputPerformance.m_level,
                        smart.m_throughputPerformance.m_warning, smart.m_throughputPerformance.m_critical,
                        smartStateName(smart.m_throughputPerformance.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_seekTimePerformance, smart.m_seekTimePerformance.m_value, smart.m_seekTimePerformance.m_level,
                        smart.m_seekTimePerformance.m_warning, smart.m_seekTimePerformance.m_critical,
                        smartStateName(smart.m_seekTimePerformance.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_spinUpTime, smart.m_spinUpTime.m_value, smart.m_spinUpTime.m_level,
                        smart.m_spinUpTime.m_warning, smart.m_spinUpTime.m_critical,
                        smartStateName(smart.m_spinUpTime.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_spinRetryCount, smart.m_spinRetryCount.m_value, smart.m_spinRetryCount.m_level,
                        smart.m_spinRetryCount.m_warning, smart.m_spinRetryCount.m_critical,
                        smartStateName(smart.m_spinRetryCount.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_reallocatedSectors, smart.m_reallocatedSectors.m_value, smart.m_reallocatedSectors.m_level,
                        smart.m_reallocatedSectors.m_warning, smart.m_reallocatedSectors.m_critical,
                        smartStateName(smart.m_reallocatedSectors.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_powerOffRetractCount, smart.m_powerOffRetractCount.m_value, smart.m_powerOffRetractCount.m_level,
                        smart.m_powerOffRetractCount.m_warning, smart.m_powerOffRetractCount.m_critical,
                        smartStateName(smart.m_powerOffRetractCount.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_loadCycleCount, smart.m_loadCycleCount.m_value, smart.m_loadCycleCount.m_level,
                        smart.m_loadCycleCount.m_warning, smart.m_loadCycleCount.m_critical,
                        smartStateName(smart.m_loadCycleCount.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_pendingSectorCount, smart.m_pendingSectorCount.m_value, smart.m_pendingSectorCount.m_level,
                        smart.m_pendingSectorCount.m_warning, smart.m_pendingSectorCount.m_critical,
                        smartStateName(smart.m_pendingSectorCount.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_startStopCount, smart.m_startStopCount.m_value, smart.m_startStopCount.m_level,
                        smart.m_startStopCount.m_warning, smart.m_startStopCount.m_critical,
                        smartStateName(smart.m_startStopCount.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_powerCycleCount, smart.m_powerCycleCount.m_value, smart.m_powerCycleCount.m_level,
                        smart.m_powerCycleCount.m_warning, smart.m_powerCycleCount.m_critical,
                        smartStateName(smart.m_powerCycleCount.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_loadedHours, smart.m_loadedHours.m_value, smart.m_loadedHours.m_level,
                        smart.m_loadedHours.m_warning, smart.m_loadedHours.m_critical,
                        smartStateName(smart.m_loadedHours.m_state));
        if (smartTrace.isEnabled(64))
            smartTrace.debug(s_powerOnHours, smart.m_powerOnHours.m_value, smart.m_powerOnHours.m_level,
                        smart.m_powerOnHours.m_warning, smart.m_powerOnHours.m_critical,
                        smartStateName(smart.m_powerOnHours.m_state));
        smartTrace.info(s_temperature, state.m_temperature.m_temperature[0] / 10.0,
                   state.m_temperature.m_temperature[0] < -2730 ? s_noValue : s_empty);
    }
    trace.info(s_temperatureRange, (float)(values.m_lowestTemperature / 10.0),
               (float)(values.m_highestTemperature / 10.0));
    setDriveStatus(1);
    setHeight(state.m_height.m_status[0]);
    m_connected = 1;
}
