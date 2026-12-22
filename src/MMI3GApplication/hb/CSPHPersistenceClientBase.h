#ifndef CSPHPERSISTENCECLIENTBASE_H
#define CSPHPERSISTENCECLIENTBASE_H

#pragma interface

#include "CHBClientBase.h"

class CHBClient_0871a370;
class CByteList;
class CHBString;

class CSPHPersistenceData {
public:
    CSPHPersistenceData();
    CSPHPersistenceData(int capacity);
    ~CSPHPersistenceData();
    int count() const { return m_count; }
    const char &operator[](int i) const { return at(i); }
    const char &at(int i) const __asm__("FUN_0832be04");
    void append(const unsigned char &value) __asm__("FUN_0832bf24");
    void insert(int index, int n, const unsigned char *values) __asm__("FUN_0832be38");

private:
    int m_count;
    int m_data[3];
};

class CSPHPersistenceClientBaseBroker {
public:
    static CSPHPersistenceClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08719548");
    static CSPHPersistenceClientBaseBroker *attach(const char *name) __asm__("FUN_0871951c");
    void detach(CHBClient_0871a370 *client) __asm__("FUN_08719618");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_087195a8");
    void request(int id, CHBClient_0871a370 *client) __asm__("FUN_087195f0");
    void cancel(int id, CHBClient_0871a370 *client) __asm__("FUN_08719604");
    void requestWriteInt(int nameSpace, long long key, int value) __asm__("FUN_08719684");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void requestReadData(int nameSpace, long long key) __asm__("FUN_08719718");
    void requestWriteData(int nameSpace, long long key, const CSPHPersistenceData &data) __asm__("FUN_08719c9c");

    const int &result() const { return m_result; }
    const long long &key() const { return m_key; }
    const int &intValue() const { return m_intValue; }
    const CSPHPersistenceData &data() const { return m_data; }

private:
    char m_0[0x94];
    int m_result;
    long long m_key;
    int m_a0;
    int m_intValue;
    CSPHPersistenceData m_data;
};

class CHBClient_0871a370 {
public:
    CHBClient_0871a370();
    virtual ~CHBClient_0871a370();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHPersistenceClientBase : public CHBClient_0871a370, public CHBListener_093d4d2c {
public:
    CSPHPersistenceClientBase(void *context);
    virtual ~CSPHPersistenceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08718e44");
    virtual int vf3() __asm__("FUN_08718b78");
    virtual int vf4() __asm__("FUN_08718b8c");
    virtual void responseWriteInt(int nameSpace, long long key, const int &error) __asm__("FUN_08718ba0");
    virtual int vf6() __asm__("FUN_08718bb4");
    virtual void responseReadInt(int nameSpace, long long key, int value, const int &error) __asm__("FUN_08718bc8");
    virtual int vf8() __asm__("FUN_08718bdc");
    virtual int vf9() __asm__("FUN_08718bf0");
    virtual int vf10() __asm__("FUN_08718c04");
    virtual void responseReadArray(int device, long long key, const CByteList &value, const int &error) __asm__("FUN_08718c18");
    virtual int vf12() __asm__("FUN_08718c2c");
    virtual void responseWriteString(int nameSpace, long long key, const int &error) __asm__("FUN_08718c40");
    virtual int vf14() __asm__("FUN_08718c54");
    virtual void responseReadString(int device, long long key, const CHBString &value, const int &error) __asm__("FUN_08718c68");
    virtual int vf16() __asm__("FUN_08718c7c");
    virtual int vf17() __asm__("FUN_08718c90");
    virtual int vf18() __asm__("FUN_08718ca4");
    virtual int vf19() __asm__("FUN_08718cb8");
    virtual int vf20() __asm__("FUN_08718ccc");
    virtual int vf21() __asm__("FUN_08718ce0");
    virtual int vf22() __asm__("FUN_08718cf4");
    virtual int vf23() __asm__("FUN_08718d08");
    virtual int vf24() __asm__("FUN_08718d1c");
    virtual int vf25() __asm__("FUN_08718d30");
    virtual int vf26() __asm__("FUN_08718d44");
    virtual int vf27() __asm__("FUN_08718d58");
    virtual int vf28() __asm__("FUN_08718d6c");
    virtual int vf29() __asm__("FUN_08718d80");
    virtual int vf30() __asm__("FUN_08718d94");
    virtual int vf31() __asm__("FUN_08718da8");
    virtual int vf32() __asm__("FUN_08718dbc");
    virtual int vf33() __asm__("FUN_08718dd0");
    virtual int vf34() __asm__("FUN_08718de4");
    virtual int vf35() __asm__("FUN_08718df8");
    virtual void notify1() __asm__("FUN_08718e18");
    virtual void notify2() __asm__("FUN_08718e34");

    void request(int id, bool start) __asm__("FUN_08718b30");
    void requestReadArray(int device, long long key) __asm__("FUN_0858904c");
    void requestReadString(int device, long long key) __asm__("FUN_08623808");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_08589018");

private:
    CSPHPersistenceClientBaseBroker *m_broker;
    int m_24;
};

#endif
