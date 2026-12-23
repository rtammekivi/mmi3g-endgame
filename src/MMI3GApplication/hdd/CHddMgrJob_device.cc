/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHddMgrResultC1ERKiRK16CHddMgrRequester=0x08533944 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN18CHddStrategyResultC1ERKiS1_RK16CHddMgrRequester=0x0853397c */
#include "CHBTrace.h"
#include "CHddMgrResult.h"

extern "C" char *copyPathN(char *, const char *, unsigned) __asm__("FUN_0804b1ac");
extern "C" char *copyPath(char *, const char *) __asm__("FUN_08048cd0");
extern "C" int resolveLink(const char *, char *, unsigned) __asm__("FUN_08049a44");
int hbLastError() __asm__("FUN_08080a04");

extern const CHBTraceInfo traceSetHeight __asm__("d_09cdfaa0");
extern const CHBTraceInfo traceDiskCheck __asm__("d_09cdfa64");
extern const CHBTraceInfo traceStrategy __asm__("d_09cdfadc");
extern const CHBTraceInfo traceMountMode __asm__("d_09cdfa70");
extern const CHBTraceInfo traceRemount __asm__("d_09cdfa7c");
extern const CHBTraceInfo traceSmart __asm__("d_09cdfad0");
extern const char s_file[] __asm__("s_09551e4c");
extern const char s_setHeight[] __asm__("s_09551e7c");
extern const char s_setHeightError[] __asm__("s_09551ea0");
extern const char s_diskCheck[] __asm__("s_09551efc");
extern const char s_diskCheckError[] __asm__("s_09551f20");
extern const char s_getStrategyNoPath[] __asm__("s_09551f8c");
extern const char s_pathTooLong[] __asm__("s_09551fc4");
extern const char s_getStrategyError[] __asm__("s_09551ffc");
extern const char s_mountModeNoPath[] __asm__("s_0955203c");
extern const char s_tooLongPath[] __asm__("s_09552080");
extern const char s_mountInfoError[] __asm__("s_095520b4");
extern const char s_unknownMountMode[] __asm__("s_095520e8");
extern const char s_remountNoPath[] __asm__("s_09552114");
extern const char s_remountBadMode[] __asm__("s_09552154");
extern const char s_remountError[] __asm__("s_0955217c");
extern const char s_enable[] __asm__("s_09552238");
extern const char s_disable[] __asm__("s_09552240");
extern const char s_debugSent[] __asm__("s_09552248");
extern const char s_sendDebugCommand[] __asm__("s_09552264");
extern const char s_cantDecodeCommand[] __asm__("s_09552294");
extern const char s_readSmart[] __asm__("s_095522bc");
extern const char s_sendSmart[] __asm__("s_095522f4");
extern const char s_writeSmartError[] __asm__("s_09552310");
extern const char s_selfTest[] __asm__("s_09552364");
extern const char s_unknownSelfTest[] __asm__("s_0955238c");
extern const char s_selfTestStarted[] __asm__("s_095523ec");
extern const char s_selfTestError[] __asm__("s_09552414");
extern const char s_inScopeNoPath[] __asm__("s_0955245c");

void CHddMgrJob::setHeight()
{
    CHBTrace trace(&traceSetHeight);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceValue value;
    result.m_data = m_option;
    value.m_value = m_option;
    trace.info(s_setHeight, m_option);
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETHEIGHT, &value, sizeof(value), 0, 500, m_timeout,
                        result.m_error);
    if (result.m_error)
        trace.warning(s_setHeightError);
}

void CHddMgrJob::triggerDiskCheck()
{
    CHBTrace trace(&traceDiskCheck);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceState state;
    state.m_state = m_option;
    trace.info(s_diskCheck);
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_TRIGGERDISKCHECK, &state, sizeof(state), 0, 500, m_timeout,
                        result.m_error);
    if (result.m_error) {
        trace.warning(s_diskCheckError, DCMD_HB_HDDMGR_TRIGGERDISKCHECK);
        return;
    }
}

void CHddMgrJob::getMountMode()
{
    CHBTrace trace(&traceMountMode);
    if (m_path.isNull())
        hbAssert(1005, s_file, s_mountModeNoPath);
    CHddMgrResult result(m_command, m_requester);
    CHddDevicePath path;
    if (m_path.length() > sizeof(path.m_path)) {
        trace.warning(s_tooLongPath, m_path.c_str(), m_path.length(), sizeof(path.m_path));
        result.m_data = 0;
        result.m_error = HDDMGR_BAD_ARGUMENT;
        result.send();
        return;
    }
    copyPathN(path.m_path, m_path.c_str(), sizeof(path.m_path));
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPATHMOUNTINFO, &path, sizeof(path), 0, 2500, m_timeout,
                        result.m_error);
    if (result.m_error) {
        trace.warning(s_mountInfoError, DCMD_HB_HDDMGR_GETPATHMOUNTINFO);
        result.send();
        return;
    }
    if (path.m_head.m_value == 0) {
        result.m_data = 0;
    } else if (path.m_head.m_value & 1) {
        result.m_data = 1;
    } else {
        result.m_error = HDDMGR_NOT_READY;
        result.m_data = 0;
        trace.warning(s_unknownMountMode);
    }
    result.send();
}

void CHddMgrJob::remountPartition()
{
    CHBTrace trace(&traceRemount);
    if (m_path.isNull())
        hbAssert(958, s_file, s_remountNoPath);
    if ((unsigned)m_option > 1)
        hbAssert(961, s_file, s_remountBadMode);
    CHddMgrResult result(m_command, m_requester);
    CHddDevicePath path;
    result.m_data = m_option;
    if (m_path.length() > sizeof(path.m_path)) {
        trace.warning(s_tooLongPath, m_path.c_str(), m_path.length(), sizeof(path.m_path));
        result.m_error = HDDMGR_BAD_ARGUMENT;
        result.send();
        return;
    }
    copyPathN(path.m_path, m_path.c_str(), sizeof(path.m_path));
    path.m_head.m_value = 0;
    if (m_option == 1)
        path.m_head.m_value = 1;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETPATHMOUNTMODE, &path, sizeof(path), 0, 4000, m_timeout,
                        result.m_error);
    if (result.m_error)
        trace.warning(s_remountError, DCMD_HB_HDDMGR_SETPATHMOUNTMODE);
    result.send();
}

void CHddMgrJob::sendDebugCommand()
{
    CHBTrace trace(&traceStrategy);
    CHddMgrResult result(m_command, m_requester);
    int value[7];
    unsigned command;
    int size;
    trace.info(s_sendDebugCommand, m_command, m_option, m_data);
    switch (m_command) {
    case HDDMGR_DEBUG_MODE:
        size = 16;
        command = DCMD_HB_HDDMGR_SETDEBUGMODE;
        result.m_data = m_option;
        value[0] = m_option;
        break;
    case HDDMGR_SWITCH_TO_STATE:
        size = 28;
        command = DCMD_HB_HDDMGR_SETDEBUGSTATE;
        value[0] = m_option;
        value[1] = m_data;
        break;
    default:
        trace.error(s_cantDecodeCommand);
        result.m_error = HDDMGR_NOT_READY;
        result.send();
        return;
    }
    hddMgrDeviceControl(m_connection, command, value, size, 0, 500, m_timeout, result.m_error);
    if (m_command == HDDMGR_DEBUG_MODE)
        trace.info(s_debugSent, m_option ? s_enable : s_disable);
    result.send();
}

void CHddMgrJob::getDriveReady()
{
    CHBTrace trace(&traceSmart);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceValue value;
    result.m_data = 0;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETDRIVEREADY, &value, sizeof(value), 0, 4000, m_timeout,
                        result.m_error);
    if (value.m_value == 1)
        result.m_data = 1;
    result.send();
}

void CHddMgrJob::readSmart()
{
    CHBTrace trace(&traceSmart);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceSector sector;
    const char *data;
    int value;
    int size;
    trace.info(s_readSmart, m_command, m_option);
    switch (m_command) {
    case HDDMGR_READ_SMART_THRESHOLDS:
        value = DCMD_HB_HDDMGR_GETSMARTTHRESHOLDS;
        data = (const char *)&sector;
        size = 512;
        break;
    case HDDMGR_READ_SMART_DATA:
        value = DCMD_HB_HDDMGR_GETSMARTDATA;
        data = (const char *)&sector;
        size = 512;
        break;
    case HDDMGR_READ_SMART_LOG:
        value = DCMD_HB_HDDMGR_GETSMARTLOG;
        sector.m_head.m_value = m_option;
        data = sector.m_sector;
        size = sizeof(sector);
        break;
    default:
        trace.error(s_cantDecodeCommand);
        result.send();
        return;
    }
    trace.info(s_sendSmart, value);
    hddMgrDeviceControl(m_connection, value, &sector, size, 0, 4000, m_timeout, result.m_error);
    if (result.m_error) {
        result.send();
        return;
    }
    value = result.m_payload.stream().write(data, 512);
    if (value != 512) {
        trace.warning(s_writeSmartError, value, hbLastError());
        result.m_error = HDDMGR_NOT_READY;
    }
    result.send();
}

void CHddMgrJob::startSelfTest()
{
    CHBTrace trace(&traceSmart);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceValue value;
    bool started = false;
    trace.info(s_selfTest, m_option);
    switch (m_option) {
    case 7:
        value.m_value = 0;
        started = true;
        break;
    case 0:
        value.m_value = 1;
        break;
    case 1:
        value.m_value = 2;
        break;
    case 2:
        value.m_value = 3;
        break;
    case 3:
        value.m_value = 4;
        break;
    default:
        trace.error(s_unknownSelfTest, m_option);
        value.m_value = 1;
        break;
    }
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_EXECUTEDIAGNOSTICS, &value, sizeof(value), 0, 4000, m_timeout,
                        result.m_error);
    if (started == true) {
        trace.info(s_selfTestStarted, value.m_status);
        result.m_data = value.m_status;
    } else {
        result.m_data = -1;
    }
    if (result.m_error)
        trace.info(s_selfTestError, m_option);
    result.send();
}

void CHddMgrJob::getDriveStatus()
{
    CHBTrace trace(&traceSmart);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceValue value;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETDRIVESTATUS, &value, sizeof(value), 0, 1000, m_timeout,
                        result.m_error);
    if (result.m_error) {
        result.send();
        return;
    }
    result.m_data = value.m_value;
    result.send();
}

void CHddMgrJob::getPathInScope()
{
    CHBTrace trace(&traceStrategy);
    if (m_path.isNull())
        hbAssert(482, s_file, s_inScopeNoPath);
    CHddDevicePath path;
    CHddMgrResult result(m_command, m_requester);
    if (m_path.length() > sizeof(path.m_path)) {
        trace.warning(s_pathTooLong, sizeof(path.m_path));
        result.m_error = HDDMGR_BAD_ARGUMENT;
        result.send();
        return;
    }
    copyPath(path.m_path, m_path.c_str());
    while (resolveLink(path.m_path, path.m_path, sizeof(path.m_path)) != -1)
        ;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPATHINSCOPE, &path, sizeof(path), 0, 500, m_timeout,
                        result.m_error);
    if (result.m_error) {
        result.send();
        return;
    }
    if (path.m_head.m_value != 1)
        result.m_data = 0;
    else
        result.m_data = 1;
    result.send();
}

void CHddMgrJob::getStrategy()
{
    CHBTrace trace(&traceStrategy);
    if (m_path.isNull())
        hbAssert(339, s_file, s_getStrategyNoPath);
    CHddDevicePath path;
    int strategy = 0;
    CHddMgrResult result(m_command, m_requester);
    if (m_path.length() > sizeof(path.m_path)) {
        trace.warning(s_pathTooLong, sizeof(path.m_path));
        result.m_error = HDDMGR_BAD_ARGUMENT;
        CHddStrategyResult reply(strategy, result.m_error, m_requester);
        reply.send();
        return;
    }
    copyPathN(path.m_path, m_path.c_str(), sizeof(path.m_path));
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPATHSTRATEGY, &path, sizeof(path), 0, 500, m_timeout,
                        result.m_error);
    if (result.m_error) {
        trace.warning(s_getStrategyError, m_path.c_str());
        CHddStrategyResult reply(strategy, result.m_error, m_requester);
        reply.send();
        return;
    }
    if (path.m_head.m_value >> 1 & 1)
        strategy = 2;
    else if (path.m_head.m_value & 1)
        strategy = 1;
    CHddStrategyResult reply(strategy, result.m_error, m_requester);
    reply.send();
}
