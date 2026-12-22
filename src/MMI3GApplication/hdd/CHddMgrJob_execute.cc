/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __ashldi3=0x08048cec */
#include "CHBTrace.h"
#include "CHddMgrDriveJob.h"

extern const CHBTraceInfo traceExecute __asm__("d_09cdfadc");
extern int firstCommand __asm__("d_09a37a04");
extern bool watchdogLimitRead __asm__("d_09cdfae8");
extern int watchdogLimit __asm__("d_09cdfaf0");
extern const char s_signalError[] __asm__("s_0955285c");
extern const char s_maskError[] __asm__("s_0955287c");
extern const char s_signalMask[] __asm__("s_095528a0");
extern const char s_watchdogTooLow[] __asm__("s_095528d8");
extern const char s_processing[] __asm__("s_095528c0");
extern const char s_cantDecodeCommand[] __asm__("s_09552294");

bool CHddMgrJob::execute()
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
    trace.info(s_processing, m_command);
    if (!watchdogLimitRead) {
        watchdogLimit = hbWatchdogLimit();
        watchdogLimitRead = true;
    }
    if (watchdogLimit > 0 && watchdogLimit < 4500 * 1.5)
        trace.error(s_watchdogTooLow, watchdogLimit, 6751);
    m_timeout.setTimeout(4500);
    switch (m_command) {
    case HDDMGR_GET_PARTITIONS:
        getPartitions();
        break;
    case HDDMGR_GET_STRATEGY:
        getStrategy();
        break;
    case HDDMGR_SET_STRATEGY:
        setStrategy();
        break;
    case HDDMGR_SET_STATE:
        setState();
        break;
    case HDDMGR_GET_PATH_IN_SCOPE:
        getPathInScope();
        break;
    case HDDMGR_GET_DRIVE_STATUS:
        getDriveStatus();
        break;
    case HDDMGR_START_SELF_TEST:
        startSelfTest();
        break;
    case HDDMGR_READ_SMART_THRESHOLDS:
    case HDDMGR_READ_SMART_DATA:
    case HDDMGR_READ_SMART_LOG:
        readSmart();
        break;
    case HDDMGR_GET_DRIVE_READY:
        getDriveReady();
        break;
    case HDDMGR_DEBUG_MODE:
    case HDDMGR_SWITCH_TO_STATE:
        sendDebugCommand();
        break;
    case HDDMGR_ENTER_DEBUG_MODE:
        setDebugMode();
        break;
    case HDDMGR_SET_HEIGHT:
        setHeight();
        break;
    case HDDMGR_SET_FULLY_OPERABLE:
        setFullyOperable();
        break;
    case HDDMGR_SET_TEMPERATURE:
        setTemperature();
        break;
    case HDDMGR_REMOUNT_PARTITION:
        remountPartition();
        break;
    case HDDMGR_GET_MOUNT_MODE:
        getMountMode();
        break;
    case HDDMGR_TRIGGER_DISK_CHECK:
        triggerDiskCheck();
        break;
    case HDDMGR_GET_PARTITION_DETAILS:
        getPartitionDetails();
        break;
    default:
        trace.error(s_cantDecodeCommand);
        break;
    }
    return true;
}
