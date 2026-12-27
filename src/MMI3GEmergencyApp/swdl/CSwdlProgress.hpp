#ifndef CSWDLPROGRESS_HPP
#define CSWDLPROGRESS_HPP

#include "framework/core/tscontainers/CHBString.hpp"
#include "swdl/CSwdlTimer.hpp"

struct SSwdlProgress
{
    char mPercent;
    Int16 mResult;
};

class CSwdlProcessEvent;

class CSwdlProcessEventClient : public CHBEventClient
{
public:
    CSwdlProcessEventClient();
    virtual ~CSwdlProcessEventClient();
    virtual void processEvent(CSwdlProcessEvent const& event) = 0;
    static void add(CSwdlProcessEventClient* pClient);
    static void remove(CSwdlProcessEventClient* pClient);

    template <class T>
    static void registerClient(T* pClient)
    {
        add(pClient);
    }

    template <class T>
    static void unregisterClient(T* pClient)
    {
        remove(pClient);
    }
};

class CGProgressCtrl : public CSwdlProcessEventClient
{
private:
    Int16 mNumProcesses;
    Int16 mProcess;
    char mPercent;
    Int16 mResult;
    Int16 mLastError;
    CHBString mText;

public:
    CGProgressCtrl(Int32 numProcesses);
    virtual ~CGProgressCtrl();
    virtual void processEvent(CSwdlProcessEvent const& event);
    virtual void onFinished() = 0;
    virtual void onProgress(SSwdlProgress const& progress) = 0;
    UInt16 getProcess() const;
    UInt16 getNumProcesses() const;
    Int32 getResult() const;
    Int32 getPercent() const;
};

#endif
