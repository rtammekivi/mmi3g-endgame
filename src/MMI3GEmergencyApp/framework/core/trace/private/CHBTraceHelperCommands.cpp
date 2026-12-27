#include <stdio.h>
#include "framework/core/trace/CHBTraceCommand.hpp"
#include "framework/core/trace/private/CHBTraceHelper.hpp"

void CHBTraceHelper::callCallback(CHBTraceCommand const& command)
{
    UInt16 callbackID = 0;
    command.readData(callbackID);
    if (callbackID < mCallbackManager.getCount())
    {
        UInt16 act = 0;
        command.readData(act);
        UInt32 result = mCallbackManager.call(act, callbackID, command.getData());
        CHBTraceMessageData msg(HBTraceTypes::TRACE_MSG_CALL_RESULT, HBTraceTypes::CALL_RESULT_TYPE_OK, 0);
        msg.getBodyToWrite().writeUInt32(mProcessID);
        msg.getBodyToWrite().writeUInt32(callbackID);
        msg.getBodyToWrite().writeUInt16(act);
        msg.getBodyToWrite().writeUInt16(0);
        msg.getBodyToWrite().writeUInt32(result);
        msg.setTraceDataLen(msg.getBody().size());
        sendTraceMessage(msg);
    }
}

void CHBTraceHelper::handleCommand(UInt32 command, UInt32 value)
{
    switch (command)
    {
    case HBTraceTypes::IPC_CODE_GET_PROCESS_INFO:
        sendProcessInfo();
        break;
    case HBTraceTypes::IPC_CODE_SET_SILENT_MODE:
        mScopeManager.setProcessSilent(value != 0);
        break;
    case HBTraceTypes::IPC_CODE_GET_SCOPE_LIST:
        sendScopeList();
        break;
    case HBTraceTypes::IPC_CODE_SET_FILTER:
        mScopeManager.setFilter(value & 0xffff, value >> 16);
        break;
    case HBTraceTypes::IPC_CODE_SET_FILTER_RANGE:
    {
        Int16 firstID = value;
        UInt16 data = value >> 16;
        mScopeManager.setFilterRange(firstID, firstID + (data >> 8) - 1, data);
        break;
    }
    case HBTraceTypes::IPC_CODE_SET_MEDIA:
    {
        UInt16 scopeID = value;
        mScopeManager.setMediaRange(scopeID, scopeID, value >> 16);
        break;
    }
    case HBTraceTypes::IPC_CODE_SET_MEDIA_RANGE:
    {
        Int16 firstID = value;
        UInt16 data = value >> 16;
        mScopeManager.setMediaRange(firstID, firstID + (data >> 8) - 1, data);
        break;
    }
    case HBTraceTypes::IPC_CODE_GET_CALLBACK_COUNT:
        sendCallbackCount();
        break;
    case HBTraceTypes::IPC_CODE_GET_CALLBACK_LIST:
        sendCallbackList();
        break;
    case HBTraceTypes::IPC_CODE_GET_MEDIA_LIST:
    {
        CHBTraceMessageData msg(HBTraceTypes::TRACE_MSG_MEDIA_LIST, HBTraceTypes::TRACE_MSG_SUBTYPE_NONE, 0);
        msg.getBodyToWrite().writeUInt32(mProcessID);
        UInt32 i = 0;
        for (UInt8 media = HBTraceTypes::MEDIA_SMALLEST; media <= HBTraceTypes::MEDIA_LARGEST; media <<= 1)
        {
            if (mMediaInfos[i].pFunction != 0 && mMediaInfos[i].pFunction != sendToNowhere)
            {
                msg.getBodyToWrite().writeUInt8(media);
                msg.getBodyToWrite().writeString(mMediaInfos[i].pName,
                    HBTraceTypes::MAX_TRACE_SIZE - msg.getBody().size(), 0);
            }
            ++i;
        }
        msg.setTraceDataLen(msg.getBody().size());
        sendTraceMessage(msg);
        break;
    }
    case HBTraceTypes::IPC_CODE_CALL_SCOPE_FLASH:
        switch (value)
        {
        case HBTraceTypes::SCOPE_FLASH_ERASE:
            killPersistent();
            break;
        case HBTraceTypes::SCOPE_FLASH_CREATE:
            storePersistent();
            break;
        }
        break;
    case HBTraceTypes::IPC_CODE_RELOAD_PERSISTENCE:
        reloadPersistence();
        break;
    default:
        fprintf(stderr, "Unknown command %d:%d\n", command, value);
        break;
    }
}
