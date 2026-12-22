#ifndef CDIALUPPRESCTRL_H
#define CDIALUPPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileName[] __asm__("s_096a0fe0");
extern const char telephonyName[] __asm__("s_096a0ff4");
extern const char phoneName[] __asm__("s_096a1008");

struct CHBStringData {
    int m_0[3];
    int m_length;
    char m_10;
    char m_text[1];
};

extern CHBStringData emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_data(&emptyString) {}
    CHBString(const char *text);
    CHBString(const CHBString &other);
    ~CHBString();
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    CHBString &operator=(const char *text) __asm__("FUN_0806a1b8");
    int operator==(const CHBString &other) const __asm__("FUN_0806d7e8");
    CHBString &format(const char *fmt, ...) __asm__("FUN_080786c8");
    const char *text() const { return m_data->m_text; }
    int isEmpty() const { return m_data->m_length == 0; }

private:
    CHBStringData *m_data;
};

class CSPHDialupStub {
public:
    CSPHDialupStub();
    virtual ~CSPHDialupStub();
    virtual void onMessage();
    virtual void onDebugCommand();
    virtual void requestConnect(const CHBString &accessPoint, const CHBString &userName, const CHBString &passWord)
        __asm__("FUN_088cbdc8");
    virtual void requestDisconnect();
    virtual void responseConnect(const int &ok);
    virtual void responseDisconnect(const int &ok);
    virtual void s8();
    virtual void s9();
    int m_4[26];
};

class CHBDebugClient {
public:
    CHBDebugClient();
    virtual ~CHBDebugClient();
    int m_4[4];
};

class CHBClient {
public:
    virtual ~CHBClient();
    virtual void onMessage();
    int m_4[3];
};

class CHBListener {
public:
    virtual ~CHBListener();
    virtual void onAttach();
    virtual void onDetach();
};

struct SDeviceState {
    SDeviceState(const SDeviceState &other);
    ~SDeviceState();
    int m_state;
    int m_ready;
    int m_8[2];
};

class CTelephonyProxy {
public:
    int activationState() const { return m_activationState; }
    const SDeviceState &deviceState() const { return m_deviceState; }

    int m_0[25];
    SDeviceState m_deviceState;
    int m_74[76];
    int m_activationState;
};

class CTelephonyClient : public CHBClient, public CHBListener {
public:
    CTelephonyClient(const char *name);
    virtual ~CTelephonyClient();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual void t11();
    virtual void t12();
    virtual void t13();
    virtual void t14();
    virtual void t15();
    virtual void t16();
    virtual void t17();
    virtual void t18();
    virtual void t19();
    virtual void t20();
    virtual void t21();
    virtual void t22();
    virtual void t23();
    virtual void t24();
    virtual void t25();
    virtual void t26();
    virtual void t27();
    virtual void t28();
    virtual void t29();
    virtual void t30();
    virtual void t31();
    virtual void t32();
    virtual void t33();
    virtual void t34();
    virtual void t35();
    virtual void t36();
    virtual void t37();
    virtual void t38();
    virtual void t39();
    virtual void t40();
    virtual void t41();
    virtual void t42();
    virtual void t43();
    virtual void t44();
    virtual void t45();
    virtual void t46();
    virtual void t47();
    virtual void t48();
    virtual void t49();
    virtual void t50();
    virtual void t51();
    virtual void t52();
    virtual void t53();
    virtual void t54();
    virtual void t55();
    virtual void t56();
    virtual void t57();
    virtual void t58();
    virtual void t59();
    virtual void t60();
    virtual void t61();
    virtual void t62();
    virtual void t63();
    virtual void t64();
    virtual void t65();
    virtual void t66();
    virtual void t67();
    virtual void t68();
    virtual void t69();
    virtual void t70();
    virtual void t71();
    virtual void t72();
    void request(int id, int on) __asm__("FUN_087309c8");

    CTelephonyProxy *m_proxy;
    int m_1c;
};

class CConnectionOptions {
public:
    CConnectionOptions();
    ~CConnectionOptions();
    int m_0[4];
};

class CDialUpClient;

class CDialUpProxy {
public:
    int requestOpenConnectionGPRS(CDialUpClient *client, const CHBString &accessPoint, const CHBString &userName,
                                  const CHBString &passWord, const CConnectionOptions &options)
        __asm__("FUN_08fdd268");
};

class CDialUpClient : public CHBClient, public CHBListener {
public:
    CDialUpClient(const char *name);
    virtual ~CDialUpClient();
    virtual void n3();
    virtual void n4();
    virtual void n5();
    virtual void n6();
    virtual void n7();
    virtual void n8();
    virtual void n9();
    virtual void n10();
    virtual void n11();
    virtual void n12();
    virtual void n13();
    virtual void n14();
    virtual void n15();
    int requestOpenConnectionGPRS(const CHBString &accessPoint, const CHBString &userName, const CHBString &passWord,
                                  const CConnectionOptions &options) __asm__("FUN_088cb80c");

    CDialUpProxy *m_proxy;
    int m_1c;
};

struct SValueString {
    int value;
    const char *text;
};

extern const SValueString resultStrings[] __asm__("d_096a1cf0");
extern const SValueString errorStrings[] __asm__("d_096a1d28");

class CDialupPresCtrl : public CSPHDialupStub, public CHBDebugClient, public CTelephonyClient, public CDialUpClient {
public:
    CDialupPresCtrl();
    virtual ~CDialupPresCtrl();
    virtual void requestConnect(const CHBString &accessPoint, const CHBString &userName, const CHBString &passWord)
        __asm__("FUN_088cbdc8");
    virtual void requestOpenConnectionGPRSFailed(int error) __asm__("FUN_088cc250");
    virtual void responseOpenConnectionGPRS(const int &result) __asm__("FUN_088cc2d8");
    virtual void requestCloseConnectionFailed(int error) __asm__("FUN_088cc388");
    virtual void responseCloseConnection(const int &result) __asm__("FUN_088cc410");
    virtual void onRequestFailed();
    virtual void onNetworkProviderUpdate(const CHBString &provider, const int &state) __asm__("FUN_088cc4d8");
    const char *valueToString(const SValueString *table, int value) __asm__("FUN_088cbd50");

    CHBString m_networkProvider;
};

extern CDialupPresCtrl *instance __asm__("d_09a502a0");

#endif
