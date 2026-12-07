/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CEvTimeC1Eii=0x08084d62 _ZN7CEvTimeD1Ev=0x08084da2 _ZN10CEventBaseC2EiRK7CEvTimeiii=0x085236bc _ZN9E087834c8C2Ei=0x087834c8 _ZTV9E087834c8=0x095f0438 _ZN9E087a0f9cC2Ei=0x087a0f9c _ZTV9E087a0f9c=0x09602080 _ZN9E08783894C2Ei=0x08783894 _ZTV9E08783894=0x095f0448 _ZN7S783874C1Ev=0x08783874 */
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

class E087834c8 : public CEventBase {
public:
    E087834c8(int arg);
    virtual ~E087834c8();

private:
    int m_24;
};

class E087a0f9c : public CEventBase {
public:
    E087a0f9c(int arg);
    virtual ~E087a0f9c();

private:
    short m_24;
};

class S783874 {
public:
    S783874();
    int m_pad;
};

class E08783894 : public CEventBase {
public:
    E08783894(int arg);
    virtual ~E08783894();

private:
    S783874 m_24;
};

E087834c8::E087834c8(int arg) : CEventBase(1, CEvTime(1, 0), 0, 3, arg), m_24(0)
{
}

E087a0f9c::E087a0f9c(int arg) : CEventBase(1, CEvTime(1, 0), 0, 3, arg), m_24(0)
{
}

E08783894::E08783894(int arg) : CEventBase(2, CEvTime(1, 0), 0, 3, arg)
{
}
