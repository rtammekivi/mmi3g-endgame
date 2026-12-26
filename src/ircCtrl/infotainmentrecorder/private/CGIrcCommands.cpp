#include <stdio.h>
#include <string.h>
#include "framework/core/oswrapper/THBLock.hpp"
#include "infotainmentrecorder/dev-irc.h"

namespace GIrc
{
CGIrcConnection::CGIrcConnection(char const* dev)
    : mDeviceName(dev), mMutex(true, false)
{
}

bool CGIrcConnection::open()
{
    return mIOStream.open(mDeviceName.getBuffer(), CGIrcFileIOStream::OF_ReadWrite, false);
}

void CGIrcConnection::close()
{
    mIOStream.close();
}

CGIrcConnection::tOStream& CGIrcConnection::getOutputStream()
{
    return mIOStream;
}

CGIrcConnection::tIStream& CGIrcConnection::getInputStream()
{
    return mIOStream;
}

bool CGIrcConnection::executeCommand(CGIrcCommand& cmd)
{
    CHBMutexLock lock(mMutex);
    if (cmd.writeToStream(getOutputStream()))
    {
        return cmd.readResponse(getInputStream());
    }
    return false;
}

CGIrcCommand::CGIrcCommand()
    : mErrorInfo(0)
{
    memset(&mRequest, 0, sizeof(mRequest));
    memset(&mResponseHeader, 0, sizeof(mResponseHeader));
    mRequest.header.length = 6;
}

CGIrcCommand::~CGIrcCommand()
{
}

bool CGIrcCommand::readResponseHeaderFromStream(tIStream& stream)
{
    memset(&mResponseHeader, 0, sizeof(mResponseHeader));
    UInt32 size = stream.readBuffer(reinterpret_cast<UInt8*>(&mResponseHeader), sizeof(mResponseHeader));
    if (mResponseHeader.command == Error)
    {
        if (mResponseHeader.length + sizeof(mResponseHeader.length) - size >= sizeof(mErrorInfo))
        {
            stream.read(mErrorInfo);
        }
        return false;
    }
    else
    {
        mErrorInfo = 0;
    }
    return size == sizeof(mResponseHeader);
}

void CGIrcCommand::writeRequestToStream(tOStream& stream)
{
    stream.writeBuffer(reinterpret_cast<UInt8 const*>(&mRequest), mRequest.header.length + sizeof(mRequest.header.length));
    ++mRequest.header.sequencenumber;
}

void CGIrcCommandNotify::setNotification(UInt16 i32FunctionID, bool bNotifyMe)
{
    mRequest.header.command = bNotifyMe ? NotificationOn : NotificationOff;
    mRequest.header.functionId = i32FunctionID;
}

bool CGIrcCommandNotify::writeToStream(tOStream& stream)
{
    mRequest.header.length = 6;
    writeRequestToStream(stream);
    return true;
}

bool CGIrcCommandNotify::readResponse(tIStream&)
{
    return true;
}

bool CGIrcCommandNotify::readNotifyHeaderFromStream(tIStream& stream)
{
    if (readResponseHeaderFromStream(stream))
    {
        return mResponseHeader.command == Data;
    }
    return false;
}

CGIrcLogEntry* CGIrcCommandNotify::readLogEntry(UInt16, tIStream& stream)
{
    CGIrcLogEntry* entry = createLogEntryForFunctionID(mRequest.header.functionId);
    if (entry)
    {
        entry->readFromStream(stream);
    }
    return entry;
}

CGIrcLogEntry* CGIrcCommandNotify::createLogEntryForFunctionID(UInt16 functionID)
{
    CGIrcLogEntry* logEntry = 0;
    EDevIrcLogTypeID logID = getLogTypeForFunctionID(functionID);
    switch (logID)
    {
    case LogType_Audio:
        logEntry = new CGIrcAudioLogEntry();
        break;
    case LogType_AudioRU:
        logEntry = new CGIrcAudioRULogEntry();
        break;
    case LogType_OnOff:
        logEntry = new CGIrcOnOffLogEntry();
        break;
    case LogType_OnOffRU:
        logEntry = new CGIrcOnOffRULogEntry();
        break;
    case LogType_Misc:
        logEntry = new CGIrcMiscLogEntry();
        break;
    case LogType_MiscRU:
        logEntry = new CGIrcMiscRULogEntry();
        break;
    case LogType_Panel:
        logEntry = new CGIrcHMIPanelLogEntry();
        break;
    case LogType_Memory:
        logEntry = new CGIrcMemoryLogEntry();
        break;
    case LogType_MemoryRU:
        logEntry = new CGIrcMemoryRULogEntry();
        break;
    case LogType_KeyBoard:
        logEntry = new CGIrcKeyBoardLogEntry();
        break;
    case LogType_Timer:
        logEntry = new CGIrcTimerLogEntry();
        break;
    case LogType_TimerRU:
        logEntry = new CGIrcTimerRULogEntry();
        break;
    case LogType_WatchDog:
        logEntry = new CGIrcWatchDogLogEntry();
        break;
    case LogType_WatchDogRU:
        logEntry = new CGIrcWatchDogRULogEntry();
        break;
    case LogType_Exception:
    case LogType_ExceptionRU:
        logEntry = new CGIrcExceptionLogEntry();
        break;
    case LogType_Custom:
        logEntry = new CGIrcGenericLogEntry();
        break;
    case LogType_Tel:
        logEntry = new CGIrcTelLogEntry();
        break;
    case LogType_TelDrop:
        logEntry = new CGIrcTelDropLogEntry();
        break;
    case LogType_BT:
        logEntry = new CGIrcBTLogEntry();
        break;
    case LogType_GenPB:
        logEntry = new CGIrcGenPBLogEntry();
        break;
    case LogType_TelException:
        logEntry = new CGIrcTelExceptionLogEntry();
        break;
    case LogType_BTDevices:
        logEntry = new CGIrcBTDevicesLogEntry();
        break;
    case LogType_USB:
        logEntry = new CGIrcUSBLogEntry();
        break;
    case LogType_SD:
        logEntry = new CGIrcSDLogEntry();
        break;
    case LogType_Media:
        logEntry = new CGIrcMediaLogEntry();
        break;
    case LogType_Trigger:
        logEntry = new CGIrcTriggerLogEntry();
        break;
    case LogType_Tuner_HWRU:
        logEntry = new CGIrcTunerHWRULogEntry();
        break;
    case LogType_TELHFPLOG:
        logEntry = new CGIrcBTTelLogEntry();
        break;
    case LogType_TunerIRQ:
        logEntry = new CGIrcTunerInterruptLogEntry();
        break;
    case LogType_TelExit:
        logEntry = new CGIrcTelExitLogEntry();
        break;
    case LogType_Diagnosis:
        logEntry = new CGIrcDiagnosisLogEntry();
        break;
    case LogType_MOST:
        logEntry = new CGIrcMOSTLogEntry();
        break;
    case LogType_MapInfo:
        logEntry = new CGIrcMapInfoLogEntry();
        break;
    case LogType_Sds:
        logEntry = new CGIrcSdsLogEntry();
        break;
    case LogType_Nav:
        logEntry = new CGIrcNavLogEntry();
        break;
    case LogType_DRIVE:
        logEntry = new CGIrcDriveLogEntry();
        break;
    case LogType_ENV:
        logEntry = new CGIrcEnvLogEntry();
        break;
    case LogType_SETTINGS:
        logEntry = new CGIrcSettingsLogEntry();
        break;
    }
    return logEntry;
}

void CGIrcCommandNotify::configureLogTypes(CGIrcConfig& config)
{
    char type[100];
    CHBString sParamValue;
    CHBString sParamName;
    UInt16 functionID;
    Int32 bufferCount = config.getIntValue("BufferCount", 0);
    for (Int32 bufIdx = 0; *type == 0 && bufferCount > bufIdx; ++bufIdx)
    {
        sParamName.format("Buffer%d.FunctionID", bufIdx);
        functionID = config.getIntValue(sParamName, 0);
        if (functionID)
        {
            sParamName.format("Buffer%d.Filter", bufIdx);
            sParamValue = config.getStringValue(sParamName, CHBString());
            type[0] = 0;
            sscanf(sParamValue.getBuffer(), "%s ", type);
            if (type[0])
            {
                EDevIrcLogTypeID logID = LogType_Invalid;
                if (stricmp(type, "Audio") == 0)
                {
                    logID = LogType_Audio;
                }
                else if (stricmp(type, "OnOff") == 0)
                {
                    logID = LogType_OnOff;
                }
                else if (stricmp(type, "Misc") == 0)
                {
                    logID = LogType_Misc;
                }
                else if (stricmp(type, "Panel") == 0)
                {
                    logID = LogType_Panel;
                }
                else if (stricmp(type, "Memory") == 0)
                {
                    logID = LogType_Memory;
                }
                else if (stricmp(type, "KeyBoard") == 0)
                {
                    logID = LogType_KeyBoard;
                }
                else if (stricmp(type, "Timer") == 0)
                {
                    logID = LogType_Timer;
                }
                else if (stricmp(type, "WatchDog") == 0)
                {
                    logID = LogType_WatchDog;
                }
                else if (stricmp(type, "Custom") == 0)
                {
                    logID = LogType_Custom;
                }
                else if (stricmp(type, "Timer_RU") == 0)
                {
                    logID = LogType_TimerRU;
                }
                else if (stricmp(type, "TELFIX") == 0)
                {
                    logID = LogType_Tel;
                }
                else if (stricmp(type, "TEL") == 0)
                {
                    logID = LogType_TelDrop;
                }
                else if (stricmp(type, "BTFIX") == 0)
                {
                    logID = LogType_BT;
                }
                else if (stricmp(type, "GEPB") == 0)
                {
                    logID = LogType_GenPB;
                }
                else if (stricmp(type, "TELEXC") == 0)
                {
                    logID = LogType_TelException;
                }
                else if (stricmp(type, "BTDEV") == 0)
                {
                    logID = LogType_BTDevices;
                }
                else if (stricmp(type, "USB") == 0)
                {
                    logID = LogType_USB;
                }
                else if (stricmp(type, "SD") == 0)
                {
                    logID = LogType_SD;
                }
                else if (stricmp(type, "MEDIA") == 0)
                {
                    logID = LogType_Media;
                }
                else if (stricmp(type, "TRIGG") == 0)
                {
                    logID = LogType_Trigger;
                }
                else if (stricmp(type, "TU_HW") == 0)
                {
                    logID = LogType_Tuner_HWRU;
                }
                else if (stricmp(type, "TELHFPLOG") == 0)
                {
                    logID = LogType_TELHFPLOG;
                }
                else if (stricmp(type, "TUNIRQ") == 0)
                {
                    logID = LogType_TunerIRQ;
                }
                else if (stricmp(type, "TELEXI") == 0)
                {
                    logID = LogType_TelExit;
                }
                else if (stricmp(type, "DIAGNOSIS") == 0)
                {
                    logID = LogType_Diagnosis;
                }
                else if (stricmp(type, "MOST") == 0)
                {
                    logID = LogType_MOST;
                }
                else if (stricmp(type, "MAPINFO") == 0)
                {
                    logID = LogType_MapInfo;
                }
                else if (stricmp(type, "SDS") == 0)
                {
                    logID = LogType_Sds;
                }
                else if (stricmp(type, "NAV") == 0)
                {
                    logID = LogType_Nav;
                }
                else if (stricmp(type, "DRIVE") == 0)
                {
                    logID = LogType_DRIVE;
                }
                else if (stricmp(type, "ENV") == 0)
                {
                    logID = LogType_ENV;
                }
                else if (stricmp(type, "SETTINGS") == 0)
                {
                    logID = LogType_SETTINGS;
                }
                if (logID != LogType_Invalid)
                {
                    setLogTypeForFunctionID(functionID, logID);
                }
            }
        }
    }
}

void CGIrcCommandNotify::setLogTypeForFunctionID(UInt16 functionID, EDevIrcLogTypeID logID)
{
    Int32 idx = mvMappingFunctionID.find(functionID);
    if (idx < 0)
    {
        idx = mvMappingFunctionID.size();
        mvMappingFunctionID.push_back(functionID);
    }
    mvMappingType[idx] = logID;
}

EDevIrcLogTypeID CGIrcCommandNotify::getLogTypeForFunctionID(UInt16 functionID)
{
    Int32 idx = mvMappingFunctionID.find(functionID);
    if (idx >= 0)
    {
        return static_cast<EDevIrcLogTypeID>(mvMappingType[idx]);
    }
    return static_cast<EDevIrcLogTypeID>(functionID);
}

bool CGIrcCommandStartOperation::writeToStream(tOStream& stream)
{
    mRequest.header.length = 8;
    mRequest.header.command = Startoperation;
    writeRequestToStream(stream);
    return true;
}

bool CGIrcCommandStartOperation::readResponse(tIStream& stream)
{
    if (readResponseHeaderFromStream(stream))
    {
        return mResponseHeader.command == Status;
    }
    return false;
}

CGIrcCommandGetBlockInfo::CGIrcCommandGetBlockInfo()
    : mpData(0), mi32BlockCount(0)
{
}

CGIrcCommandGetBlockInfo::~CGIrcCommandGetBlockInfo()
{
    if (mpData)
    {
        delete[] mpData;
    }
}

bool CGIrcCommandGetBlockInfo::writeToStream(tOStream& stream)
{
    mRequest.header.length = 6;
    mRequest.header.command = GetBlockinfo;
    writeRequestToStream(stream);
    return true;
}

bool CGIrcCommandGetBlockInfo::readResponse(tIStream& stream)
{
    if (readResponseHeaderFromStream(stream))
    {
        Int32 i32NewBlockCount = (mResponseHeader.length - 6) / sizeof(tBlockinfo);
        if (i32NewBlockCount != mi32BlockCount)
        {
            if (mpData)
            {
                delete[] mpData;
            }
            mpData = new tBlockinfo[i32NewBlockCount];
            mi32BlockCount = i32NewBlockCount;
        }
        tBlockinfo* data = mpData;
        if (data)
        {
            for (int idx = 0; idx < getResponseBlockCount(); ++idx, ++data)
            {
                if (!readBlockInfoFromStream(*data, stream))
                {
                    mi32BlockCount = idx;
                    return false;
                }
            }
        }
        return true;
    }
    return false;
}

bool CGIrcCommandGetBlockInfo::readBlockInfoFromStream(tBlockinfo& blockdata, tIStream& stream)
{
    Int32 size = stream.readBuffer(reinterpret_cast<UInt8*>(&blockdata), sizeof(blockdata));
    return size == sizeof(blockdata);
}

tBlockinfo const* CGIrcCommandGetBlockInfo::getResponseBlock(Int32 idx) const
{
    if (idx >= 0 && mi32BlockCount > idx)
    {
        return mpData ? &mpData[idx] : 0;
    }
    return 0;
}

bool CGIrcCommandGetLogFile::writeToStream(tOStream& stream)
{
    mRequest.header.length = 10;
    mRequest.header.command = GetLogfile;
    writeRequestToStream(stream);
    return true;
}

bool CGIrcCommandGetLogFile::readResponse(tIStream& stream)
{
    if (readResponseHeaderFromStream(stream))
    {
        if (mResponseHeader.command == Data && mResponseHeader.functionId == Logfiletransfer)
        {
            Int32 toRead = mResponseHeader.length - 6;
            if (mi32BlockDataSize <= sizeof(mFileData.Blockdata))
            {
                if (toRead == stream.readBuffer(reinterpret_cast<UInt8*>(&mFileData), toRead))
                {
                    mi32BlockDataSize = toRead - 6;
                    return true;
                }
            }
        }
    }
    mi32BlockDataSize = 0;
    return false;
}
}
