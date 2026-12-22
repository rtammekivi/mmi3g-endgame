#ifndef CMOSTPROPERTY_H
#define CMOSTPROPERTY_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

struct CMostMessage {
    int m_opType;
    unsigned short m_address;
    unsigned short m_functionId;
    int m_position;
    int m_c;
    int m_sender;
};

class CMostStream {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int write(const void *data, unsigned size);
};

CMostStream &operator<<(CMostStream &s, const unsigned &v) __asm__("FUN_0806232e");

class CMostPayloadBase {
public:
    virtual ~CMostPayloadBase();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual int read(void *data, unsigned size);
};

class CMostPayload : public CMostPayloadBase, public CMostStream {
public:
    CMostPayload();
    CMostPayload(int capacity);
    CMostPayload(const CMostPayload &p);
    ~CMostPayload();
    const unsigned char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }
    unsigned capacity() const { return m_capacity; }
    unsigned remaining() const { return m_size > m_position ? m_size - m_position : 0; }
    void reserve(int size) __asm__("FUN_0807db4c");
    void clear() __asm__("FUN_0807a1cc");
    void append(const void *data, unsigned size)
    {
        CMostStream &s = *this;
        s.write(data, size);
    }
    int copyTo(void *data, unsigned size)
    {
        CMostPayloadBase &b = *this;
        return b.read(data, size);
    }
    unsigned available() const { return m_size > m_position ? m_size - m_position : 0; }
    CMostPayload &operator=(const CMostPayload &p) __asm__("FUN_0807d6b4");

private:
    int m_8;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_position;
};

inline int anyMissing(int a, int b)
{
    return a | b;
}

inline int bothSet(int a, int b)
{
    return a & b;
}

inline int pendingState(int opType)
{
    int pending = 0;
    if (opType)
        pending = opType;
    return pending;
}

class CMostProperty {
public:
    void setOpType(int opType) __asm__("FUN_08099b74");
    void setData(int v) __asm__("FUN_08099b90");
    void setPayload(const CMostPayload &p) __asm__("FUN_08099bc4");
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    int registerClient(void *client) __asm__("FUN_08099e90");
    void unregisterClient(void *client) __asm__("FUN_0809a75c");
    int send() __asm__("FUN_08099b1a");
    void setOk() __asm__("FUN_08741d84");
    void setPending(int pending) { m_pending = pending; }
    void clearPending() { m_pending = 0; }

private:
    char m_0[64];
    int m_40[5];
    int m_pending;
};

class CtemicMostHandle {
public:
    CtemicMostHandle(const CMostMessage &msg);
    ~CtemicMostHandle();

private:
    void *m_vtable;
    void *m_info;
};

class CHBDeviceInfoData {
public:
    virtual CHBDeviceInfoData *data();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual CMostMessage *message();
};

#endif
