#include <string.h>
#include "framework/core/base/HBMemUtilities.hpp"
#include "infotainmentrecorder/dev-irc.h"
#include "infotainmentrecorder/private/GIrcLogs.hpp"
#include "infotainmentrecorder/private/IrcUtil.hpp"

namespace GIrc
{
CGIrcLogEntry::~CGIrcLogEntry()
{
}

Int32 CGIrcLogEntry::readFromStream(tIStream& stream)
{
    Int32 size = 0;
    UInt8 temp[4] = {0, 0, 0, 0};
    UInt32 temp32;
    if (read_8bit_timerid)
    {
        UInt32 mostSysTicks = 0;
        size = stream.readMOST(mostSysTicks);
        stamp.mTimerID16 = mostSysTicks & 0xff;
        stamp.mSysTick = mostSysTicks >> 8;
    }
    else
    {
        size = stream.readMOST(temp[1]);
        size += stream.readMOST(temp[2]);
        size += stream.readMOST(temp[3]);
        memcpy(&temp32, temp, sizeof(temp32));
        stamp.mSysTick = HBMemUtilities::readBigEndian(&temp32);
        size += stream.readMOST(stamp.mTimerID16);
    }
    return size;
}

Int32 CGIrcLogEntry::writeToStream(tOStream& stream)
{
    Int32 size = 0;
    UInt8 temp[4] = {0, 0, 0, 0};
    UInt32 temp32;
    HBMemUtilities::writeBigEndian(&temp32, stamp.mSysTick);
    memcpy(temp, &temp32, sizeof(temp));
    size = stream.writeMOST(temp[1]);
    size += stream.writeMOST(temp[2]);
    size += stream.writeMOST(temp[3]);
    size += stream.writeMOST(stamp.mTimerID16);
    return size;
}

Int32 CGIrcTimerLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(year);
    resultSize += stream.readMOST(month);
    resultSize += stream.readMOST(day);
    resultSize += stream.readMOST(hour);
    resultSize += stream.readMOST(minute);
    resultSize += stream.readMOST(sec);
    unsigned int i;
    UInt8 tmp;
    for (i = 0; i < sizeof(mSerialNumber); ++i)
    {
        resultSize += stream.readMOST(tmp);
        mSerialNumber[i] = tmp;
    }
    resultSize += stream.readMOST(mSWRelease);
    return resultSize;
}

Int32 CGIrcTimerLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(year);
    resultSize += stream.writeMOST(month);
    resultSize += stream.writeMOST(day);
    resultSize += stream.writeMOST(hour);
    resultSize += stream.writeMOST(minute);
    resultSize += stream.writeMOST(sec);
    unsigned int i;
    UInt8 tmp;
    for (i = 0; i < sizeof(mSerialNumber); ++i)
    {
        tmp = mSerialNumber[i];
        resultSize += stream.writeMOST(tmp);
    }
    resultSize += stream.writeMOST(mSWRelease);
    return resultSize;
}

Int32 CGIrcMemoryLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(FreeMem);
    resultSize += stream.readMOST(MaxBlock);
    return resultSize;
}

Int32 CGIrcMemoryLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(FreeMem);
    resultSize += stream.writeMOST(MaxBlock);
    return resultSize;
}

Int32 CGIrcExceptionLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(taskname);
    resultSize += stream.readMOST(processid);
    resultSize += stream.readMOST(threadid);
    resultSize += stream.readMOST(signal);
    resultSize += stream.readMOST(ip);
    return resultSize;
}

Int32 CGIrcExceptionLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(taskname);
    resultSize += stream.writeMOST(processid);
    resultSize += stream.writeMOST(threadid);
    resultSize += stream.writeMOST(signal);
    resultSize += stream.writeMOST(ip);
    return resultSize;
}

Int32 CGIrcOnOffLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    UInt8 u8Temp;
    resultSize += stream.readMOST(u8Temp);
    selector = (EOnOfflogSelector)u8Temp;
    switch (selector)
    {
    case enum_mileage:
    case enum_ophours:
        resultSize += stream.readMOST(interval);
        break;
    case timer_start:
        resultSize += stream.readMOST(data);
        resultSize += stream.readMOST(interval);
        break;
    default:
        resultSize += stream.readMOST(data);
        break;
    }
    return resultSize;
}

Int32 CGIrcOnOffLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    UInt8 u8Temp = selector;
    resultSize += stream.writeMOST(u8Temp);
    switch (selector)
    {
    case enum_mileage:
    case enum_ophours:
        resultSize += stream.writeMOST(interval);
        break;
    case timer_start:
        resultSize += stream.writeMOST(data);
        resultSize += stream.writeMOST(interval);
        break;
    default:
        resultSize += stream.writeMOST(data);
        break;
    }
    return resultSize;
}

Int32 CGIrcOnOffRULogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(selector);
    if (selector != 4)
    {
        resultSize += stream.readMOST(data);
    }
    else
    {
        resultSize += stream.readMOST(ophours);
    }
    return resultSize;
}

Int32 CGIrcOnOffRULogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(selector);
    if (selector != 4)
    {
        resultSize += stream.writeMOST(data);
    }
    else
    {
        resultSize += stream.writeMOST(ophours);
    }
    return resultSize;
}

Int32 CGIrcAudioLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(functiontype);
    resultSize += stream.readMOST(FBlock);
    resultSize += stream.readMOST(instance);
    resultSize += stream.readMOST(SourceSink);
    resultSize += stream.readMOST(MostChannels);
    return resultSize;
}

Int32 CGIrcAudioLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(functiontype);
    resultSize += stream.writeMOST(FBlock);
    resultSize += stream.writeMOST(instance);
    resultSize += stream.writeMOST(SourceSink);
    resultSize += stream.writeMOST(MostChannels);
    return resultSize;
}

Int32 CGIrcKeyBoardLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(*reinterpret_cast<UInt16*>(&keydata));
    return resultSize;
}

Int32 CGIrcKeyBoardLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(*reinterpret_cast<UInt16*>(&keydata));
    return resultSize;
}

Int32 CGIrcHMIPanelLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(PanelId);
    return resultSize;
}

Int32 CGIrcHMIPanelLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(PanelId);
    return resultSize;
}

Int32 CGIrcMiscLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(source);
    resultSize += stream.readMOST(type);
    resultSize += stream.readMOST(message);
    return resultSize;
}

Int32 CGIrcMiscLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(source);
    resultSize += stream.writeMOST(type);
    resultSize += stream.writeMOST(message);
    return resultSize;
}

Int32 CGIrcWatchDogLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(taskName);
    resultSize += stream.readMOST(threadName);
    return resultSize;
}

Int32 CGIrcWatchDogLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(taskName);
    resultSize += stream.writeMOST(threadName);
    return resultSize;
}

Int32 CGIrcWatchDogRULogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(wDogErrorId);
    resultSize += stream.readMOST(wDogErrorData);
    return resultSize;
}

Int32 CGIrcWatchDogRULogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(wDogErrorId);
    resultSize += stream.writeMOST(wDogErrorData);
    return resultSize;
}

Int32 CGIrcGenericLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(message);
    return resultSize;
}

Int32 CGIrcGenericLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(message);
    return resultSize;
}

Int32 CGIrcTimerRULogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(year);
    resultSize += stream.readMOST(month);
    resultSize += stream.readMOST(day);
    resultSize += stream.readMOST(hour);
    resultSize += stream.readMOST(minute);
    resultSize += stream.readMOST(sec);
    unsigned int i;
    UInt8 tmp;
    for (i = 0; i < sizeof(mSerialNumber); ++i)
    {
        resultSize += stream.readMOST(tmp);
        mSerialNumber[i] = tmp;
    }
    resultSize += stream.readMOST(mSWRelease);
    return resultSize;
}

Int32 CGIrcTimerRULogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(year);
    resultSize += stream.writeMOST(month);
    resultSize += stream.writeMOST(day);
    resultSize += stream.writeMOST(hour);
    resultSize += stream.writeMOST(minute);
    resultSize += stream.writeMOST(sec);
    unsigned int i;
    UInt8 tmp;
    for (i = 0; i < sizeof(mSerialNumber); ++i)
    {
        tmp = mSerialNumber[i];
        resultSize += stream.writeMOST(tmp);
    }
    resultSize += stream.writeMOST(mSWRelease);
    return resultSize;
}

Int32 CGIrcTelLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(TelBoots);
    resultSize += stream.readMOST(TelCalls);
    resultSize += stream.readMOST(TelDuration);
    return resultSize;
}

Int32 CGIrcTelLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(TelBoots);
    resultSize += stream.writeMOST(TelCalls);
    resultSize += stream.writeMOST(TelDuration);
    return resultSize;
}

Int32 CGIrcTelDropLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(droppedCalls);
    resultSize += stream.readMOST(reason);
    resultSize += stream.readMOST(cell_info);
    resultSize += stream.readMOST(GPS_time_loc);
    return resultSize;
}

Int32 CGIrcTelDropLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(droppedCalls);
    resultSize += stream.writeMOST(reason);
    resultSize += stream.writeMOST(cell_info);
    resultSize += stream.writeMOST(GPS_time_loc);
    return resultSize;
}

Int32 CGIrcBTLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(BT_reboot);
    resultSize += stream.readMOST(BT_link_loss_handset);
    resultSize += stream.readMOST(BT_link_loss_mobile);
    resultSize += stream.readMOST(SIMAP_conn_BTHS_1);
    resultSize += stream.readMOST(SIMAP_conn_BTHS_2);
    resultSize += stream.readMOST(SIMAP_duration_BTHS_1);
    resultSize += stream.readMOST(SIMAP_duration_BTHS_2);
    resultSize += stream.readMOST(SIMAP_conn_Mobile);
    resultSize += stream.readMOST(SIMAP_duration_mobile);
    resultSize += stream.readMOST(HFP_conn_mobile);
    resultSize += stream.readMOST(HFP_duration_mobile);
    resultSize += stream.readMOST(A2DP_conn_1);
    resultSize += stream.readMOST(A2DP_duration_1);
    resultSize += stream.readMOST(A2DP_conn_2);
    resultSize += stream.readMOST(A2DP_duration_2);
    resultSize += stream.readMOST(BT_HFPCalldrops);
    return resultSize;
}

Int32 CGIrcBTLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(BT_reboot);
    resultSize += stream.writeMOST(BT_link_loss_handset);
    resultSize += stream.writeMOST(BT_link_loss_mobile);
    resultSize += stream.writeMOST(SIMAP_conn_BTHS_1);
    resultSize += stream.writeMOST(SIMAP_conn_BTHS_2);
    resultSize += stream.writeMOST(SIMAP_duration_BTHS_1);
    resultSize += stream.writeMOST(SIMAP_duration_BTHS_2);
    resultSize += stream.writeMOST(SIMAP_conn_Mobile);
    resultSize += stream.writeMOST(SIMAP_duration_mobile);
    resultSize += stream.writeMOST(HFP_conn_mobile);
    resultSize += stream.writeMOST(HFP_duration_mobile);
    resultSize += stream.writeMOST(A2DP_conn_1);
    resultSize += stream.writeMOST(A2DP_duration_1);
    resultSize += stream.writeMOST(A2DP_conn_2);
    resultSize += stream.writeMOST(A2DP_duration_2);
    resultSize += stream.writeMOST(BT_HFPCalldrops);
    return resultSize;
}

Int32 CGIrcGenPBLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(selector);
    resultSize += stream.readMOST(AdressError);
    return resultSize;
}

Int32 CGIrcGenPBLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(selector);
    resultSize += stream.writeMOST(AdressError);
    return resultSize;
}

Int32 CGIrcTelExceptionLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(selector);
    resultSize += stream.readMOST(Exception);
    return resultSize;
}

Int32 CGIrcTelExceptionLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(selector);
    resultSize += stream.writeMOST(Exception);
    return resultSize;
}

Int32 CGIrcBTDevicesLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    for (int i = 0; i < 20; ++i)
    {
        resultSize += stream.readMOST(BTAddress[i]);
        resultSize += stream.readMOST(BTNAME[i]);
        resultSize += stream.readMOST(BTLinkkey[i]);
    }
    return resultSize;
}

Int32 CGIrcBTDevicesLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    for (int i = 0; i < 20; ++i)
    {
        resultSize += stream.writeMOST(BTAddress[i]);
        resultSize += stream.writeMOST(BTNAME[i]);
        resultSize += stream.writeMOST(BTLinkkey[i]);
    }
    return resultSize;
}

Int32 CGIrcUSBLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(vendorID);
    resultSize += stream.readMOST(productID);
    resultSize += stream.readMOST(classcode);
    resultSize += stream.readMOST(subclasscode);
    resultSize += stream.readMOST(protocolcode);
    resultSize += stream.readMOST(speedclass);
    return resultSize;
}

Int32 CGIrcUSBLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(vendorID);
    resultSize += stream.writeMOST(productID);
    resultSize += stream.writeMOST(classcode);
    resultSize += stream.writeMOST(subclasscode);
    resultSize += stream.writeMOST(protocolcode);
    resultSize += stream.writeMOST(speedclass);
    return resultSize;
}

Int32 CGIrcSDLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(factoryID);
    resultSize += stream.readMOST(cardtype);
    resultSize += stream.readMOST(flags);
    return resultSize;
}

Int32 CGIrcSDLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(factoryID);
    resultSize += stream.writeMOST(cardtype);
    resultSize += stream.writeMOST(flags);
    return resultSize;
}

Int32 CGIrcMediaLogEntry::readFromStream(tIStream& stream)
{
    UInt8 is_audio;
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(bitrate);
    resultSize += stream.readMOST(samplerate);
    resultSize += stream.readMOST(error);
    resultSize += stream.readMOST(is_audio);
    if (is_audio == 1)
    {
        audio = true;
    }
    else
    {
        audio = false;
    }
    resultSize += stream.readMOST(codec);
    resultSize += stream.readMOST(fileformat);
    return resultSize;
}

Int32 CGIrcMediaLogEntry::writeToStream(tOStream& stream)
{
    UInt8 is_audio;
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(bitrate);
    resultSize += stream.writeMOST(samplerate);
    resultSize += stream.writeMOST(error);
    if (audio)
    {
        is_audio = 1;
    }
    else
    {
        is_audio = 2;
    }
    resultSize += stream.writeMOST(is_audio);
    resultSize += stream.writeMOST(codec);
    resultSize += stream.writeMOST(fileformat);
    return resultSize;
}

Int32 CGIrcTunerHWRULogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(selector);
    resultSize += stream.readMOST(reason);
    return resultSize;
}

Int32 CGIrcTunerHWRULogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(selector);
    resultSize += stream.writeMOST(reason);
    return resultSize;
}

Int32 CGIrcTriggerLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(trigger);
    return resultSize;
}

Int32 CGIrcTriggerLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(trigger);
    return resultSize;
}

Int32 CGIrcTelExitLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(exit);
    resultSize += stream.readMOST(cellInfo);
    resultSize += stream.readMOST(gpstime);
    return resultSize;
}

Int32 CGIrcTelExitLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(exit);
    resultSize += stream.writeMOST(cellInfo);
    resultSize += stream.writeMOST(gpstime);
    return resultSize;
}

Int32 CGIrcTunerInterruptLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(cause);
    resultSize += stream.readMOST(program);
    return resultSize;
}

Int32 CGIrcTunerInterruptLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(cause);
    resultSize += stream.writeMOST(program);
    return resultSize;
}

Int32 CGIrcBTTelLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    UInt8 temp;
    resultSize += stream.readMOST(temp);
    selector = (ETelHfpLogSelector)temp;
    switch (selector)
    {
    case CallDrop:
        resultSize += stream.readMOST(Provider_HFP);
        resultSize += stream.readMOST(RSSI_HFP);
        resultSize += stream.readMOST(GPS_time);
        break;
    case StaticData:
        resultSize += stream.readMOST(BT_ADD_HFP);
        resultSize += stream.readMOST(IMEI_HFP);
        resultSize += stream.readMOST(SYS_Name_HFP);
        resultSize += stream.readMOST(MFGR_HFP);
        resultSize += stream.readMOST(SW_Version_HFP);
        resultSize += stream.readMOST(Driver_HFP);
        break;
    default:
        if (gi32VerboseLevel > 0)
        {
            printLog("CGIrcBTTelLogEntry::readFromStream: Could not identify event type\n");
        }
        break;
    }
    return resultSize;
}

Int32 CGIrcBTTelLogEntry::writeToStream(tOStream& stream)
{
    UInt8 temp;
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    temp = selector;
    resultSize += stream.writeMOST(temp);
    switch (selector)
    {
    case CallDrop:
        resultSize += stream.writeMOST(Provider_HFP);
        resultSize += stream.writeMOST(RSSI_HFP);
        resultSize += stream.writeMOST(GPS_time);
        break;
    case StaticData:
        resultSize += stream.writeMOST(BT_ADD_HFP);
        resultSize += stream.writeMOST(IMEI_HFP);
        resultSize += stream.writeMOST(SYS_Name_HFP);
        resultSize += stream.writeMOST(MFGR_HFP);
        resultSize += stream.writeMOST(SW_Version_HFP);
        resultSize += stream.writeMOST(Driver_HFP);
        break;
    default:
        if (gi32VerboseLevel > 0)
        {
            printLog("CGIrcBTTelLogEntry::writeToStream: Could not identify event type\n");
        }
        break;
    }
    return resultSize;
}

Int32 CGIrcDiagnosisLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(DtcName);
    resultSize += stream.readMOST(Status);
    resultSize += stream.readMOST(Priority);
    resultSize += stream.readMOST(OccurenceCounter);
    resultSize += stream.readMOST(UnlearnCounter);
    resultSize += stream.readMOST(Mileage);
    resultSize += stream.readMOST(TimeIndication);
    resultSize += stream.readMOST(DateAndTime, 5);
    resultSize += stream.readMOST(LengthIndicatorFreezeFrame);
    resultSize += stream.readMOST(ExtendedFreezeFrames, LengthIndicatorFreezeFrame);
    return resultSize;
}

Int32 CGIrcDiagnosisLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(DtcName);
    resultSize += stream.writeMOST(Status);
    resultSize += stream.writeMOST(Priority);
    resultSize += stream.writeMOST(OccurenceCounter);
    resultSize += stream.writeMOST(UnlearnCounter);
    resultSize += stream.writeMOST(Mileage);
    resultSize += stream.writeMOST(TimeIndication);
    resultSize += stream.writeMOST(DateAndTime, 5);
    resultSize += stream.writeMOST(LengthIndicatorFreezeFrame);
    resultSize += stream.writeMOST(ExtendedFreezeFrames, LengthIndicatorFreezeFrame);
    return resultSize;
}

Int32 CGIrcMOSTLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(selector);
    resultSize += stream.readMOST(data);
    fblockkeylist.clear();
    if (!noFblockKeylist)
    {
        UInt8 size;
        int i;
        UInt16 fblockkey;
        resultSize += stream.readMOST(size);
        fblockkeylist.reserve(size);
        for (i = 0; i < size; ++i)
        {
            resultSize += stream.readMOST(fblockkey);
            fblockkeylist.push_back(fblockkey);
        }
    }
    return resultSize;
}

Int32 CGIrcMOSTLogEntry::writeToStream(tOStream& stream)
{
    Int32 i;
    UInt8 size = fblockkeylist.size();
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(selector);
    resultSize += stream.writeMOST(data);
    resultSize += stream.writeMOST(size);
    for (i = 0; i < size; ++i)
    {
        resultSize += stream.writeMOST(fblockkeylist[i]);
    }
    return resultSize;
}

Int32 CGIrcMapInfoLogEntry::readFromStream(tIStream& stream)
{
    UInt32 temp;
    UInt8 tmp8;
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    if (!becker_only)
    {
        resultSize += stream.readMOST(temp);
        selector = (EMapInfoLogSelector)temp;
    }
    else
    {
        selector = HBLogEntry;
    }
    switch (selector)
    {
    case HBLogEntry:
        resultSize += stream.readMOST(MapState);
        resultSize += stream.readMOST(ZoomLevel);
        resultSize += stream.readMOST(temp);
        Color = (GMap::EMapDayNight)temp;
        resultSize += stream.readMOST(temp);
        Orientation = (GMap::EGMapOrientation)temp;
        resultSize += stream.readMOST(temp);
        MapType = (GMap::EGMapMode)temp;
        break;
    case AWLogEntry:
        resultSize += stream.readMOST(ZoomLevelM);
        resultSize += stream.readMOST(AutoZoom);
        resultSize += stream.readMOST(MapColors);
        resultSize += stream.readMOST(MainMapOrientation);
        resultSize += stream.readMOST(MainMapType);
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            DrawRoutes = true;
        }
        else
        {
            DrawRoutes = false;
        }
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            HighwayMap = true;
        }
        else
        {
            HighwayMap = false;
        }
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            ParkingMapViewMode = true;
        }
        else
        {
            ParkingMapViewMode = false;
        }
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            LeftMap = true;
        }
        else
        {
            LeftMap = false;
        }
        resultSize += stream.readMOST(LeftMapOrientation);
        resultSize += stream.readMOST(LeftMapType);
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            TrafficEventArrows = true;
        }
        else
        {
            TrafficEventArrows = false;
        }
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            Landmarks3d = true;
        }
        else
        {
            Landmarks3d = false;
        }
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            MemoryPointNames = true;
        }
        else
        {
            MemoryPointNames = false;
        }
        resultSize += stream.readMOST(Landmarks_2d);
        resultSize += stream.readMOST(tmp8);
        if (tmp8 == 1)
        {
            TrafficEventIcons = true;
        }
        else
        {
            TrafficEventIcons = false;
        }
        break;
    default:
        if (gi32VerboseLevel > 0)
        {
            printLog("CGIrcMapInfoLogEntry::readFromStream: Could not identify event type\n");
        }
        break;
    }
    return resultSize;
}

Int32 CGIrcMapInfoLogEntry::writeToStream(tOStream& stream)
{
    UInt32 temp;
    UInt8 tmp8;
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    temp = selector;
    resultSize += stream.writeMOST(temp);
    switch (selector)
    {
    case HBLogEntry:
        resultSize += stream.writeMOST(MapState);
        resultSize += stream.writeMOST(ZoomLevel);
        resultSize += stream.writeMOST((UInt32)Color);
        resultSize += stream.writeMOST((UInt32)Orientation);
        resultSize += stream.writeMOST((UInt32)MapType);
        break;
    case AWLogEntry:
        resultSize += stream.writeMOST(ZoomLevelM);
        resultSize += stream.writeMOST(AutoZoom);
        resultSize += stream.writeMOST(MapColors);
        resultSize += stream.writeMOST(MainMapOrientation);
        resultSize += stream.writeMOST(MainMapType);
        if (DrawRoutes)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        if (HighwayMap)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        if (ParkingMapViewMode)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        if (LeftMap)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        resultSize += stream.writeMOST(LeftMapOrientation);
        resultSize += stream.writeMOST(LeftMapType);
        if (TrafficEventArrows)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        if (Landmarks3d)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        if (MemoryPointNames)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        resultSize += stream.writeMOST(Landmarks_2d);
        if (TrafficEventIcons)
        {
            tmp8 = 1;
        }
        else
        {
            tmp8 = 0;
        }
        resultSize += stream.writeMOST(tmp8);
        break;
    default:
        if (gi32VerboseLevel > 0)
        {
            printLog("CGIrcMapInfoLogEntry::WriteToStream: Could not identify event type\n");
        }
        break;
    }
    return resultSize;
}

Int32 CGIrcSdsLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(StartState);
    resultSize += stream.readMOST(ConfidenceLevel);
    resultSize += stream.readMOST(Reaction);
    resultSize += stream.readMOST(RecognizedCmd);
    return resultSize;
}

Int32 CGIrcSdsLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(StartState);
    resultSize += stream.writeMOST(ConfidenceLevel);
    resultSize += stream.writeMOST(Reaction);
    resultSize += stream.writeMOST(RecognizedCmd);
    return resultSize;
}

Int32 CGIrcNavLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    UInt8 temp;
    resultSize += stream.readMOST(temp);
    selector = (ENavLogSelector)temp;
    switch (selector)
    {
    case StateOfOperation:
        resultSize += stream.readMOST(NaviState);
        resultSize += stream.readMOST(NaviStateOfOperation);
        break;
    case DatabaseState:
        resultSize += stream.readMOST(DBPosition);
        resultSize += stream.readMOST(DBVersion);
        break;
    case TmcInfo:
        resultSize += stream.readMOST(TmcInfoString);
        break;
    case LocationDescr:
        resultSize += stream.readMOST(LocDescription);
        break;
    case StartRouteGuidance:
        resultSize += stream.readMOST(StartGpsLattitude);
        resultSize += stream.readMOST(StartGpsLongitude);
        resultSize += stream.readMOST(DestGpsLattitude);
        resultSize += stream.readMOST(DestGpsLongitude);
        resultSize += stream.readMOST(VoiceMode);
        resultSize += stream.readMOST(RouteCriteria);
        break;
    case StopRouteGuidance:
        resultSize += stream.readMOST(Distance2Dest);
        resultSize += stream.readMOST(Time2Dest);
        resultSize += stream.readMOST(temp);
        ReasonForStop = (NavStopReason)temp;
        break;
    case ReCalcRoutes:
        resultSize += stream.readMOST(Routes);
        break;
    case Maneuver:
        resultSize += stream.readMOST(NextManeuver.mElement);
        resultSize += stream.readMOST(NextManeuver.mDirection);
        resultSize += stream.readMOST(NextManeuver.mAttribute);
        break;
    case SatRec:
        resultSize += stream.readMOST(SatReceiption);
        break;
    case RGStarted:
        resultSize += stream.readMOST(Reason);
        resultSize += stream.readMOST(RouteProfile);
        resultSize += stream.readMOST(RouteOptCost);
        resultSize += stream.readMOST(RouteOptHwy);
        resultSize += stream.readMOST(RouteOptToll);
        resultSize += stream.readMOST(DistanceToDestinationM);
        resultSize += stream.readMOST(TimeToDestinationMin);
        break;
    case Calibration:
        resultSize += stream.readMOST(Sensor);
        resultSize += stream.readMOST(DifferencePercentage);
        resultSize += stream.readMOST(NumberOfCalibration);
        break;
    case NavEvent:
        resultSize += stream.readMOST(Event);
        break;
    case AWNavError:
        resultSize += stream.readMOST(Code1);
        resultSize += stream.readMOST(Code2);
        resultSize += stream.readMOST(Adr);
        resultSize += stream.readMOST(Tskid);
        break;
    default:
        if (gi32VerboseLevel > 0)
        {
            printLog("CGIrcNavLogEntry::readFromStream: Could not identify event type\n");
        }
        break;
    }
    return resultSize;
}

Int32 CGIrcNavLogEntry::writeToStream(tOStream& stream)
{
    UInt8 temp;
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    temp = selector;
    resultSize += stream.writeMOST(temp);
    switch (selector)
    {
    case StateOfOperation:
        resultSize += stream.writeMOST(NaviState);
        resultSize += stream.writeMOST(NaviStateOfOperation);
        break;
    case DatabaseState:
        resultSize += stream.writeMOST(DBPosition);
        resultSize += stream.writeMOST(DBVersion);
        break;
    case TmcInfo:
        resultSize += stream.writeMOST(TmcInfoString);
        break;
    case LocationDescr:
        resultSize += stream.writeMOST(LocDescription);
        break;
    case StartRouteGuidance:
        resultSize += stream.writeMOST(StartGpsLattitude);
        resultSize += stream.writeMOST(StartGpsLongitude);
        resultSize += stream.writeMOST(DestGpsLattitude);
        resultSize += stream.writeMOST(DestGpsLongitude);
        resultSize += stream.writeMOST(VoiceMode);
        resultSize += stream.writeMOST(RouteCriteria);
        break;
    case StopRouteGuidance:
        resultSize += stream.writeMOST(Distance2Dest);
        resultSize += stream.writeMOST(Time2Dest);
        temp = ReasonForStop;
        resultSize += stream.writeMOST(temp);
        break;
    case ReCalcRoutes:
        resultSize += stream.writeMOST(Routes);
        break;
    case Maneuver:
        resultSize += stream.writeMOST(NextManeuver.mElement);
        resultSize += stream.writeMOST(NextManeuver.mDirection);
        resultSize += stream.writeMOST(NextManeuver.mAttribute);
        break;
    case SatRec:
        resultSize += stream.writeMOST(SatReceiption);
        break;
    case RGStarted:
        resultSize += stream.writeMOST(Reason);
        resultSize += stream.writeMOST(RouteProfile);
        resultSize += stream.writeMOST(RouteOptCost);
        resultSize += stream.writeMOST(RouteOptHwy);
        resultSize += stream.writeMOST(RouteOptToll);
        resultSize += stream.writeMOST(DistanceToDestinationM);
        resultSize += stream.writeMOST(TimeToDestinationMin);
        break;
    case Calibration:
        resultSize += stream.writeMOST(Sensor);
        resultSize += stream.writeMOST(DifferencePercentage);
        resultSize += stream.writeMOST(NumberOfCalibration);
        break;
    case NavEvent:
        resultSize += stream.writeMOST(Event);
        break;
    case AWNavError:
        resultSize += stream.writeMOST(Code1);
        resultSize += stream.writeMOST(Code2);
        resultSize += stream.writeMOST(Adr);
        resultSize += stream.writeMOST(Tskid);
        break;
    default:
        if (gi32VerboseLevel > 0)
        {
            printLog("CGIrcNavLogEntry::WriteToStream: Could not identify event type\n");
        }
        break;
    }
    return resultSize;
}

Int32 CGIrcEnvLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    UInt8 temp;
    resultSize += stream.readMOST(temp);
    selector = (EEnvLogSelector)temp;
    resultSize += stream.readMOST(data);
    return resultSize;
}

Int32 CGIrcEnvLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    UInt8 temp;
    temp = selector;
    resultSize += stream.writeMOST(temp);
    resultSize += stream.writeMOST(data);
    return resultSize;
}

Int32 CGIrcSettingsLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(data.timer_setting);
    resultSize += stream.readMOST(data.gala);
    resultSize += stream.readMOST(data.balance);
    resultSize += stream.readMOST(data.fader);
    resultSize += stream.readMOST(data.vkf);
    resultSize += stream.readMOST(data.anounce);
    resultSize += stream.readMOST(data.lowering);
    resultSize += stream.readMOST(data.sdslevel);
    resultSize += stream.readMOST(data.tellevel);
    for (unsigned int i = 0; i < 10; ++i)
    {
        resultSize += stream.readMOST(data.sources[i].treble);
        resultSize += stream.readMOST(data.sources[i].bass);
    }
    return resultSize;
}

Int32 CGIrcSettingsLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(data.timer_setting);
    resultSize += stream.writeMOST(data.gala);
    resultSize += stream.writeMOST(data.balance);
    resultSize += stream.writeMOST(data.fader);
    resultSize += stream.writeMOST(data.vkf);
    resultSize += stream.writeMOST(data.anounce);
    resultSize += stream.writeMOST(data.lowering);
    resultSize += stream.writeMOST(data.sdslevel);
    resultSize += stream.writeMOST(data.tellevel);
    for (unsigned int i = 0; i < 10; ++i)
    {
        resultSize += stream.writeMOST(data.sources[i].treble);
        resultSize += stream.writeMOST(data.sources[i].bass);
    }
    return resultSize;
}

Int32 CGIrcDriveLogEntry::readFromStream(tIStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::readFromStream(stream);
    resultSize += stream.readMOST(driveid);
    resultSize += stream.readMOST(tempstate);
    resultSize += stream.readMOST(power);
    resultSize += stream.readMOST(speed);
    resultSize += stream.readMOST(temp);
    resultSize += stream.readMOST(errorcode);
    resultSize += stream.readMOST(asensekey);
    resultSize += stream.readMOST(ascq);
    return resultSize;
}

Int32 CGIrcDriveLogEntry::writeToStream(tOStream& stream)
{
    Int32 resultSize = CGIrcLogEntry::writeToStream(stream);
    resultSize += stream.writeMOST(driveid);
    resultSize += stream.writeMOST(tempstate);
    resultSize += stream.writeMOST(power);
    resultSize += stream.writeMOST(speed);
    resultSize += stream.writeMOST(temp);
    resultSize += stream.writeMOST(errorcode);
    resultSize += stream.writeMOST(asensekey);
    resultSize += stream.writeMOST(ascq);
    return resultSize;
}
}
