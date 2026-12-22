/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __ashldi3=0x08048cec _ZN17CHddDriveSettingsC1Ev=0x085366ec _ZN18CHddTimingSettingsD1Ev=0x08539974 _ZN17CHddDriveIdentityC1Ev=0x08536708 _ZN17CHddDriveIdentityD1Ev=0x085398ec */
#include "CHBTrace.h"
#include "CHddMgrDriveJob.h"

extern const CHBTraceInfo traceReadState __asm__("d_09cdfb18");
extern const CHBTraceInfo traceReadSettings __asm__("d_09cdfb0c");
extern const CHBTraceInfo traceReadIdentity __asm__("d_09cdfb00");
extern const char s_temperatureError[] __asm__("s_09552eb0");
extern const char s_statusError[] __asm__("s_09552ee0");
extern const char s_parametersError[] __asm__("s_09552f14");
extern const char s_stateError[] __asm__("s_09552f48");
extern const char s_heightError[] __asm__("s_09552f7c");
extern const char s_settingsError[] __asm__("s_09552fac");
extern const char s_timingError[] __asm__("s_09552fe0");
extern const char s_identityError[] __asm__("s_09553010");
extern const char s_identity[] __asm__("s_09553040");
extern const CHBTraceInfo traceExecute __asm__("d_09cdfb24");
extern int firstCommand __asm__("d_09a37a08");
extern bool watchdogLimitRead __asm__("d_09cdfb30");
extern int watchdogLimit __asm__("d_09cdfb38");
extern const char s_signalError[] __asm__("s_0955307c");
extern const char s_maskError[] __asm__("s_0955309c");
extern const char s_signalMask[] __asm__("s_095530c0");
extern const char s_watchdogTooLow[] __asm__("s_095530e0");

void CHddMgrDriveJob::readState()
{
    CHBTrace trace(&traceReadState);
    CHddDriveState drive;
    int error;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETTEMP, &drive.m_temperature, sizeof(drive.m_temperature), 0,
                        1000, m_timeout, error);
    if (error) {
        trace.warning(s_temperatureError);
        return;
    }
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETDRVSTATUS, &drive.m_status, sizeof(drive.m_status), 0, 500,
                        m_timeout, error);
    if (error) {
        trace.warning(s_statusError);
        return;
    }
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETDRVPARAMS, &drive.m_parameters, sizeof(drive.m_parameters), 0,
                        1000, m_timeout, error);
    if (error) {
        trace.warning(s_parametersError);
        return;
    }
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETSTATE_EXT, &drive.m_state, sizeof(drive.m_state), 0, 500,
                        m_timeout, error);
    if (error) {
        trace.warning(s_stateError);
        return;
    }
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETHEIGHT, &drive.m_height, sizeof(drive.m_height), 0, 500,
                        m_timeout, error);
    if (error) {
        trace.warning(s_heightError);
        return;
    }
    drive.send();
}

bool CHddMgrDriveJob::readSettings()
{
    CHBTrace trace(&traceReadSettings);
    CHddDriveSettings settings;
    CHddDeviceTiming timing;
    int error;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETDRVSETTINGS, &settings, sizeof(settings.m_settings), 0, 2000,
                        m_timeout, error);
    if (error) {
        trace.warning(s_settingsError, error);
        return false;
    }
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETTIMINGSETTINGS, &timing, sizeof(timing), 0, 500, m_timeout,
                        error);
    if (error) {
        trace.warning(s_timingError);
        return false;
    }
    settings.m_timing.m_values[0] = timing.m_values[3];
    settings.m_timing.m_values[4] = timing.m_values[0];
    settings.m_timing.m_values[3] = timing.m_values[1];
    settings.m_timing.m_values[5] = timing.m_values[2];
    settings.m_timing.m_values[1] = timing.m_values[4];
    settings.m_timing.m_values[2] = timing.m_values[5];
    settings.send();
    return true;
}

void CHddMgrDriveJob::readIdentity()
{
    CHBTrace trace(&traceReadIdentity);
    CHddDeviceIdentity raw;
    int error;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETDRIVEIDENTITY, &raw, sizeof(raw), 0, 1500, m_timeout, error);
    if (error) {
        trace.warning(s_identityError);
        return;
    }
    trace.info(s_identity, raw.m_model, raw.m_serial, raw.m_firmware);
    CHddDriveIdentity identity;
    identity.m_model = raw.m_model;
    identity.m_model.trim();
    identity.m_serial = raw.m_serial;
    identity.m_serial.trim();
    identity.m_firmware = raw.m_firmware;
    identity.m_firmware.trim();
    identity.send();
}

bool CHddMgrDriveJob::execute()
{
    CHBTrace trace(&traceExecute);
    if (firstCommand == 1) {
        CSignalSet signals;
        hbSigEmptySet(&signals);
        unsigned long long mask = 0;
        if (hbThreadSigMask(0, 0, &signals) == 0) {
            for (int signal = 1; signal <= 64; signal++) {
                int member = hbSigIsMember(&signals, signal);
                if (member == 1)
                    mask |= 1ULL << (signal - 1);
                else if (member != 0)
                    trace.warning(s_signalError, signal);
            }
            firstCommand = 0;
        } else {
            trace.warning(s_maskError);
        }
        trace.info(s_signalMask, mask);
    }
    if (!watchdogLimitRead) {
        watchdogLimit = hbWatchdogLimit();
        watchdogLimitRead = true;
    }
    if (watchdogLimit > 0 && watchdogLimit < 4500 * 1.5)
        trace.error(s_watchdogTooLow, watchdogLimit, 6751);
    m_timeout.setTimeout(4500);
    if (m_readSettings != 1 || readSettings() == true)
        readState();
    if (m_readIdentity == 1)
        readIdentity();
    return true;
}
