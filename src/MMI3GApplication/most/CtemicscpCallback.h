#ifndef CTEMICSCPCALLBACK_H
#define CTEMICSCPCALLBACK_H

#pragma interface

typedef __SIZE_TYPE__ size_t;

class CtemicSyncWait {
public:
    ~CtemicSyncWait();
};

class CtemicscpCallbackBase {
public:
    virtual void c0();
    virtual int c1();
    virtual ~CtemicscpCallbackBase();
};

class CtemicscpCallback : public CtemicscpCallbackBase {
public:
    virtual void c0();
    virtual int c1();
    virtual ~CtemicscpCallback();

private:
    CtemicSyncWait *m_wait;
};

#endif
