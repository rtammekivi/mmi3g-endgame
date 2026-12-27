#ifndef CSWDLPROCESSEVENT_HPP
#define CSWDLPROCESSEVENT_HPP

#include "framework/core/itc/CHBEvent.hpp"

class CSwdlProcessState
{
private:
    UInt8 mState;
    UInt16 mStep;
    UInt16 mNumSteps;
    UInt8 mProgress;

public:
    CSwdlProcessState(CSwdlProcessState const& state);
};

class CSwdlProcessEvent : public CHBEvent
{
private:
    CSwdlProcessState mState;

public:
    CSwdlProcessEvent(CSwdlProcessState const& state);
    virtual ~CSwdlProcessEvent();
};

#endif
