#ifndef CGIRCLOGBASE_HPP
#define CGIRCLOGBASE_HPP

#include "framework/core/containers/THBPtrVector.hpp"
#include "infotainmentrecorder/dev-irc.h"

namespace GIrc
{
class CGIrcLogBase;

class CGIrcLogEntryListener
{
public:
    virtual void newLogItem(CGIrcLogBase& log, CGIrcLogEntry& item) = 0;
    CGIrcLogEntryListener();
    virtual ~CGIrcLogEntryListener();
};

class CGIrcLogBase
{
public:
    typedef CGIrcOStream tOStream;
    typedef CGIrcIStream tIStream;
    typedef THBPtrVector<CGIrcLogEntryListener> tNewLogItemCallbackVector;

protected:
    tNewLogItemCallbackVector mCallbacks;
    UInt16 mu16FunctionID;
    EDevIrcLogTypeID mLogID;
    UInt8 mu8MaxBackupCount;

public:
    bool writeLogToFile(UInt8 instanceID);
    virtual bool decodeData(tLogEntryCmdData const& cmdData, Int32 dataSize) = 0;
    void addCallback(CGIrcLogEntryListener* callBack);
    void removeCallback(CGIrcLogEntryListener* callBack);
    bool isCallbackActive(CGIrcLogEntryListener* callBack) const;
    virtual Int32 readBuffer(tIStream& stream) = 0;
    virtual Int32 writeBuffer(tOStream& stream) = 0;
    virtual void clearBuffer() = 0;
    virtual CHBString const& getName() const = 0;
    virtual CHBString const getFile(UInt8 instanceID) const = 0;
    virtual bool isModified() const = 0;
    virtual void clearModified() = 0;
    virtual bool isEmpty() const = 0;
    UInt16 getFunctionID() const;
    EDevIrcLogTypeID getLogID() const;
    virtual void dumpState() = 0;
    UInt8 getMaxBackupCount() const;

protected:
    CGIrcLogBase(UInt16 u16FunctionID, EDevIrcLogTypeID logID, UInt8 u8MaxBackupCount);
    virtual ~CGIrcLogBase();
    void reportNewItem(CGIrcLogEntry& item);
};

inline UInt16 CGIrcLogBase::getFunctionID() const
{
    return mu16FunctionID;
}

inline EDevIrcLogTypeID CGIrcLogBase::getLogID() const
{
    return mLogID;
}

inline UInt8 CGIrcLogBase::getMaxBackupCount() const
{
    return mu8MaxBackupCount;
}
}

#endif
