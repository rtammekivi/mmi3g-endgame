#ifndef CNAVRESULTCOMMAND_H
#define CNAVRESULTCOMMAND_H

#pragma interface
#include "CHBList.h"
#include "CHBString.h"
#include "CNavCommand.h"

class CNavCommandListener {
public:
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void onFinished(int id);
};

class CNavCommandTarget;

struct CNavCallback {
    int m_entry;
    int m_delta;
};

template <int request> class CNavNotifyCommand : public CNavCommand {
public:
    CNavNotifyCommand(int context);
    virtual ~CNavNotifyCommand();
    virtual void execute();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    CNavCallback m_callback;
};

template <int request> void CNavNotifyCommand<request>::execute()
{
    if (m_listener)
        m_listener->onFinished(m_id);
    if (m_target && m_callback.m_entry) {
        typedef void (*Function)(char *);
        (m_callback.m_entry & 1
             ? *(Function *)(*(char **)((char *)m_target + m_callback.m_delta) + m_callback.m_entry - 1)
             : (Function)m_callback.m_entry)((char *)m_target + m_callback.m_delta);
    }
}

template <class First> struct CNavResult1 {
    CNavResult1();
    ~CNavResult1();

    First m_first;
    int m_reserved[3];
};

template <class First, class FirstArgument>
class CNavResultCommand1 : public CNavResult1<First>, public CNavCommand {
public:
    typedef CNavResult1<First> Result;

    CNavResultCommand1();
    CNavResultCommand1(int context);
    virtual ~CNavResultCommand1();
    virtual void execute();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    CNavCallback m_callback;
    CHBList<Result> m_results;
};

template <class First, class FirstArgument>
CNavResultCommand1<First, FirstArgument>::CNavResultCommand1()
    : m_context(0), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
}

template <class First, class FirstArgument>
CNavResultCommand1<First, FirstArgument>::CNavResultCommand1(int context)
    : m_context(context), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
}

template <class First, class FirstArgument>
void CNavResultCommand1<First, FirstArgument>::execute()
{
    this->m_first = m_results[0].m_first;
    m_results.remove(0, 0);
    if (m_listener)
        m_listener->onFinished(m_id);
    if (m_target && m_callback.m_entry) {
        typedef void (*Function)(char *, FirstArgument);
        (m_callback.m_entry & 1
             ? *(Function *)(*(char **)((char *)m_target + m_callback.m_delta) + m_callback.m_entry - 1)
             : (Function)m_callback.m_entry)((char *)m_target + m_callback.m_delta, this->m_first);
    }
}

template <class First, class Second> struct CNavResult2 {
    CNavResult2();
    ~CNavResult2();

    First m_first;
    Second m_second;
    int m_reserved[2];
};

template <class First, class Second, class FirstArgument, class SecondArgument>
class CNavResultCommand2 : public CNavResult2<First, Second>, public CNavCommand {
public:
    typedef CNavResult2<First, Second> Result;

    CNavResultCommand2();
    CNavResultCommand2(int context);
    virtual ~CNavResultCommand2();
    virtual void execute();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    CNavCallback m_callback;
    CHBList<Result> m_results;
};

template <class First, class Second, class FirstArgument, class SecondArgument>
CNavResultCommand2<First, Second, FirstArgument, SecondArgument>::CNavResultCommand2()
    : m_context(0), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
}

template <class First, class Second, class FirstArgument, class SecondArgument>
CNavResultCommand2<First, Second, FirstArgument, SecondArgument>::CNavResultCommand2(int context)
    : m_context(context), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
}

template <class First, class Second, class FirstArgument, class SecondArgument>
void CNavResultCommand2<First, Second, FirstArgument, SecondArgument>::execute()
{
    this->m_first = m_results[0].m_first;
    this->m_second = m_results[0].m_second;
    m_results.remove(0, 0);
    if (m_listener)
        m_listener->onFinished(m_id);
    if (m_target && m_callback.m_entry) {
        typedef void (*Function)(char *, FirstArgument, SecondArgument);
        (m_callback.m_entry & 1
             ? *(Function *)(*(char **)((char *)m_target + m_callback.m_delta) + m_callback.m_entry - 1)
             : (Function)m_callback.m_entry)((char *)m_target + m_callback.m_delta, this->m_first, this->m_second);
    }
}

template <class First, class Second, class Third> struct CNavResult3 {
    CNavResult3();
    ~CNavResult3();

    First m_first;
    Second m_second;
    Third m_third;
    int m_reserved[2];
};

template <class First, class Second, class Third, class FirstArgument, class SecondArgument, class ThirdArgument>
class CNavResultCommand3 : public CNavResult3<First, Second, Third>, public CNavCommand {
public:
    typedef CNavResult3<First, Second, Third> Result;

    CNavResultCommand3();
    CNavResultCommand3(int context);
    virtual ~CNavResultCommand3();
    virtual void execute();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    CNavCallback m_callback;
    CHBList<Result> m_results;
};

template <class First, class Second, class Third, class FirstArgument, class SecondArgument, class ThirdArgument>
CNavResultCommand3<First, Second, Third, FirstArgument, SecondArgument, ThirdArgument>::CNavResultCommand3()
    : m_context(0), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
    this->m_third = Third();
}

template <class First, class Second, class Third, class FirstArgument, class SecondArgument, class ThirdArgument>
CNavResultCommand3<First, Second, Third, FirstArgument, SecondArgument, ThirdArgument>::CNavResultCommand3(int context)
    : m_context(context), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
    this->m_third = Third();
}

template <class First, class Second, class Third, class FirstArgument, class SecondArgument, class ThirdArgument>
void CNavResultCommand3<First, Second, Third, FirstArgument, SecondArgument, ThirdArgument>::execute()
{
    this->m_first = m_results[0].m_first;
    this->m_second = m_results[0].m_second;
    this->m_third = m_results[0].m_third;
    m_results.remove(0, 0);
    if (m_listener)
        m_listener->onFinished(m_id);
    if (m_target && m_callback.m_entry) {
        typedef void (*Function)(char *, FirstArgument, SecondArgument, ThirdArgument);
        (m_callback.m_entry & 1
             ? *(Function *)(*(char **)((char *)m_target + m_callback.m_delta) + m_callback.m_entry - 1)
             : (Function)m_callback.m_entry)((char *)m_target + m_callback.m_delta, this->m_first, this->m_second,
                 this->m_third);
    }
}

template <class First, class Second, class Third, class Fourth> struct CNavResult4 {
    CNavResult4();
    ~CNavResult4();

    First m_first;
    Second m_second;
    Third m_third;
    Fourth m_fourth;
    int m_reserved[2];
};

template <class First, class Second, class Third, class Fourth, class FirstArgument, class SecondArgument,
    class ThirdArgument, class FourthArgument>
class CNavResultCommand4 : public CNavResult4<First, Second, Third, Fourth>, public CNavCommand {
public:
    typedef CNavResult4<First, Second, Third, Fourth> Result;

    CNavResultCommand4();
    CNavResultCommand4(int context);
    virtual ~CNavResultCommand4();
    virtual void execute();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    CNavCallback m_callback;
    CHBList<Result> m_results;
};

template <class First, class Second, class Third, class Fourth, class FirstArgument, class SecondArgument,
    class ThirdArgument, class FourthArgument>
CNavResultCommand4<First, Second, Third, Fourth, FirstArgument, SecondArgument, ThirdArgument,
    FourthArgument>::CNavResultCommand4()
    : m_context(0), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
    this->m_third = Third();
    Fourth fourth;
    this->m_fourth = fourth;
}

template <class First, class Second, class Third, class Fourth, class FirstArgument, class SecondArgument,
    class ThirdArgument, class FourthArgument>
CNavResultCommand4<First, Second, Third, Fourth, FirstArgument, SecondArgument, ThirdArgument,
    FourthArgument>::CNavResultCommand4(int context)
    : m_context(context), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
    this->m_third = Third();
    Fourth fourth;
    this->m_fourth = fourth;
}

template <class First, class Second, class Third, class Fourth, class FirstArgument, class SecondArgument,
    class ThirdArgument, class FourthArgument>
void CNavResultCommand4<First, Second, Third, Fourth, FirstArgument, SecondArgument, ThirdArgument,
    FourthArgument>::execute()
{
    this->m_first = m_results[0].m_first;
    this->m_second = m_results[0].m_second;
    this->m_third = m_results[0].m_third;
    this->m_fourth = m_results[0].m_fourth;
    m_results.remove(0, 0);
    if (m_listener)
        m_listener->onFinished(m_id);
    if (m_target && m_callback.m_entry) {
        typedef void (*Function)(char *, FirstArgument, SecondArgument, ThirdArgument, FourthArgument);
        (m_callback.m_entry & 1
             ? *(Function *)(*(char **)((char *)m_target + m_callback.m_delta) + m_callback.m_entry - 1)
             : (Function)m_callback.m_entry)((char *)m_target + m_callback.m_delta, this->m_first, this->m_second,
                 this->m_third, this->m_fourth);
    }
}

template <class First, class Second, class Third, class Fourth, class Fifth> struct CNavResult5 {
    CNavResult5();
    ~CNavResult5();

    First m_first;
    Second m_second;
    Third m_third;
    Fourth m_fourth;
    Fifth m_fifth;
    int m_reserved[2];
};

template <class First, class Second, class Third, class Fourth, class Fifth, class FirstArgument,
    class SecondArgument, class ThirdArgument, class FourthArgument, class FifthArgument>
class CNavResultCommand5 : public CNavResult5<First, Second, Third, Fourth, Fifth>, public CNavCommand {
public:
    typedef CNavResult5<First, Second, Third, Fourth, Fifth> Result;

    CNavResultCommand5();
    CNavResultCommand5(int context);
    virtual ~CNavResultCommand5();
    virtual void execute();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    CNavCallback m_callback;
    CHBList<Result> m_results;
};

template <class First, class Second, class Third, class Fourth, class Fifth, class FirstArgument,
    class SecondArgument, class ThirdArgument, class FourthArgument, class FifthArgument>
CNavResultCommand5<First, Second, Third, Fourth, Fifth, FirstArgument, SecondArgument, ThirdArgument, FourthArgument,
    FifthArgument>::CNavResultCommand5()
    : m_context(0), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
    this->m_third = Third();
    this->m_fourth = Fourth();
    this->m_fifth = Fifth();
}

template <class First, class Second, class Third, class Fourth, class Fifth, class FirstArgument,
    class SecondArgument, class ThirdArgument, class FourthArgument, class FifthArgument>
CNavResultCommand5<First, Second, Third, Fourth, Fifth, FirstArgument, SecondArgument, ThirdArgument, FourthArgument,
    FifthArgument>::CNavResultCommand5(int context)
    : m_context(context), m_listener(0), m_target(0), m_callback(), m_results(4)
{
    this->m_first = First();
    this->m_second = Second();
    this->m_third = Third();
    this->m_fourth = Fourth();
    this->m_fifth = Fifth();
}

template <class First, class Second, class Third, class Fourth, class Fifth, class FirstArgument,
    class SecondArgument, class ThirdArgument, class FourthArgument, class FifthArgument>
void CNavResultCommand5<First, Second, Third, Fourth, Fifth, FirstArgument, SecondArgument, ThirdArgument,
    FourthArgument, FifthArgument>::execute()
{
    this->m_first = m_results[0].m_first;
    this->m_second = m_results[0].m_second;
    this->m_third = m_results[0].m_third;
    this->m_fourth = m_results[0].m_fourth;
    this->m_fifth = m_results[0].m_fifth;
    m_results.remove(0, 0);
    if (m_listener)
        m_listener->onFinished(m_id);
    if (m_target && m_callback.m_entry) {
        typedef void (*Function)(char *, FirstArgument, SecondArgument, ThirdArgument, FourthArgument, FifthArgument);
        (m_callback.m_entry & 1
             ? *(Function *)(*(char **)((char *)m_target + m_callback.m_delta) + m_callback.m_entry - 1)
             : (Function)m_callback.m_entry)((char *)m_target + m_callback.m_delta, this->m_first, this->m_second,
                 this->m_third, this->m_fourth, this->m_fifth);
    }
}

#endif
