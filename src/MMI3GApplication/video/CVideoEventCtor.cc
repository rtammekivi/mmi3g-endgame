/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CEvTimeC1Eii=0x08084d62 _ZN7CEvTimeD1Ev=0x08084da2 _ZN10CEventBaseC2EiRK7CEvTimeiii=0x085236bc _ZN14C0842c988EventC2Ei=0x0842c988 _ZTV14C0842c988Event=0x09512b10 _ZN12CSub0842c988C1Ev=0x0842c7fc _ZN14C0842ca54EventC2Ei=0x0842ca54 _ZTV14C0842ca54Event=0x09512b00 _ZN12CSub0842ca54C1Ev=0x0842c7fc _ZN14C0842cb20EventC2Ei=0x0842cb20 _ZTV14C0842cb20Event=0x09512af0 _ZN12CSub0842cb20C1Ev=0x0842c7fc _ZN14C0842cbecEventC2Ei=0x0842cbec _ZTV14C0842cbecEvent=0x09512ae0 _ZN12CSub0842cbecC1Ev=0x0842c7fc _ZN14C0842ccb8EventC2Ei=0x0842ccb8 _ZTV14C0842ccb8Event=0x09512ad0 _ZN12CSub0842ccb8C1Ev=0x0842c7fc _ZN14C0842cd84EventC2Ei=0x0842cd84 _ZTV14C0842cd84Event=0x09512ac0 _ZN12CSub0842cd84C1Ev=0x0842c7fc _ZN14C0842cf88EventC2Ei=0x0842cf88 _ZTV14C0842cf88Event=0x09512ab0 _ZN12CSub0842cf88C1Ev=0x0842c7fc */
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

class CSub0842c988 {
public:
    CSub0842c988();
    int m_pad[2];
};

class C0842c988Event : public CEventBase {
public:
    C0842c988Event(int arg);
    virtual ~C0842c988Event();

private:
    CSub0842c988 m_sub;
};

class CSub0842ca54 {
public:
    CSub0842ca54();
    int m_pad[2];
};

class C0842ca54Event : public CEventBase {
public:
    C0842ca54Event(int arg);
    virtual ~C0842ca54Event();

private:
    CSub0842ca54 m_sub;
};

class CSub0842cb20 {
public:
    CSub0842cb20();
    int m_pad[2];
};

class C0842cb20Event : public CEventBase {
public:
    C0842cb20Event(int arg);
    virtual ~C0842cb20Event();

private:
    CSub0842cb20 m_sub;
};

class CSub0842cbec {
public:
    CSub0842cbec();
    int m_pad[2];
};

class C0842cbecEvent : public CEventBase {
public:
    C0842cbecEvent(int arg);
    virtual ~C0842cbecEvent();

private:
    CSub0842cbec m_sub;
};

class CSub0842ccb8 {
public:
    CSub0842ccb8();
    int m_pad[2];
};

class C0842ccb8Event : public CEventBase {
public:
    C0842ccb8Event(int arg);
    virtual ~C0842ccb8Event();

private:
    CSub0842ccb8 m_sub;
};

class CSub0842cd84 {
public:
    CSub0842cd84();
    int m_pad[2];
};

class C0842cd84Event : public CEventBase {
public:
    C0842cd84Event(int arg);
    virtual ~C0842cd84Event();

private:
    CSub0842cd84 m_sub;
};

class CSub0842cf88 {
public:
    CSub0842cf88();
    int m_pad[2];
};

class C0842cf88Event : public CEventBase {
public:
    C0842cf88Event(int arg);
    virtual ~C0842cf88Event();

private:
    CSub0842cf88 m_sub;
};

C0842c988Event::C0842c988Event(int arg) : CEventBase(7, CEvTime(1, 0), 0, 3, arg)
{
}

C0842ca54Event::C0842ca54Event(int arg) : CEventBase(6, CEvTime(1, 0), 0, 3, arg)
{
}

C0842cb20Event::C0842cb20Event(int arg) : CEventBase(5, CEvTime(1, 0), 0, 3, arg)
{
}

C0842cbecEvent::C0842cbecEvent(int arg) : CEventBase(4, CEvTime(1, 0), 0, 3, arg)
{
}

C0842ccb8Event::C0842ccb8Event(int arg) : CEventBase(3, CEvTime(1, 0), 0, 3, arg)
{
}

C0842cd84Event::C0842cd84Event(int arg) : CEventBase(2, CEvTime(1, 0), 0, 3, arg)
{
}

C0842cf88Event::C0842cf88Event(int arg) : CEventBase(1, CEvTime(1, 0), 0, 3, arg)
{
}
