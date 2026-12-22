#ifndef CSISACCESSPRESCTRL_H
#define CSISACCESSPRESCTRL_H

#include "CPersistencePresCtrl.h"

#pragma interface

class CSISValue {
public:
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int data() const;
    virtual int size() const;
    virtual int v7();
    virtual int type() const;
};

class CSISStatus {
public:
    virtual int s0();
    virtual int s1();
    virtual int id() const;
    virtual int s3();
    virtual int command() const;
    virtual int s5();
    virtual int s6();
    virtual int s7();
    virtual int boolValue() const;
    virtual int s9();
    virtual int byteValue() const;
    virtual int s11();
    virtual int shortValue() const;
    virtual int s13();
    virtual int wordValue() const;
    virtual int s15();
    virtual int longValue() const;
    virtual int s17();
    virtual int dwordValue() const;
    virtual int s19();
    virtual int charValue() const;
    virtual int s21();
    virtual int s22();
    virtual int s23();
    virtual int s24();
    virtual int s25();
    virtual int s26();
    virtual int s27();
    virtual int s28();
    virtual int s29();
    virtual const CSISValue &value() const;
};

class CSISItem {
public:
    CSISItem(const CSISValue &value);
    ~CSISItem();
    unsigned size() const __asm__("FUN_08f51ed4");
    CSISItem at(unsigned index) const __asm__("FUN_08f528c0");
    int type() const __asm__("FUN_08f51eec");
    int boolValue() const __asm__("FUN_08f51b9c");
    int byteValue() const __asm__("FUN_08f51bae");
    int charValue() const __asm__("FUN_08f51c80");
    int shortValue() const __asm__("FUN_08f51bc0");
    int wordValue() const __asm__("FUN_08f51bd2");
    int longValue() const __asm__("FUN_08f51be4");
    int dwordValue() const __asm__("FUN_08f51bf4");

private:
    int m_0[4];
};

class CSISAccessClient {
public:
    CSISAccessClient();
    virtual ~CSISAccessClient();
    virtual void b2();
    virtual void b3();
    virtual void onStatus(const CSISStatus &status);
    virtual void b5();
    virtual void b6();

private:
    int m_4[26];
};

class CSISServiceClient {
public:
    CSISServiceClient();
    virtual ~CSISServiceClient();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();

private:
    int m_4[3];
};

class CSISServiceObserver {
public:
    CSISServiceObserver();
    virtual ~CSISServiceObserver();
    virtual void o2();
    virtual void o3();

private:
    int m_4[2];
};

class CSISBrokerClient : public CSISServiceClient, public CSISServiceObserver {
public:
    CSISBrokerClient();
    virtual ~CSISBrokerClient();
};

class CSISAccessPresCtrl : public CHBDebugClient, public CSISAccessClient, public CSISBrokerClient {
public:
    CSISAccessPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CSISAccessPresCtrl();
    virtual void requestReadInt(const long long &key);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestReadString(const long long &key);
    virtual void requestReadArray(const long long &key);
    virtual void processStatus(const CSISStatus &status) __asm__("FUN_088fc918");
    virtual void responseStatus(const CSISStatus &status) __asm__("FUN_088fcc2c");

private:
    void responseArray(const CSISStatus &status) __asm__("FUN_088fca24");

    CSPHPersistenceStub *m_stub;
};

#endif
