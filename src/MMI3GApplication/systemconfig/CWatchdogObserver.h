#ifndef CWATCHDOGOBSERVER_H
#define CWATCHDOGOBSERVER_H

#pragma interface

struct SThreadInfo {
    int m_0[2];
    unsigned m_tid;
    int m_12[3];
    const char *m_processName;
    char m_name[68];
};

class CThreadIdList {
public:
    int count() const { return m_count; }
    const unsigned short &at(int index) const __asm__("FUN_080860a8");

private:
    int m_count;
};

class CWatchdogObserver {
public:
    CWatchdogObserver();
    virtual ~CWatchdogObserver();
    virtual void onWarning(const CThreadIdList &threads) __asm__("FUN_08556944");
    virtual void onError(const CThreadIdList &threads) __asm__("FUN_085568a8");

private:
    int m_errors;
};

SThreadInfo threadInfo(unsigned short id) __asm__("FUN_0806b27c");

#endif
