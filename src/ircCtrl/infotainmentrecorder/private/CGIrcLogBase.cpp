#include "infotainmentrecorder/private/CGIrcLogBase.hpp"
#include "infotainmentrecorder/private/IrcUtil.hpp"

namespace GIrc
{
CGIrcLogEntryListener::CGIrcLogEntryListener()
{
}

CGIrcLogEntryListener::~CGIrcLogEntryListener()
{
}

CGIrcLogBase::CGIrcLogBase(UInt16 u16FunctionID, EDevIrcLogTypeID logID, UInt8 u8MaxBackupCount)
    : mu16FunctionID(u16FunctionID), mLogID(logID), mu8MaxBackupCount(u8MaxBackupCount)
{
}

CGIrcLogBase::~CGIrcLogBase()
{
}

bool CGIrcLogBase::writeLogToFile(UInt8 instanceID)
{
    bool bRet = false;
    CHBString file = getFile(instanceID);
    if (!file.isEmpty())
    {
        if (gi32VerboseLevel > 3)
        {
            printLog("#file '%s':\n", file.getBuffer());
        }
        CGIrcFileIOStream storage;
        if (isEmpty())
        {
            if (isModified())
            {
                storage.unlink(file.getBuffer());
            }
            bRet = true;
        }
        else
        {
            if (storage.open(file.getBuffer(), CGIrcFileIOStream::OF_Write, false))
            {
                if (gi32VerboseLevel > 3)
                {
                    printLog("    open! writing...\n");
                }
                Int32 i32Size = writeBuffer(storage);
                if (gi32VerboseLevel > 3)
                {
                    printLog("    written %d bytes.\n", i32Size);
                }
                bRet = true;
                clearModified();
            }
            else if (gi32VerboseLevel > 0)
            {
                printError("  failed to open file %s\n", file.getBuffer());
            }
            storage.close();
            if (gi32VerboseLevel > 3)
            {
                printLog("    closed!\n");
            }
        }
    }
    return bRet;
}

void CGIrcLogBase::addCallback(CGIrcLogEntryListener* callBack)
{
    if (callBack && mCallbacks.find(callBack) == -1)
    {
        mCallbacks.push_back(callBack);
    }
}

void CGIrcLogBase::removeCallback(CGIrcLogEntryListener* callBack)
{
    if (callBack)
    {
        Int32 idx = mCallbacks.find(callBack);
        if (idx != -1)
        {
            mCallbacks.erase(idx);
        }
    }
}

bool CGIrcLogBase::isCallbackActive(CGIrcLogEntryListener* callBack) const
{
    Int32 idx = -1;
    if (callBack)
    {
        idx = mCallbacks.find(callBack);
    }
    return idx != -1;
}

void CGIrcLogBase::reportNewItem(CGIrcLogEntry& item)
{
    CGIrcLogEntryListener* callBack;
    for (Int32 idx = mCallbacks.size() - 1; idx >= 0; --idx)
    {
        callBack = mCallbacks[idx];
        if (callBack)
        {
            if (gi32VerboseLevel > 9)
            {
                printLog("Report new log entry %p to callback %p\n", &item, callBack);
            }
            callBack->newLogItem(*this, item);
        }
    }
}
}
