#ifndef CHDDMGRSMART_H
#define CHDDMGRSMART_H

#pragma interface

#include "CHddMgrResult.h"

class CHddSmartAttribute {
public:
    CHddSmartAttribute &operator=(const CHddSmartAttribute &attribute) __asm__("FUN_085394a4");
    int operator==(const CHddSmartAttribute &attribute) const __asm__("FUN_085394cc");

    int m_value;
    int m_worst;
    int m_critical;
    int m_warning;
    int m_state;
};

class CHddSmartValues {
public:
    CHddSmartValues();
    ~CHddSmartValues();
    CHddSmartValues &operator=(const CHddSmartValues &values) __asm__("FUN_085395a8");
    int operator==(const CHddSmartValues &values) const __asm__("FUN_08539738");

    CHddSmartAttribute m_startStopCount;
    CHddSmartAttribute m_reallocatedSectors;
    CHddSmartAttribute m_powerOnHours;
    CHddSmartAttribute m_loadedHours;
    CHddSmartAttribute m_powerCycleCount;
    CHddSmartAttribute m_loadCycleCount;
    CHddSmartAttribute m_powerOffRetractCount;
    CHddSmartAttribute m_readErrorRate;
    CHddSmartAttribute m_throughputPerformance;
    CHddSmartAttribute m_spinUpTime;
    CHddSmartAttribute m_seekErrorRate;
    CHddSmartAttribute m_seekTimePerformance;
    CHddSmartAttribute m_spinRetryCount;
    CHddSmartAttribute m_pendingSectorCount;
    int m_status;
    int m_lowestTemperature;
    int m_highestTemperature;
};

#endif
