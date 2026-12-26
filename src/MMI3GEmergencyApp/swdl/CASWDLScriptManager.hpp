#ifndef CASWDLSCRIPTMANAGER_HPP
#define CASWDLSCRIPTMANAGER_HPP

#include "framework/core/containers/CHBStringVector.hpp"
#include "swdl/CSwdlString.hpp"

class CASWDLScriptManager
{
private:
    Int32 mData[25];

public:
    CASWDLScriptManager();
    virtual ~CASWDLScriptManager();
    bool run(bool isPreScript);
    bool isRunning();
    void queue(Int32 type, CHBStringVector const& updateSteps);
};

#endif
