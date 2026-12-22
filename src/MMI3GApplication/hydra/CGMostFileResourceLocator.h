#ifndef CGMOSTFILERESOURCELOCATOR_H
#define CGMOSTFILERESOURCELOCATOR_H

#pragma interface

#include "CHBString.h"
#include "CHBTimer.h"
#include "CGnTrace.h"

class CGFileResourceAdministrator;
class CMostDevImplD;

class CHBStringList {
public:
    CHBStringList();
    ~CHBStringList();
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int indexOf(const CHBString &value) const __asm__("FUN_080af8b8");
    void insert(int index, int count, const CHBString *values) __asm__("FUN_08064c00");
    void remove(int first, int last) __asm__("FUN_080b4860");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CMostEventReceiver {
public:
    CMostEventReceiver();
    virtual ~CMostEventReceiver();
    virtual void processEvent(void *event) = 0;

    int m_4[3];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(CHBTimerEvent *event);

    int m_4[3];
};

class CGMostFileResourceLocator : public CMostEventReceiver, public CHBTimerListener {
public:
    CGMostFileResourceLocator(CGFileResourceAdministrator *administrator);
    virtual ~CGMostFileResourceLocator();
    virtual void processEvent(void *event) __asm__("FUN_080b4b28");
    virtual void destroy() __asm__("FUN_080b40c8");
    virtual void processEvent(CHBTimerEvent *event) __asm__("FUN_080b4f30");

    static bool create(CGFileResourceAdministrator *administrator, CGMostFileResourceLocator *&locator)
        __asm__("FUN_080b4794");
    void updateResourceNamePatterns() __asm__("FUN_080b4a2c");
    void processOperable(int operable) __asm__("FUN_080b4aa4");
    void request() __asm__("FUN_080b48ec");

    CGFileResourceAdministrator *m_administrator;
    CMostDevImplD *m_proxy;
    CHBTimer m_timer;
    int m_pending;
    int m_operable;
    CHBStringList m_namePatterns;
    CHBString m_namePattern;
};

#endif
