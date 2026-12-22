/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CMediaListenerBaseD2Ev=0x08dd5780 _ZN20CMediaClientListenerD1Ev=0x087680f8 _ZTV20CMediaClientListener=0x095e5160 */
#pragma interface

class CMediaListenerBase {
public:
    virtual ~CMediaListenerBase();

private:
    char m_state[112];
};

class IMediaClientPart1 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
    virtual void notify3();
    virtual void notify4();
    virtual void notify5();
    virtual void notify6();
    virtual void notify7();
    virtual void notify8();
    virtual void notify9();
    virtual void notify10();
    virtual void notify11();
    virtual void notify12();
    virtual void notify13();

private:
    char m_state[120];
};

class IMediaClientPart2 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
    virtual void notify3();
    virtual void notify4();
    virtual void notify5();
    virtual void notify6();
    virtual void notify7();
    virtual void notify8();
    virtual void notify9();
    virtual void notify10();
    virtual void notify11();
    virtual void notify12();
    virtual void notify13();
    virtual void notify14();
    virtual void notify15();

private:
    char m_state[116];
};

class IMediaClientPart3 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
    virtual void notify3();
    virtual void notify4();
    virtual void notify5();

private:
    char m_state[104];
};

class IMediaClientPart4 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
    virtual void notify3();
    virtual void notify4();
    virtual void notify5();
    virtual void notify6();
    virtual void notify7();
    virtual void notify8();
    virtual void notify9();
    virtual void notify10();
    virtual void notify11();
    virtual void notify12();
    virtual void notify13();
    virtual void notify14();

private:
    char m_state[148];
};

class IMediaClientPart5 {
public:
    virtual void notify0();
    virtual void notify1();

private:
    char m_state[16];
};

class IMediaClientPart6 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();

private:
    char m_state[12];
};

class IMediaClientPart7 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();

private:
    char m_state[12];
};

class IMediaClientPart8 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();

private:
    char m_state[12];
};

class IMediaClientPart9 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();

private:
    char m_state[12];
};

class IMediaClientPart10 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();

private:
    char m_state[12];
};

class IMediaClientPart11 {
public:
    virtual void notify0();
};

class CMediaClientListener : public CMediaListenerBase, public IMediaClientPart1, public IMediaClientPart2, public IMediaClientPart3, public IMediaClientPart4, public IMediaClientPart5, public IMediaClientPart6, public IMediaClientPart7, public IMediaClientPart8, public IMediaClientPart9, public IMediaClientPart10, public IMediaClientPart11 {
public:
    virtual ~CMediaClientListener();
    virtual void handle0();
    virtual void handle1();
    virtual void handle2();
    virtual void handle3();
    virtual void handle4();
    virtual void handle5();
    virtual void handle6();
    virtual void handle7();
    virtual void handle8();
    virtual void handle9();
    virtual void handle10();
    virtual void handle11();
    virtual void handle12();
    virtual void handle13();
    virtual void handle14();
    virtual void handle15();
    virtual void handle16();
    virtual void handle17();
    virtual void handle18();
    virtual void handle19();
    virtual void handle20();
};

CMediaClientListener::~CMediaClientListener()
{
}
