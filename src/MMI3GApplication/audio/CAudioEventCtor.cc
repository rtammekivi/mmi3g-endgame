/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CEvTimeC1Eii=0x08084d62 _ZN7CEvTimeD1Ev=0x08084da2 _ZN10CEventBaseC2EiRK7CEvTimeiii=0x085236bc _ZN14C0836a77cEventC2Ei=0x0836a77c _ZTV14C0836a77cEvent=0x09497014 _ZN12CSub0836a77cC1Ev=0x0807dd08 _ZN14C0836a890EventC2Ei=0x0836a890 _ZTV14C0836a890Event=0x09497024 _ZN12CSub0836a890C1Ev=0x0807dd08 _ZN14C0836a9a4EventC2Ei=0x0836a9a4 _ZTV14C0836a9a4Event=0x09497034 _ZN12CSub0836a9a4C1Ev=0x0807dd08 _ZN14C0836aab8EventC2Ei=0x0836aab8 _ZTV14C0836aab8Event=0x09497044 _ZN12CSub0836aab8C1Ev=0x0807dd08 _ZN14C0836abccEventC2Ei=0x0836abcc _ZTV14C0836abccEvent=0x09497054 _ZN12CSub0836abccC1Ev=0x0807dd08 _ZN14C0836ace0EventC2Ei=0x0836ace0 _ZTV14C0836ace0Event=0x09497064 _ZN12CSub0836ace0C1Ev=0x0807dd08 _ZN14C0836adf4EventC2Ei=0x0836adf4 _ZTV14C0836adf4Event=0x09497074 _ZN12CSub0836adf4C1Ev=0x0807dd08 _ZN14C0836af08EventC2Ei=0x0836af08 _ZTV14C0836af08Event=0x09497084 _ZN12CSub0836af08C1Ev=0x0807dd08 _ZN14C0836b01cEventC2Ei=0x0836b01c _ZTV14C0836b01cEvent=0x09497094 _ZN12CSub0836b01cC1Ev=0x0807dd08 _ZN14C0836b130EventC2Ei=0x0836b130 _ZTV14C0836b130Event=0x094970a4 _ZN12CSub0836b130C1Ev=0x0807dd08 _ZN14C0836b244EventC2Ei=0x0836b244 _ZTV14C0836b244Event=0x094970b4 _ZN12CSub0836b244C1Ev=0x0807dd08 _ZN14C0836b358EventC2Ei=0x0836b358 _ZTV14C0836b358Event=0x094970c4 _ZN12CSub0836b358C1Ev=0x0807dd08 _ZN14C0836b46cEventC2Ei=0x0836b46c _ZTV14C0836b46cEvent=0x094970d4 _ZN12CSub0836b46cC1Ev=0x0807dd08 _ZN14C0836b580EventC2Ei=0x0836b580 _ZTV14C0836b580Event=0x094970e4 _ZN12CSub0836b580C1Ev=0x0807dd08 _ZN14C0836b694EventC2Ei=0x0836b694 _ZTV14C0836b694Event=0x094970f4 _ZN12CSub0836b694C1Ev=0x0807dd08 _ZN14C0836b7a8EventC2Ei=0x0836b7a8 _ZTV14C0836b7a8Event=0x09497104 _ZN12CSub0836b7a8C1Ev=0x0807dd08 _ZN14C0836b8bcEventC2Ei=0x0836b8bc _ZTV14C0836b8bcEvent=0x09497114 _ZN12CSub0836b8bcC1Ev=0x0807dd08 */
#pragma interface

struct CEvTime {
    CEvTime(int a, int b);
    ~CEvTime();
    int m_pad[2];
};

class CEventBase {
public:
    CEventBase(int id, const CEvTime &time, int flag, int priority, int arg);
    virtual ~CEventBase();

private:
    int m_pad[5];
};

class CSub0836a77c {
public:
    CSub0836a77c();
    int m_pad[2];
};

class C0836a77cEvent : public CEventBase {
public:
    C0836a77cEvent(int arg);
    virtual ~C0836a77cEvent();

private:
    CSub0836a77c m_sub;
};

class CSub0836a890 {
public:
    CSub0836a890();
    int m_pad[2];
};

class C0836a890Event : public CEventBase {
public:
    C0836a890Event(int arg);
    virtual ~C0836a890Event();

private:
    CSub0836a890 m_sub;
};

class CSub0836a9a4 {
public:
    CSub0836a9a4();
    int m_pad[2];
};

class C0836a9a4Event : public CEventBase {
public:
    C0836a9a4Event(int arg);
    virtual ~C0836a9a4Event();

private:
    CSub0836a9a4 m_sub;
};

class CSub0836aab8 {
public:
    CSub0836aab8();
    int m_pad[2];
};

class C0836aab8Event : public CEventBase {
public:
    C0836aab8Event(int arg);
    virtual ~C0836aab8Event();

private:
    CSub0836aab8 m_sub;
};

class CSub0836abcc {
public:
    CSub0836abcc();
    int m_pad[2];
};

class C0836abccEvent : public CEventBase {
public:
    C0836abccEvent(int arg);
    virtual ~C0836abccEvent();

private:
    CSub0836abcc m_sub;
};

class CSub0836ace0 {
public:
    CSub0836ace0();
    int m_pad[2];
};

class C0836ace0Event : public CEventBase {
public:
    C0836ace0Event(int arg);
    virtual ~C0836ace0Event();

private:
    CSub0836ace0 m_sub;
};

class CSub0836adf4 {
public:
    CSub0836adf4();
    int m_pad[2];
};

class C0836adf4Event : public CEventBase {
public:
    C0836adf4Event(int arg);
    virtual ~C0836adf4Event();

private:
    CSub0836adf4 m_sub;
};

class CSub0836af08 {
public:
    CSub0836af08();
    int m_pad[2];
};

class C0836af08Event : public CEventBase {
public:
    C0836af08Event(int arg);
    virtual ~C0836af08Event();

private:
    CSub0836af08 m_sub;
};

class CSub0836b01c {
public:
    CSub0836b01c();
    int m_pad[2];
};

class C0836b01cEvent : public CEventBase {
public:
    C0836b01cEvent(int arg);
    virtual ~C0836b01cEvent();

private:
    CSub0836b01c m_sub;
};

class CSub0836b130 {
public:
    CSub0836b130();
    int m_pad[2];
};

class C0836b130Event : public CEventBase {
public:
    C0836b130Event(int arg);
    virtual ~C0836b130Event();

private:
    CSub0836b130 m_sub;
};

class CSub0836b244 {
public:
    CSub0836b244();
    int m_pad[2];
};

class C0836b244Event : public CEventBase {
public:
    C0836b244Event(int arg);
    virtual ~C0836b244Event();

private:
    CSub0836b244 m_sub;
};

class CSub0836b358 {
public:
    CSub0836b358();
    int m_pad[2];
};

class C0836b358Event : public CEventBase {
public:
    C0836b358Event(int arg);
    virtual ~C0836b358Event();

private:
    CSub0836b358 m_sub;
};

class CSub0836b46c {
public:
    CSub0836b46c();
    int m_pad[2];
};

class C0836b46cEvent : public CEventBase {
public:
    C0836b46cEvent(int arg);
    virtual ~C0836b46cEvent();

private:
    CSub0836b46c m_sub;
};

class CSub0836b580 {
public:
    CSub0836b580();
    int m_pad[2];
};

class C0836b580Event : public CEventBase {
public:
    C0836b580Event(int arg);
    virtual ~C0836b580Event();

private:
    CSub0836b580 m_sub;
};

class CSub0836b694 {
public:
    CSub0836b694();
    int m_pad[2];
};

class C0836b694Event : public CEventBase {
public:
    C0836b694Event(int arg);
    virtual ~C0836b694Event();

private:
    CSub0836b694 m_sub;
};

class CSub0836b7a8 {
public:
    CSub0836b7a8();
    int m_pad[2];
};

class C0836b7a8Event : public CEventBase {
public:
    C0836b7a8Event(int arg);
    virtual ~C0836b7a8Event();

private:
    CSub0836b7a8 m_sub;
};

class CSub0836b8bc {
public:
    CSub0836b8bc();
    int m_pad[2];
};

class C0836b8bcEvent : public CEventBase {
public:
    C0836b8bcEvent(int arg);
    virtual ~C0836b8bcEvent();

private:
    CSub0836b8bc m_sub;
};

C0836a77cEvent::C0836a77cEvent(int arg) : CEventBase(1, CEvTime(1, 0), 1, 3, arg)
{
}

C0836a890Event::C0836a890Event(int arg) : CEventBase(2, CEvTime(1, 0), 1, 3, arg)
{
}

C0836a9a4Event::C0836a9a4Event(int arg) : CEventBase(3, CEvTime(1, 0), 1, 3, arg)
{
}

C0836aab8Event::C0836aab8Event(int arg) : CEventBase(4, CEvTime(1, 0), 1, 3, arg)
{
}

C0836abccEvent::C0836abccEvent(int arg) : CEventBase(5, CEvTime(1, 0), 1, 3, arg)
{
}

C0836ace0Event::C0836ace0Event(int arg) : CEventBase(6, CEvTime(1, 0), 1, 3, arg)
{
}

C0836adf4Event::C0836adf4Event(int arg) : CEventBase(7, CEvTime(1, 0), 1, 3, arg)
{
}

C0836af08Event::C0836af08Event(int arg) : CEventBase(8, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b01cEvent::C0836b01cEvent(int arg) : CEventBase(9, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b130Event::C0836b130Event(int arg) : CEventBase(10, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b244Event::C0836b244Event(int arg) : CEventBase(11, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b358Event::C0836b358Event(int arg) : CEventBase(12, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b46cEvent::C0836b46cEvent(int arg) : CEventBase(13, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b580Event::C0836b580Event(int arg) : CEventBase(14, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b694Event::C0836b694Event(int arg) : CEventBase(15, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b7a8Event::C0836b7a8Event(int arg) : CEventBase(16, CEvTime(1, 0), 1, 3, arg)
{
}

C0836b8bcEvent::C0836b8bcEvent(int arg) : CEventBase(17, CEvTime(1, 0), 1, 3, arg)
{
}
