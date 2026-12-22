#ifndef CGMOSTFILERESOURCELOCATOR_H
#define CGMOSTFILERESOURCELOCATOR_H

#pragma interface

#include "CHBString.h"
#include "CHBTimer.h"
#include "CGnTrace.h"

class CGFileResourceAdministrator;
class CGMostFileResourceLocator;

struct CGMostStream {
    CGMostStream(const CGMostStream &stream);
    ~CGMostStream();
    const void *data() const __asm__("FUN_0807d964");

    unsigned size() const { return m_size; }

    int m_0[4];
    unsigned m_size;
    int m_14;
};

class CGMostByteParameter {
public:
    int value() const __asm__("FUN_0809d03c");

    int m_0[5];
};

class CGMostShortParameter {
public:
    int value() const __asm__("FUN_0809d2a8");

    int m_0[6];
};

class CGMostEnumParameter {
public:
    int value() const __asm__("FUN_0809e6ec");

    int m_0[5];
};

class CGMostStreamParameter {
public:
    const CGMostStream &value() const __asm__("FUN_0809baa4");

    int m_0[5];
};

class CGMostStringParameter {
public:
    int setValue(const CHBString &value) __asm__("FUN_08c57c08");

    int m_0[12];
};

class CGMostParameterMask {
public:
    int isSet(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");

    int m_0[25];
};

class CGMostFunction {
public:
    int setNotification() __asm__("FUN_08c5d65c");
    int clearNotification() __asm__("FUN_08c5d4d0");
    void addHandler(CGMostFileResourceLocator *handler) __asm__("FUN_08c6dc20");
    void removeHandler(CGMostFileResourceLocator *handler) __asm__("FUN_08c6e32c");

    int m_0[83];
};

class CGMostNavigationState : public CGMostFunction {
public:
    int m_332[23];
    CGMostByteParameter m_state;
};

class CGMostDatabaseUpdate : public CGMostFunction {
public:
    int m_332[23];
    CGMostShortParameter m_database;
    CGMostEnumParameter m_insertion;
    CGMostByteParameter m_location;
};

class CGMostDatabaseLocation : public CGMostFunction {
public:
    int prepare() __asm__("FUN_081a6020");
    int send(int operation) __asm__("FUN_08c65774");
    int error() const __asm__("FUN_080b40c0");
    int setNamePattern(const CHBString &namePattern)
    {
        int result = m_namePattern.setValue(namePattern);
        if (!m_set.isSet(0) && result)
            m_set.set(0);
        return result;
    }

    CGMostParameterMask m_set;
    CGMostStringParameter m_namePattern;
    CGMostStreamParameter m_locations;
};

class CGMostNavigationProxy {
public:
    CGMostNavigationProxy(int channel, int instance, CGMostFileResourceLocator *handler);
    void connect() __asm__("FUN_08c6e434");
    void addHandler(CGMostFileResourceLocator *handler) __asm__("FUN_08c6ecd0");
    CGMostNavigationState *state() __asm__("FUN_081a8b50");
    CGMostDatabaseUpdate *databaseUpdate() __asm__("FUN_081a9564");
    CGMostDatabaseLocation *databaseLocation() __asm__("FUN_081a957c");
    static int device() __asm__("FUN_081a9684");
    static CGMostNavigationProxy *find(void *key, CGMostFileResourceLocator *handler, int failed)
        __asm__("FUN_080b4500");
    static CGMostNavigationProxy *create(int instance, CGMostFileResourceLocator *handler, int failed)
        __asm__("FUN_080b45e8");

    char m_data[95664];
};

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

struct CGMostMessage {
    unsigned m_reason;
    short m_4;
    unsigned short m_function;
};

struct CGMostEvent {
    int m_0[5];
    CGMostMessage m_message;
};

class CMostEventReceiver {
public:
    CMostEventReceiver();
    virtual ~CMostEventReceiver();
    virtual void processEvent(CGMostEvent *event) = 0;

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
    virtual void processEvent(CGMostEvent *event) __asm__("FUN_080b4b28");
    virtual void destroy() __asm__("FUN_080b40c8");
    virtual void processEvent(CHBTimerEvent *event) __asm__("FUN_080b4f30");

    static bool create(CGFileResourceAdministrator *administrator, CGMostFileResourceLocator *&locator)
        __asm__("FUN_080b4794");
    void updateResourceNamePatterns() __asm__("FUN_080b4a2c");
    void processOperable(int operable) __asm__("FUN_080b4aa4");
    void found(const CGMostStream &stream) __asm__("FUN_080b4124");
    void request() __asm__("FUN_080b48ec");

    CGFileResourceAdministrator *m_administrator;
    CGMostNavigationProxy *m_proxy;
    CHBTimer m_timer;
    int m_connected;
    int m_operable;
    CHBStringList m_namePatterns;
    CHBString m_namePattern;
};

#endif
