#ifndef CHDDMGRTYPES_H
#define CHDDMGRTYPES_H

#pragma interface

#include "CHddMgrResult.h"

class CHddSmartAttribute {
public:
    CHddSmartAttribute &operator=(const CHddSmartAttribute &attribute) __asm__("FUN_085394a4");
    int operator==(const CHddSmartAttribute &attribute) const __asm__("FUN_085394cc");

    int m_level;
    int m_value;
    int m_critical;
    int m_warning;
    int m_state;
};

class CHddSmartValues {
public:
    CHddSmartValues(const CHddSmartValues &values);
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

class CHddOperation {
public:
    CHddOperation();
    ~CHddOperation();
    CHddOperation &operator=(const CHddOperation &operation) __asm__("FUN_08539438");

    int m_state;
    int m_mode;
};

class CHddTemperature {
public:
    CHddTemperature();
    ~CHddTemperature();
    CHddTemperature &operator=(const CHddTemperature &temperature) __asm__("FUN_085393c0");

    int m_value;
    int m_rate;
};

class CHddModes {
public:
    CHddModes(const CHddModes &modes);
    ~CHddModes();
    CHddModes &operator=(const CHddModes &modes) __asm__("FUN_08539a3a");

    int m_operable;
    int m_writable;
    int m_error;
    int m_debug;
    int m_simulation;
};

#endif
