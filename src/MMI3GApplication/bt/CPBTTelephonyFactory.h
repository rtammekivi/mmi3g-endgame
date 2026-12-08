#ifndef CPBTTELEPHONYFACTORY_H
#define CPBTTELEPHONYFACTORY_H

#pragma interface

class CPBTTelBase {
public:
    virtual ~CPBTTelBase();
    static void *operator new(unsigned size) throw();
};

class C_0950723c : public CPBTTelBase {
public:
    C_0950723c();

private:
    int m_4[5];
};

class C_095077d8 : public CPBTTelBase {
public:
    C_095077d8(void *a, int b);
    void *m_20() const { return m_field; }

private:
    int m_0[4];
    void *m_field;
};

class CPBTTelStartupHandler : public CPBTTelBase {
public:
    CPBTTelStartupHandler(void *a, int b);

private:
    int m_4[4];
};

class C_09507630 : public CPBTTelBase {
public:
    C_09507630(void *a, int b);

private:
    int m_4[27];
};

class C_095074cc : public CPBTTelBase {
public:
    C_095074cc(void *a, int b);

private:
    int m_4[104];
};

class C_0950745c : public CPBTTelBase {
public:
    C_0950745c(void *a, int b);

private:
    int m_4[2];
};

class CPBTTelephonyFactory {
public:
    CPBTTelephonyFactory();
    virtual ~CPBTTelephonyFactory();
    virtual bool vf2() __asm__("FUN_08408f38");
    virtual bool vf3(void *a, int b, int c) __asm__("FUN_084091a4");
    virtual void vf4() __asm__("FUN_08408e58");

    C_095077d8 *createA(void *a, int b) __asm__("FUN_08408fe4");
    CPBTTelStartupHandler *createB(int a) __asm__("FUN_08409024");
    C_09507630 *createC(int a) __asm__("FUN_08409084");
    C_095074cc *createD(int a) __asm__("FUN_084090e4");
    C_0950745c *createE(int a) __asm__("FUN_08409144");

private:
    C_0950723c *m_4;
    C_095077d8 *m_8;
    CPBTTelStartupHandler *m_12;
    C_09507630 *m_16;
    C_095074cc *m_20;
    C_0950745c *m_24;
};

#endif
