#ifndef CCARHANDLERBASE_H
#define CCARHANDLERBASE_H

#pragma interface

class CCarHandlerBase0 {
public:
    CCarHandlerBase0();
    virtual ~CCarHandlerBase0();
    virtual void v2();
    char m_pad4[12];
};

class CCarHandlerBase16 {
public:
    CCarHandlerBase16();
    virtual ~CCarHandlerBase16();
    virtual void w2();
    char m_pad4[12];
};

class CCarHandlerBase : public CCarHandlerBase0, public CCarHandlerBase16 {
public:
    CCarHandlerBase(void *owner);
    virtual ~CCarHandlerBase();
    virtual void v2();
    virtual void w2();
    virtual void p4() = 0; virtual void p5() = 0; virtual void p6() = 0; virtual void p7() = 0;
    virtual void p8() = 0; virtual void p9() = 0; virtual void p10() = 0; virtual void p11() = 0;
    virtual void p12() = 0; virtual void p13() = 0; virtual void p14() = 0; virtual void p15() = 0;
    virtual void p16() = 0; virtual void p17() = 0; virtual void p18() = 0; virtual void p19() = 0;
    virtual void p20() = 0; virtual void p21() = 0; virtual void p22() = 0; virtual void p23() = 0;
    virtual void p24() = 0; virtual void p25() = 0; virtual void p26() = 0; virtual void p27() = 0;
    virtual void p28() = 0; virtual void p29() = 0; virtual void p30() = 0; virtual void p31() = 0;
    virtual void p32() = 0; virtual void p33() = 0; virtual void p34() = 0;
    int m_32;
    int m_36;
    int m_40;
};

#endif
