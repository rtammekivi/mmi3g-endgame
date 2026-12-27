#ifndef CASWDLSCRIPTMANAGER_HPP
#define CASWDLSCRIPTMANAGER_HPP

#include "framework/core/containers/CHBStringVector.hpp"
#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlTimer.hpp"

struct SScript
{
    CHBString mPath;
    CHBString mName;
    UInt32 mCrc;
    UInt32 mMaxTime;

    SScript()
        : mMaxTime(15)
    {
    }
};

class CASWDLScriptManager : public CSwdlTimerListener
{
private:
    typedef THBVector<SScript> ScriptVector;

    ScriptVector mPreScripts;
    ScriptVector mPostScripts;
    bool mIsPreScript;
    Int32 mType;
    Int32 mIndex;
    CHBString mFileName;
    CSwdlTimer mTimer;

    ScriptVector& getScripts() { return mIsPreScript ? mPreScripts : mPostScripts; }
    bool isFinished();
    void removeFiles();
    bool checkCrc(UInt32 crc, UInt8 const* pData, UInt32 size);
    bool readScript(SScript& script, bool isPreScript, CHBString const& device);
    bool start(SScript const& script);
    bool startNext();
    bool isBoloModeNeeded(CHBString const& name, CHBStringVector const& updateSteps);
    void queueScripts(Int32 type, CHBStringVector const& updateSteps, CHBString const& suffix, ScriptVector& scripts,
        bool isPreScript);

public:
    CASWDLScriptManager();
    virtual ~CASWDLScriptManager();
    virtual void onTimer(CHBTimerEvent const& event);
    bool run(bool isPreScript);
    bool isRunning();
    void queue(Int32 type, CHBStringVector const& updateSteps);
};

#endif
