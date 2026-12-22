#ifndef CHBMOSTCONFIGMANAGER_H
#define CHBMOSTCONFIGMANAGER_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBMOSTConfigCompare {
public:
    int compare(const CHBLogFuncConfig *first, const CHBLogFuncConfig *second) const __asm__("FUN_08c59198");
    int isLess(const CHBLogFuncConfig *first, const CHBLogFuncConfig *second) const
    {
        return compare(first, second) < 0;
    }

    int m_0;
};

class CHBMOSTConfigs {
public:
    static int lowerBound(const CHBLogFuncConfig *config, const CHBMOSTConfigs *configs,
        const CHBMOSTConfigCompare *compare) __asm__("FUN_08c591d8");

    int count() const { return m_count; }
    CHBLogFuncConfig *&at(int index) const __asm__("FUN_0807193c");
    int find(const CHBLogFuncConfig *config) const __asm__("FUN_08c59254");
    int insert(CHBLogFuncConfig *config) __asm__("FUN_08c592b4");
    void remove(int first, int last) __asm__("FUN_080772e0");

    int m_count;
    int m_pad4[4];
    CHBMOSTConfigCompare m_compare;
};

class CHBMOSTConfigManager {
public:
    CHBMOSTConfigManager();
    virtual ~CHBMOSTConfigManager();

    static CHBMOSTConfigManager *instance() __asm__("FUN_08c59114");
    CHBLogFuncConfig *config(unsigned notificationTimeout, int maxNotifications, unsigned timeout,
        unsigned methodTimeout, unsigned timeout40, int retries40, unsigned timeout41, int retries41,
        unsigned timeout42, int retries42, unsigned timeout7, int retries7, unsigned timeout6, int retries6,
        unsigned busyTimeout, int maxBusyRetries, unsigned p68, unsigned p72, unsigned retryTimeout, int maxRetries)
        __asm__("FUN_08c59334");
    CHBLogFuncConfig *defaultConfig(int processing) __asm__("FUN_08c59634");
    CHBLogFuncConfig *defaultConfig() __asm__("FUN_08c594e0");
    void change(CHBLogFuncConfig *config, CHBLogFuncConfig *&current) __asm__("FUN_08c59868");
    void release(CHBLogFuncConfig *config) __asm__("FUN_08c59a58");

    CHBMOSTConfigs m_configs;
};

#endif
