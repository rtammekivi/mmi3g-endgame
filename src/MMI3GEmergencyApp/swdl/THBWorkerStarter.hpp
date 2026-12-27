#ifndef THBWORKERSTARTER_HPP
#define THBWORKERSTARTER_HPP

#include "framework/core/oswrapper/CHBThread.hpp"

template <class W, class P>
class THBWorkerStarter
{
private:
    P const& mParam;

    THBWorkerStarter(P const& param)
        : mParam(param)
    {
    }
    static void run(void* pArgument, CHBThread* pThread);

public:
    static HBOSTypes::ThreadContextID start(P const& param, char const* pThreadName);
};

template <class W, class P>
HBOSTypes::ThreadContextID THBWorkerStarter<W, P>::start(P const& param, char const* pThreadName)
{
    THBWorkerStarter<W, P> starter(param);
    return CHBThread::start(run, &starter, pThreadName);
}

template <class W, class P>
void THBWorkerStarter<W, P>::run(void* pArgument, CHBThread* pThread)
{
    W worker(static_cast<THBWorkerStarter<W, P>*>(pArgument)->mParam);
    pThread->run(worker);
}

template <class W, class P1, class P2>
class THBWorkerStarter2
{
private:
    P1 const& mParam1;
    P2 const& mParam2;

    THBWorkerStarter2(P1 const& param1, P2 const& param2)
        : mParam1(param1),
          mParam2(param2)
    {
    }
    static void run(void* pArgument, CHBThread* pThread);

public:
    static HBOSTypes::ThreadContextID start(P1 const& param1, P2 const& param2, char const* pThreadName);
};

template <class W, class P1, class P2>
HBOSTypes::ThreadContextID THBWorkerStarter2<W, P1, P2>::start(P1 const& param1, P2 const& param2,
    char const* pThreadName)
{
    THBWorkerStarter2<W, P1, P2> starter(param1, param2);
    return CHBThread::start(run, &starter, pThreadName);
}

template <class W, class P1, class P2>
void THBWorkerStarter2<W, P1, P2>::run(void* pArgument, CHBThread* pThread)
{
    THBWorkerStarter2<W, P1, P2>* pStarter = static_cast<THBWorkerStarter2<W, P1, P2>*>(pArgument);
    W worker(pStarter->mParam1, pStarter->mParam2);
    pThread->run(worker);
}

#endif
