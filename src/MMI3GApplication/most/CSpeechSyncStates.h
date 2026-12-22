#ifndef CSPEECHSYNCSTATES_H
#define CSPEECHSYNCSTATES_H

#pragma interface

struct CMostRange;
extern const CMostRange byteRange __asm__("d_09a6ba18");

class CMostItem {
public:
    int m_0[6];
};

class CMostSource : public CMostItem {
public:
    CMostSource(int value, const CMostRange &range);
    ~CMostSource();
};

class CMostStringItem {
public:
    CMostStringItem();
    CMostStringItem(int capacity);
    ~CMostStringItem();

private:
    int m_0[17];
};

class CMostItemList {
public:
    void setCount(int count) __asm__("FUN_0809e120");
    void append(void *item) __asm__("FUN_0809e178");

private:
    int m_0[5];
};

class CMostErrorData {
public:
    void set(int code, int info) __asm__("FUN_0809b69c");

private:
    int m_0[6];
};

class CMostPropertyBase {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();

protected:
    int m_valid;
    int m_instance;
    int m_enabled;
    unsigned short m_functionId;
    int m_opTypes;
    int m_18[29];
};

class CMostPropertyClient {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();

private:
    int m_4[3];
};

class CMostPropertyCtl : public CMostPropertyBase, public CMostPropertyClient {
public:
    CMostPropertyCtl();
    ~CMostPropertyCtl();
    virtual void p0();
    virtual void c0();

protected:
    CMostItemList m_set;
    CMostItemList m_get;
    CMostItemList m_status;
    CMostItemList m_d8;
    CMostItemList m_result;
    int m_100[3];
    CMostErrorData m_error;
    int m_124;
    int m_128[4];
    int m_138;
    int m_13c;
    int m_140[9];
};

class CSpeechConnectState : public CMostPropertyCtl {
public:
    CSpeechConnectState();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_source;
    CMostStringItem m_sink;
    CMostSource m_result;
};

class CSpeechDisconnectState : public CMostPropertyCtl {
public:
    CSpeechDisconnectState();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_source;
};

#endif
