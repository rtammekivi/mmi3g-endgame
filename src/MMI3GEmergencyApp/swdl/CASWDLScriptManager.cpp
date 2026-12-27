#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CASWDLMetaInfo.hpp"
#include "swdl/CASWDLScriptManager.hpp"
#include "swdl/CEmergencySwdlDevCtrl.hpp"
#include "swdl/CSwdlFile.hpp"
#include "swdl/CSwdlFlash.hpp"
#include "swdl/SwdlAssert.hpp"
#include "swdl/SwdlRetry.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLScriptManager_trace);

bool CASWDLScriptManager::isFinished()
{
    CSwdlFileIn file;
    return file.exists(CSwdlString("/tmp/SWDLScript.Result"), false);
}

void CASWDLScriptManager::removeFiles()
{
    CSwdlFileOut file;
    file.remove("/tmp/SWDLScript.Result");
    if (!mFileName.isEmpty())
    {
        file.remove(mFileName);
    }
}

bool CASWDLScriptManager::checkCrc(UInt32 crc, UInt8 const* pData, UInt32 size)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    CASWDLMetaInfo* pMetaInfo = CEmergencySwdlDevCtrl::getMetaInfo();
    if (pMetaInfo->hasKey("skipCRC") || pMetaInfo->hasKey("skipScriptCRC"))
    {
        localTraceServerScope.sendFormattedMessage("Script: CRC is skipped");
        return true;
    }
    CSwdlCrc32 check(true);
    for (UInt32 i = 0; i < size; ++i)
    {
        check.add(pData[i]);
    }
    if (localTraceServerScope.isTraceFlagSet(0x40))
    {
        localTraceServerScope.sendMessageUnconditionally("Script: CRC 0x%x vs 0x%x",
            check.getValue(), crc);
    }
#line 364
    return HB_CHEAP_VERIFY(check.getValue() == crc);
}

bool CASWDLScriptManager::readScript(SScript& script, bool isPreScript, CHBString const& device)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    CASWDLMetaInfo* pMetaInfo = CEmergencySwdlDevCtrl::getMetaInfo();
    CSwdlString section(CSwdlString("[") + CSwdlString(device) + "]");
    CSwdlString path(pMetaInfo->getValue(section, isPreScript ? "scriptPre" : "scriptPost"));
    CSwdlString name(pMetaInfo->getValue(section, isPreScript ? "scriptPreName" : "scriptPostName"));
    CSwdlString crc(pMetaInfo->getValue(section, isPreScript ? "scriptPreCRC" : "scriptPostCRC"));
    CSwdlString maxTime(pMetaInfo->getValue(section, isPreScript ? "scriptPreMaxTime" : "scriptPostMaxTime"));
    if (path.isEmpty() || name.isEmpty() || crc.isEmpty() || maxTime.isEmpty())
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Script: Empty string for '%s' (%d): %s %s %s %s",
                device.getBuffer(), isPreScript, path.getBuffer(), name.getBuffer(), crc.getBuffer(),
                maxTime.getBuffer());
        }
        return false;
    }
    if (path.startsWith("./"))
    {
        script.mPath = (CEmergencySwdlDevCtrl::getSourcePath() + "/" + path).getString();
    }
    else
    {
        script.mPath = path.getString();
    }
    script.mName = name.getString();
    sscanf(crc.getBuffer(), "%x", &script.mCrc);
    sscanf(maxTime.getBuffer(), "%u", &script.mMaxTime);
    return true;
}

bool CASWDLScriptManager::start(SScript const& script)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    removeFiles();
    CSwdlFileIn source;
    if (!source.open(script.mPath, true, true))
    {
        localTraceServerScope.sendFormattedError("Script: openFile %s failed (get)", script.mPath.getBuffer());
        return false;
    }
    CSwdlBuffer buffer(new UInt8[0x80000], true);
    UInt32 size = 0;
    if (!source.read(buffer.get(), 0x80000, size))
    {
        localTraceServerScope.sendFormattedError("Script: getBlock failed (%s)", script.mPath.getBuffer());
        return false;
    }
    source.close();
    if (!checkCrc(script.mCrc, buffer.get(), size))
    {
        localTraceServerScope.sendFormattedError("Script: CRC NOK %s", script.mPath.getBuffer());
        return false;
    }
    srand(time(0));
    mFileName.format("/tmp/SWDLscript%.8d.sh", rand());
    CSwdlFileOut file;
    file.create(mFileName);
    if (!file.open(mFileName.getBuffer(), true))
    {
        localTraceServerScope.sendFormattedError("Script: openFile %s failed (write) %s", mFileName.getBuffer(),
            script.mPath.getBuffer());
        return false;
    }
    if (!file.write(buffer.get(), size))
    {
        localTraceServerScope.sendFormattedError("Script: writeBlock failed %s", script.mPath.getBuffer());
        return false;
    }
    file.close();
    if (retryChmod(mFileName.getBuffer(), S_IRWXU) != 0)
    {
        localTraceServerScope.sendFormattedError("Script: chmod failed %s %s", script.mPath.getBuffer(),
            mFileName.getBuffer());
        return false;
    }
    if (localTraceServerScope.isTraceFlagSet(0x40))
    {
        localTraceServerScope.sendMessageUnconditionally("Script: Start %s (%s)", script.mPath.getBuffer(),
            mFileName.getBuffer());
    }
    runCommand((mFileName + " &").getBuffer());
    mTimer.start(script.mMaxTime * 1000, 1);
    return true;
}

CASWDLScriptManager::~CASWDLScriptManager()
{
}

CASWDLScriptManager::CASWDLScriptManager()
    : mIsPreScript(false),
      mType(0),
      mIndex(-1),
      mTimer(*this, "SWDLScriptMgr")
{
}

bool CASWDLScriptManager::isBoloModeNeeded(CHBString const& name, CHBStringVector const& updateSteps)
{
    CHBString::const_iterator end = name.find("\\");
    CHBString device(name.getLeft(end));
    CASWDLMetaInfo* pMetaInfo = CEmergencySwdlDevCtrl::getMetaInfo();
    CSwdlString mode(pMetaInfo->getValue(CSwdlString("[") + CSwdlString(device.getBuffer()) + "]",
        "NeedMuIocBoloMode"));
    CHBString line(CHBString("Phase3Device = ") + device);
    bool isPhase3Device = false;
    for (Int32 i = 0; i < updateSteps.size(); ++i)
    {
        if (updateSteps[i] == line)
        {
            isPhase3Device = true;
            break;
        }
    }
    return mode == "true" || isPhase3Device;
}

bool CASWDLScriptManager::startNext()
{
    ScriptVector& scripts = getScripts();
    for (; mIndex < scripts.size(); ++mIndex)
    {
        if (start(scripts[mIndex]))
        {
            break;
        }
    }
    return mIndex < scripts.size();
}

bool CASWDLScriptManager::run(bool isPreScript)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    mIsPreScript = isPreScript;
    if (getScripts().size() == 0)
    {
        localTraceServerScope.sendFormattedMessage("Script: No scripts found (%d)", isPreScript);
        return false;
    }
    mIndex = 0;
    return startNext();
}

bool CASWDLScriptManager::isRunning()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    if (mIndex == -1)
    {
        return false;
    }
    if (isFinished())
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Script: %s finished", getScripts()[mIndex].mPath.getBuffer());
        }
        mTimer.stop();
        ++mIndex;
        return startNext();
    }
    return true;
}

void CASWDLScriptManager::onTimer(CHBTimerEvent const& event)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    if (mTimer.isExpired(event))
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Script: MaxTime for %s (%s)",
                getScripts()[mIndex].mPath.getBuffer(), mFileName.getBuffer());
        }
        ++mIndex;
        if (!startNext())
        {
            mIndex = -1;
        }
    }
}

void CASWDLScriptManager::queueScripts(Int32 type, CHBStringVector const& updateSteps, CHBString const& suffix,
    ScriptVector& scripts, bool isPreScript)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLScriptManager_trace);
    scripts.clear();
    CHBStringVector devices;
    for (UInt16 i = 0; i < updateSteps.size(); ++i)
    {
        CHBString const& line = updateSteps[i];
        if (line[0] == '[')
        {
            CHBString::const_iterator end = line.find(suffix);
            if (end != line.getEnd())
            {
                CHBString section(line.getLeft(end));
                CHBString name(section.getRight(section.getLength() - 1));
                bool isSelected = (type != 0 && isBoloModeNeeded(name, updateSteps))
                    || (type == 0 && isBoloModeNeeded(name, updateSteps));
                if (isSelected)
                {
                    CHBString::const_iterator separator = name.find("\\");
                    CHBString device(name.getLeft(separator));
                    SScript script;
                    if (readScript(script, isPreScript, device))
                    {
                        if (devices.find(device) == -1)
                        {
                            if (localTraceServerScope.isTraceFlagSet(0x40))
                            {
                                localTraceServerScope.sendMessageUnconditionally("Script: Queue %s script %s (%s) for %s",
                                    isPreScript ? "pre" : "post", script.mPath.getBuffer(), script.mName.getBuffer(),
                                    device.getBuffer());
                            }
                            scripts.push_back(script);
                            devices.push_back(device);
                        }
                        else
                        {
                            if (localTraceServerScope.isTraceFlagSet(0x40))
                            {
                                localTraceServerScope.sendMessageUnconditionally(
                                    "Script: Ignore %s script %s (%s) for %s (already queued)",
                                    isPreScript ? "pre" : "post", script.mPath.getBuffer(), script.mName.getBuffer(),
                                    device.getBuffer());
                            }
                        }
                    }
                }
            }
        }
    }
}

void CASWDLScriptManager::queue(Int32 type, CHBStringVector const& updateSteps)
{
    mType = type;
    queueScripts(type, updateSteps, "]=TODO;", mPreScripts, true);
    queueScripts(type, updateSteps, "]=DONE;", mPostScripts, false);
}
