/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHddPartitionC1Ev=0x085392d8 */
#include "CHddMgrSmart.h"

CHddPartition::CHddPartition()
    : m_blockSize(512), m_size(0), m_free(0), m_used(0)
{
}

CHddSmartValues &CHddSmartValues::operator=(const CHddSmartValues &values)
{
    if (&values != this) {
        m_startStopCount = values.m_startStopCount;
        m_reallocatedSectors = values.m_reallocatedSectors;
        m_powerOnHours = values.m_powerOnHours;
        m_loadedHours = values.m_loadedHours;
        m_powerCycleCount = values.m_powerCycleCount;
        m_loadCycleCount = values.m_loadCycleCount;
        m_powerOffRetractCount = values.m_powerOffRetractCount;
        m_readErrorRate = values.m_readErrorRate;
        m_throughputPerformance = values.m_throughputPerformance;
        m_spinUpTime = values.m_spinUpTime;
        m_seekErrorRate = values.m_seekErrorRate;
        m_seekTimePerformance = values.m_seekTimePerformance;
        m_spinRetryCount = values.m_spinRetryCount;
        m_pendingSectorCount = values.m_pendingSectorCount;
        m_status = values.m_status;
        m_lowestTemperature = values.m_lowestTemperature;
        m_highestTemperature = values.m_highestTemperature;
    }
    return *this;
}

int CHddSmartValues::operator==(const CHddSmartValues &values) const
{
    int equal = 1;
    if (this != &values) {
        equal = m_startStopCount == values.m_startStopCount;
        if (equal)
            equal = m_reallocatedSectors == values.m_reallocatedSectors;
        if (equal)
            equal = m_powerOnHours == values.m_powerOnHours;
        if (equal)
            equal = m_loadedHours == values.m_loadedHours;
        if (equal)
            equal = m_powerCycleCount == values.m_powerCycleCount;
        if (equal)
            equal = m_loadCycleCount == values.m_loadCycleCount;
        if (equal)
            equal = m_powerOffRetractCount == values.m_powerOffRetractCount;
        if (equal)
            equal = m_readErrorRate == values.m_readErrorRate;
        if (equal)
            equal = m_throughputPerformance == values.m_throughputPerformance;
        if (equal)
            equal = m_spinUpTime == values.m_spinUpTime;
        if (equal)
            equal = m_seekErrorRate == values.m_seekErrorRate;
        if (equal)
            equal = m_seekTimePerformance == values.m_seekTimePerformance;
        if (equal)
            equal = m_spinRetryCount == values.m_spinRetryCount;
        if (equal)
            equal = m_pendingSectorCount == values.m_pendingSectorCount;
        if (equal)
            equal = m_status == values.m_status;
        if (equal)
            equal = m_lowestTemperature == values.m_lowestTemperature;
        if (equal)
            equal = m_highestTemperature == values.m_highestTemperature;
    }
    return equal;
}

CHddPartitionInfo &CHddPartitionInfo::operator=(const CHddPartitionInfo &info)
{
    if (&info != this) {
        m_name = info.m_name;
        m_mounted = info.m_mounted;
        m_writable = info.m_writable;
        m_accessMode = info.m_accessMode;
        m_fileSystem = info.m_fileSystem;
        m_space = info.m_space;
    }
    return *this;
}
