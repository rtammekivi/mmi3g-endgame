/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHddMgrResultC1ERKiRK16CHddMgrRequester=0x08533944 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN23CHddPartitionListResultC1ERK16CHddMgrRequester=0x085340c8 _ZN17CHddPartitionListD1Ev=0x0852c198 _ZN26CHddPartitionDetailsResultC1ERK16CHddMgrRequester=0x08534098 _ZN20CHddPartitionDetailsD1Ev=0x0852c1f0 _ZN13CHddPartitionC1Ev=0x085392d8 _ZN13CHddPartitionD1Ev=0x08539384 _ZN17CHddPartitionInfoC1Ev=0x08539b5c _ZN17CHddPartitionInfoD1Ev=0x08539c0c */
#include "CHBTrace.h"
#include "CHddMgrResult.h"

extern "C" char *copyPath(char *, const char *) __asm__("FUN_08048cd0");
extern "C" void *copyBytes(void *, const void *, unsigned) __asm__("FUN_08049910");

extern const CHBTraceInfo traceStrategy __asm__("d_09cdfadc");
extern const CHBTraceInfo tracePartitions __asm__("d_09cdfa58");
extern const CHBTraceInfo tracePartitionInfo __asm__("d_09cdfa4c");
extern const char s_file[] __asm__("s_09551e4c");
extern const char s_stateNoPath[] __asm__("s_0955249c");
extern const char s_setState[] __asm__("s_095524d4");
extern const char s_setStateError[] __asm__("s_095524f4");
extern const char s_pathTooLong[] __asm__("s_09551fc4");
extern const char s_strategyNoPath[] __asm__("s_0955252c");
extern const char s_setStrategy[] __asm__("s_09552564");
extern const char s_setStrategyError[] __asm__("s_09552588");
extern const char s_partitionNoPath[] __asm__("s_095525c8");
extern const char s_empty[] __asm__("s_09552608");
extern const char s_noPartitions[] __asm__("s_0955260c");
extern const char s_allPartitionsError[] __asm__("s_09552648");
extern const char s_partitionError[] __asm__("s_095526a4");
extern const char s_partitionNotMounted[] __asm__("s_09552710");
extern const char s_allDetailsError[] __asm__("s_09552784");
extern const char s_detailsError[] __asm__("s_095527e8");

static inline long long join(int high, int low)
{
    return ((long long)high << 32) + low;
}

bool readPartition(const CHddDevicePartition &device, CHddPartition &partition)
{
    if ((device.m_flags & 1) || (device.m_flags >> 1 & 1)) {
        partition.m_device = device.m_path;
        partition.m_name = device.m_name;
        partition.m_blockSize = device.m_blockSize;
        partition.m_free = join(device.m_freeHigh, device.m_freeLow);
        partition.m_size = join(device.m_sizeHigh, device.m_sizeLow);
        partition.m_used = join(device.m_usedHigh, device.m_usedLow);
        return true;
    }
    return false;
}

void CHddMgrJob::setState()
{
    CHBTrace trace(&traceStrategy);
    if (m_path.isNull())
        hbAssert(440, s_file, s_stateNoPath);
    CHddDeviceSetState state;
    CHddMgrResult result(m_command, m_requester);
    if (trace.isEnabled(64))
        trace.debug(s_setState, m_option, m_path.c_str());
    if (m_path.length() > sizeof(state.m_path)) {
        trace.warning(s_pathTooLong, sizeof(state.m_path));
        result.m_error = HDDMGR_BAD_ARGUMENT;
        result.send();
        return;
    }
    copyPath(state.m_path, m_path.c_str());
    state.m_state = m_option;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETSTATE, &state, sizeof(state), 0, 500, m_timeout,
                        result.m_error);
    if (result.m_error)
        trace.warning(s_setStateError, m_path.c_str());
    result.send();
}

void CHddMgrJob::setStrategy()
{
    CHBTrace trace(&traceStrategy);
    if (m_path.isNull())
        hbAssert(389, s_file, s_strategyNoPath);
    CHddDevicePath path;
    CHddMgrResult result(m_command, m_requester);
    if (trace.isEnabled(64))
        trace.debug(s_setStrategy, m_option, m_path.c_str());
    if (m_path.length() > sizeof(path.m_path)) {
        trace.warning(s_pathTooLong, sizeof(path.m_path));
        result.m_error = HDDMGR_BAD_ARGUMENT;
        result.send();
        return;
    }
    copyPath(path.m_path, m_path.c_str());
    int strategy = 4;
    if (m_option == 1)
        strategy = 1;
    else if (m_option == 2)
        strategy = 2;
    path.m_head.m_value = strategy;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETPATHSTRATEGY, &path, sizeof(path), 0, 500, m_timeout,
                        result.m_error);
    if (result.m_error)
        trace.warning(s_setStrategyError, m_path.c_str());
    result.send();
}

void CHddMgrJob::getPartitions()
{
    CHBTrace trace(&tracePartitions);
    if (m_path.isNull())
        hbAssert(257, s_file, s_partitionNoPath);
    CHddPartitionListResult result(m_requester);
    CHddPartition partition;
    CHddDevicePartition device;
    if (m_path == s_empty) {
        device.m_index = 1;
        for (int index = 1; device.m_index != -1; index++) {
            device.m_index = index;
            hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPARTITIONINFO, &device, sizeof(device), 0, 1000,
                                m_timeout, result.m_error);
            if (result.m_error) {
                trace.warning(s_allPartitionsError);
                break;
            }
            if (device.m_index != -1 && readPartition(device, partition) == true)
                result.m_list.append(partition);
        }
        if (result.m_list.count() == 0)
            trace.warning(s_noPartitions);
    } else {
        device.m_index = 0;
        copyBytes(device.m_path, m_path.c_str(), m_path.size() + 1);
        hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPARTITIONINFO, &device, sizeof(device), 0, 1000,
                            m_timeout, result.m_error);
        if (result.m_error) {
            trace.warning(s_partitionError, m_path.c_str());
        } else if (readPartition(device, partition) == true) {
            result.m_list.append(partition);
        } else {
            result.m_error = HDDMGR_NOT_READY;
            trace.warning(s_partitionNotMounted, m_path.c_str());
        }
    }
    result.send();
}

void CHddMgrJob::getPartitionDetails()
{
    CHBTrace trace(&tracePartitionInfo);
    if (m_path.isNull())
        hbAssert(1086, s_file, s_partitionNoPath);
    CHddPartitionDetailsResult result(m_requester);
    CHddPartitionInfo info;
    CHddDevicePartition device;
    if (m_path == s_empty) {
        device.m_index = 1;
        for (int index = 1; device.m_index != -1; index++) {
            device.m_index = index;
            hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPARTITIONINFO, &device, sizeof(device), 0, 1000,
                                m_timeout, result.m_error);
            if (result.m_error) {
                trace.warning(s_allDetailsError);
                break;
            }
            if (device.m_index != -1) {
                readPartitionInfo(device, info);
                result.m_details.append(info);
            }
        }
    } else {
        device.m_index = 0;
        copyBytes(device.m_path, m_path.c_str(), m_path.size() + 1);
        hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETPARTITIONINFO, &device, sizeof(device), 0, 1000,
                            m_timeout, result.m_error);
        if (result.m_error) {
            trace.warning(s_detailsError, m_path.c_str());
        } else {
            readPartitionInfo(device, info);
            result.m_details.append(info);
        }
    }
    result.send();
}
