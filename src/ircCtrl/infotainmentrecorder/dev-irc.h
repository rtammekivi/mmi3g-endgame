#ifndef DEV_IRC_H
#define DEV_IRC_H

#include "framework/core/containers/THBVector.hpp"
#include "framework/core/oswrapper/CHBMutex.hpp"
#include "infotainmentrecorder/CGIrcConfig.hpp"
#include "infotainmentrecorder/GIrcTypes.hpp"
#include "infotainmentrecorder/GMapTypes.hpp"
#include "infotainmentrecorder/IIrcNewLogEntry.hpp"

namespace GIrc
{
#pragma pack(2)
struct tTimestamp
{
    UInt32 mSysTick;
    UInt16 mTimerID16;
};

struct tCommandHeader
{
    UInt16 length;
    UInt16 sequencenumber;
    UInt8 command;
    UInt16 functionId;
};

struct tBlockinfo
{
    UInt16 FunctionID;
    UInt8 InstanceID;
    UInt32 Filesize;
    UInt16 Blocksize;
    UInt16 Blockcount;
};

struct tfiledata
{
    UInt16 FunctionID;
    UInt8 InstanceID;
    UInt16 Blocknumber;
    char Blockdata[2048];
};

struct tLogEntryCmdData
{
    UInt32 timestamp;
    union
    {
        UInt8 u8Data[400];
        UInt32 ui32Data[100];
    } data;
};

struct SClientToDevIrc
{
    tCommandHeader header;
    union
    {
        struct
        {
            UInt8 instance;
            UInt16 blockNumber;
        } logfile;
        UInt16 parameter;
        char data[2048];
        tLogEntryCmdData logEntry;
    } data;
};

#pragma pack()

struct CPNavManeuverElement
{
    Int32 mElement;
    UInt8 mDirection;
    UInt8 mAttribute;
};

struct CGIrcLogEntry
{
    typedef CGIrcOStream tOStream;
    typedef CGIrcIStream tIStream;
    tTimestamp stamp;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcLogEntry& operator=(CGIrcLogEntry const&);
    virtual ~CGIrcLogEntry();
};

enum EDevIrcLogTypeID
{
    LogType_Custom = -3,
    LogType_Invalid = -1,
    LogType_Timer = 512,
    LogType_Exception = 1026,
    LogType_WatchDog = 1027,
    LogType_OnOff = 1028,
    LogType_Audio = 1030,
    LogType_KeyBoard = 1031,
    LogType_Panel = 1032,
    LogType_Misc = 1033,
    LogType_Memory = 1034,
    LogType_Tel = 1040,
    LogType_TelDrop = 1041,
    LogType_BT = 1042,
    LogType_GenPB = 1043,
    LogType_TelException = 1044,
    LogType_BTDevices = 1045,
    LogType_USB = 1046,
    LogType_SD = 1047,
    LogType_Nav = 1048,
    LogType_DRIVE = 1049,
    LogType_ENV = 1050,
    LogType_Media = 1051,
    LogType_Sds = 1052,
    LogType_Display = 1053,
    LogType_Diagnosis = 1054,
    LogType_sysconfig = 1055,
    LogType_SETTINGS = 1056,
    LogType_Trigger = 1057,
    LogType_TelExit = 1058,
    LogType_TunerIRQ = 1059,
    LogType_MOST = 1061,
    LogType_MapInfo = 1062,
    LogType_TELHFPLOG = 1063,
    LogType_TimerRU = 1536,
    LogType_ExceptionRU = 1538,
    LogType_WatchDogRU = 1539,
    LogType_OnOffRU = 1540,
    LogType_AudioRU = 1542,
    LogType_MiscRU = 1545,
    LogType_MemoryRU = 1546,
    LogType_Tuner_HWRU = 1547
};

enum EOnOfflogSelector
{
    wake_up_reason = 0,
    last_current_MMI = 1,
    last_selected_MMI = 2,
    current_MMI_state = 3,
    selected_MMI_state = 4,
    terminal_S15 = 5,
    state_transition = 6,
    shutdown_reason = 7,
    timer_start = 8,
    timer_stop = 9,
    timer_expire = 10,
    enum_mileage = 11,
    enum_ophours = 12
};

enum ETelHfpLogSelector
{
    CallDrop = 0,
    StaticData = 1
};

enum EMapInfoLogSelector
{
    HBLogEntry = 0,
    AWLogEntry = 1
};

enum ENavLogSelector
{
    StateOfOperation = 0,
    DatabaseState = 1,
    TmcInfo = 2,
    LocationDescr = 3,
    StartRouteGuidance = 4,
    StopRouteGuidance = 5,
    ReCalcRoutes = 6,
    Maneuver = 7,
    SatRec = 8,
    RGStarted = 9,
    Calibration = 10,
    NavEvent = 11,
    AWNavError = 12
};

struct CGIrcTimerLogEntry : public CGIrcLogEntry
{
    UInt16 year;
    UInt8 month;
    UInt8 day;
    UInt8 hour;
    UInt8 minute;
    UInt8 sec;
    CHBString mSWRelease;
    char mSerialNumber[14];
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTimerLogEntry& operator=(CGIrcTimerLogEntry const&);
};

struct CGIrcMemoryLogEntry : public CGIrcLogEntry
{
    UInt16 FreeMem;
    UInt16 MaxBlock;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcMemoryLogEntry& operator=(CGIrcMemoryLogEntry const&);
};

struct CGIrcMemoryRULogEntry : public CGIrcMemoryLogEntry
{
    static EDevIrcLogTypeID const LogID;
};

struct CGIrcExceptionLogEntry : public CGIrcLogEntry
{
    CHBString taskname;
    UInt32 processid;
    UInt32 threadid;
    UInt8 signal;
    UInt32 ip;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcExceptionLogEntry& operator=(CGIrcExceptionLogEntry const&);
};

struct CGIrcExceptionRULogEntry : public CGIrcExceptionLogEntry
{
    static EDevIrcLogTypeID const LogID;
};

struct CGIrcOnOffLogEntry : public CGIrcLogEntry
{
    EOnOfflogSelector selector;
    UInt8 data;
    UInt32 interval;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcOnOffLogEntry& operator=(CGIrcOnOffLogEntry const&);
};

struct CGIrcOnOffRULogEntry : public CGIrcLogEntry
{
    UInt32 ophours;
    UInt8 selector;
    UInt8 data;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcOnOffRULogEntry& operator=(CGIrcOnOffRULogEntry const&);
};

struct CGIrcAudioLogEntry : public CGIrcLogEntry
{
    UInt8 functiontype;
    UInt8 FBlock;
    UInt8 instance;
    UInt8 SourceSink;
    UInt64 MostChannels;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcAudioLogEntry& operator=(CGIrcAudioLogEntry const&);
};

struct CGIrcAudioRULogEntry : public CGIrcAudioLogEntry
{
    static EDevIrcLogTypeID const LogID;
};

struct CGIrcKeyBoardLogEntry : public CGIrcLogEntry
{
    struct
    {
        UInt16 Keycode:7;
        UInt16 Reserved:4;
        UInt16 KeySource:3;
        UInt16 KeyAction:2;
    } keydata;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcKeyBoardLogEntry& operator=(CGIrcKeyBoardLogEntry const&);
};

struct CGIrcHMIPanelLogEntry : public CGIrcLogEntry
{
    UInt32 PanelId;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcHMIPanelLogEntry& operator=(CGIrcHMIPanelLogEntry const&);
};

struct CGIrcMiscLogEntry : public CGIrcLogEntry
{
    CHBString source;
    UInt8 type;
    CHBString message;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcMiscLogEntry& operator=(CGIrcMiscLogEntry const&);
};

struct CGIrcMiscRULogEntry : public CGIrcMiscLogEntry
{
    static EDevIrcLogTypeID const LogID;
};

struct CGIrcWatchDogLogEntry : public CGIrcLogEntry
{
    CHBString taskName;
    CHBString threadName;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcWatchDogLogEntry& operator=(CGIrcWatchDogLogEntry const&);
};

struct CGIrcWatchDogRULogEntry : public CGIrcLogEntry
{
    UInt8 wDogErrorId;
    UInt8 wDogErrorData;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcWatchDogRULogEntry& operator=(CGIrcWatchDogRULogEntry const&);
};

struct CGIrcGenericLogEntry : public CGIrcLogEntry
{
    CHBString message;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcGenericLogEntry& operator=(CGIrcGenericLogEntry const&);
};

struct CGIrcTimerRULogEntry : public CGIrcTimerLogEntry
{
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTimerRULogEntry& operator=(CGIrcTimerRULogEntry const&);
};

struct CGIrcTunerHWRULogEntry : public CGIrcLogEntry
{
    UInt8 selector;
    UInt8 reason;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTunerHWRULogEntry& operator=(CGIrcTunerHWRULogEntry const&);
};

struct CGIrcTelLogEntry : public CGIrcLogEntry
{
    UInt32 TelBoots;
    UInt32 TelCalls;
    UInt32 TelDuration;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTelLogEntry& operator=(CGIrcTelLogEntry const&);
};

struct CGIrcTelDropLogEntry : public CGIrcLogEntry
{
    UInt32 droppedCalls;
    CHBString reason;
    CHBString cell_info;
    CHBString GPS_time_loc;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTelDropLogEntry& operator=(CGIrcTelDropLogEntry const&);
};

struct CGIrcBTLogEntry : public CGIrcLogEntry
{
    UInt32 BT_reboot;
    UInt32 BT_link_loss_handset;
    UInt32 BT_link_loss_mobile;
    UInt32 SIMAP_conn_BTHS_1;
    UInt32 SIMAP_conn_BTHS_2;
    UInt32 SIMAP_duration_BTHS_1;
    UInt32 SIMAP_duration_BTHS_2;
    UInt32 SIMAP_conn_Mobile;
    UInt32 SIMAP_duration_mobile;
    UInt32 HFP_conn_mobile;
    UInt32 HFP_duration_mobile;
    UInt32 A2DP_conn_1;
    UInt32 A2DP_duration_1;
    UInt32 A2DP_conn_2;
    UInt32 A2DP_duration_2;
    UInt32 BT_HFPCalldrops;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcBTLogEntry& operator=(CGIrcBTLogEntry const&);
};

struct CGIrcGenPBLogEntry : public CGIrcLogEntry
{
    UInt8 selector;
    CHBString AdressError;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcGenPBLogEntry& operator=(CGIrcGenPBLogEntry const&);
};

struct CGIrcTelExceptionLogEntry : public CGIrcLogEntry
{
    UInt8 selector;
    CHBString Exception;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTelExceptionLogEntry& operator=(CGIrcTelExceptionLogEntry const&);
};

struct CGIrcBTDevicesLogEntry : public CGIrcLogEntry
{
    CHBString BTAddress[20];
    CHBString BTNAME[20];
    CHBString BTLinkkey[20];
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcBTDevicesLogEntry& operator=(CGIrcBTDevicesLogEntry const&);
};

struct CGIrcUSBLogEntry : public CGIrcLogEntry
{
    UInt32 vendorID;
    UInt32 productID;
    UInt8 classcode;
    UInt8 subclasscode;
    UInt8 protocolcode;
    UInt8 speedclass;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcUSBLogEntry& operator=(CGIrcUSBLogEntry const&);
};

struct CGIrcSDLogEntry : public CGIrcLogEntry
{
    UInt32 factoryID;
    UInt8 cardtype;
    UInt8 flags;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcSDLogEntry& operator=(CGIrcSDLogEntry const&);
};

struct CGIrcMediaLogEntry : public CGIrcLogEntry
{
    CHBString codec;
    UInt32 bitrate;
    UInt32 samplerate;
    UInt32 error;
    CHBString fileformat;
    bool audio;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcMediaLogEntry& operator=(CGIrcMediaLogEntry const&);
};

struct CGIrcTriggerLogEntry : public CGIrcLogEntry
{
    UInt8 trigger;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTriggerLogEntry& operator=(CGIrcTriggerLogEntry const&);
};

struct CGIrcBTTelLogEntry : public CGIrcLogEntry
{
    CHBString Provider_HFP;
    CHBString BT_ADD_HFP;
    CHBString IMEI_HFP;
    CHBString SYS_Name_HFP;
    CHBString MFGR_HFP;
    CHBString SW_Version_HFP;
    CHBString Driver_HFP;
    CHBString RSSI_HFP;
    CHBString GPS_time;
    static EDevIrcLogTypeID const LogID;
    ETelHfpLogSelector selector;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcBTTelLogEntry& operator=(CGIrcBTTelLogEntry const&);
};

struct CGIrcTelExitLogEntry : public CGIrcLogEntry
{
    CHBString exit;
    CHBString cellInfo;
    CHBString gpstime;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTelExitLogEntry& operator=(CGIrcTelExitLogEntry const&);
};

struct CGIrcTunerInterruptLogEntry : public CGIrcLogEntry
{
    UInt8 cause;
    CHBString program;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcTunerInterruptLogEntry& operator=(CGIrcTunerInterruptLogEntry const&);
};

struct CGIrcMOSTLogEntry : public CGIrcLogEntry
{
    UInt8 selector;
    UInt16 data;
    CHBUInt16Vector fblockkeylist;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcMOSTLogEntry& operator=(CGIrcMOSTLogEntry const&);
};

struct CGIrcDiagnosisLogEntry : public CGIrcLogEntry
{
    CHBString DtcName;
    UInt8 Status;
    UInt8 Priority;
    UInt8 OccurenceCounter;
    UInt8 UnlearnCounter;
    UInt32 Mileage;
    UInt8 TimeIndication;
    CHBBuffer DateAndTime;
    UInt8 LengthIndicatorFreezeFrame;
    CHBBuffer ExtendedFreezeFrames;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcDiagnosisLogEntry& operator=(CGIrcDiagnosisLogEntry const&);
};

struct CGIrcMapInfoLogEntry : public CGIrcLogEntry
{
    Int32 MapState;
    Int32 ZoomLevel;
    GMap::EMapDayNight Color;
    GMap::EGMapOrientation Orientation;
    GMap::EGMapMode MapType;
    UInt32 ZoomLevelM;
    UInt8 AutoZoom;
    UInt8 MapColors;
    UInt8 MainMapOrientation;
    UInt8 MainMapType;
    bool DrawRoutes;
    bool HighwayMap;
    bool ParkingMapViewMode;
    bool LeftMap;
    UInt8 LeftMapOrientation;
    UInt8 LeftMapType;
    bool TrafficEventArrows;
    bool Landmarks3d;
    bool MemoryPointNames;
    UInt8 Landmarks_2d;
    bool TrafficEventIcons;
    EMapInfoLogSelector selector;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcMapInfoLogEntry& operator=(CGIrcMapInfoLogEntry const&);
};

struct CGIrcSdsLogEntry : public CGIrcLogEntry
{
    UInt32 StartState;
    UInt32 ConfidenceLevel;
    CHBString Reaction;
    CHBString RecognizedCmd;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcSdsLogEntry& operator=(CGIrcSdsLogEntry const&);
};

struct CGIrcNavLogEntry : public CGIrcLogEntry
{
    Int8 NaviState;
    Int8 NaviStateOfOperation;
    CHBString DBPosition;
    CHBString DBVersion;
    CHBString TmcInfoString;
    CHBString LocDescription;
    Int32 StartGpsLattitude;
    Int32 StartGpsLongitude;
    Int32 DestGpsLattitude;
    Int32 DestGpsLongitude;
    Int8 VoiceMode;
    CHBString RouteCriteria;
    UInt32 Distance2Dest;
    UInt32 Time2Dest;
    NavStopReason ReasonForStop;
    CHBString Routes;
    CPNavManeuverElement NextManeuver;
    Int32 SatReceiption;
    Int8 Reason;
    Int32 RouteProfile;
    Int32 RouteOptCost;
    Int32 RouteOptHwy;
    Int32 RouteOptToll;
    Int32 DistanceToDestinationM;
    Int32 TimeToDestinationMin;
    Int8 Sensor;
    Int32 DifferencePercentage;
    UInt32 NumberOfCalibration;
    CHBString Event;
    UInt8 Code1;
    UInt8 Code2;
    UInt32 Adr;
    UInt32 Tskid;
    ENavLogSelector selector;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcNavLogEntry& operator=(CGIrcNavLogEntry const&);
};

struct CGIrcDriveLogEntry : public CGIrcLogEntry
{
    unsigned char driveid;
    unsigned char tempstate;
    unsigned char power;
    unsigned char speed;
    Int32 temp;
    Int32 errorcode;
    Int32 asensekey;
    Int32 ascq;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcDriveLogEntry& operator=(CGIrcDriveLogEntry const&);
};

struct CGIrcEnvLogEntry : public CGIrcLogEntry
{
    EEnvLogSelector selector;
    UInt32 data;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcEnvLogEntry& operator=(CGIrcEnvLogEntry const&);
};

struct SourceSettings
{
    Int8 treble;
    Int8 bass;
};

struct SettingsData
{
    Int8 timer_setting;
    Int8 gala;
    Int8 balance;
    Int8 fader;
    Int8 vkf;
    Int8 anounce;
    Int8 lowering;
    Int8 sdslevel;
    Int8 tellevel;
    SourceSettings sources[10];
};

struct CGIrcSettingsLogEntry : public CGIrcLogEntry
{
    SettingsData data;
    static EDevIrcLogTypeID const LogID;
    virtual Int32 readFromStream(tIStream&);
    virtual Int32 writeToStream(tOStream&);
    CGIrcSettingsLogEntry& operator=(CGIrcSettingsLogEntry const&);
};

enum EDevIrcCommands
{
    NotificationOn = 0,
    NotificationOff = 1,
    GetBlockinfo = 2,
    GetLogfile = 3,
    Startoperation = 4,
    Data = 5,
    Error = 6,
    Status = 7,
    WriteEntry = 8,
    FlushFiles = 9,
    FlushReady = 10,
    EnableTriggers = 11
};

enum EDevIrcFunctionID
{
    BlockInfo = 1280,
    Logfiletransfer = 1281,
    SessionControl = 1282,
    LogFileInit = 1283,
    SaveLog = 1284
};

enum EIrcLogErrorTypes
{
    NoError = 0,
    ReadError = 1,
    UnknownFileError = 2,
    SessionError = 3,
    BlockNumberOutOfRange = 4,
    WriteError = 5
};

class CGIrcCommand
{
    friend class CGIrcConnection;

public:
    typedef CGIrcOStream tOStream;
    typedef CGIrcIStream tIStream;
protected:
    SClientToDevIrc mRequest;
    tCommandHeader mResponseHeader;
    UInt16 mErrorInfo;
public:
    EDevIrcCommands getResponseCommand() const;
    UInt16 getErrorInfo() const;
protected:
    CGIrcCommand();
    virtual ~CGIrcCommand();
    virtual bool writeToStream(tOStream&) = 0;
    virtual bool readResponse(tIStream&) = 0;
    void writeRequestToStream(tOStream&);
    bool readResponseHeaderFromStream(tIStream&);
};

class CGIrcConnection
{
protected:
    CHBString mDeviceName;
    CGIrcFileIOStream mIOStream;
    CHBMutex mMutex;
public:
    CGIrcConnection(char const*);
    bool open();
    void close();
    typedef CGIrcOStream tOStream;
    tOStream& getOutputStream();
    typedef CGIrcIStream tIStream;
    tIStream& getInputStream();
    bool executeCommand(CGIrcCommand&);
};

class CGIrcCommandNotify : public CGIrcCommand
{
protected:
    CHBUInt16Vector mvMappingFunctionID;
    CHBUInt32Vector mvMappingType;
public:
    void setNotification(UInt16, bool);
    UInt16 getResponseFunctionID();
    bool readNotifyHeaderFromStream(tIStream&);
    CGIrcLogEntry* readLogEntry(UInt16, tIStream&);
    CGIrcLogEntry* createLogEntryForFunctionID(UInt16);
    void configureLogTypes(CGIrcConfig&);
    void setLogTypeForFunctionID(UInt16, EDevIrcLogTypeID);
protected:
    virtual bool writeToStream(tOStream&);
    virtual bool readResponse(tIStream&);
    EDevIrcLogTypeID getLogTypeForFunctionID(UInt16);
};

class CGIrcCommandGetBlockInfo : public CGIrcCommand
{
protected:
    tBlockinfo* mpData;
    Int32 mi32BlockCount;
public:
    CGIrcCommandGetBlockInfo();
    virtual ~CGIrcCommandGetBlockInfo();
    Int32 getResponseBlockCount() const;
    tBlockinfo const* getResponseBlock(Int32) const;
    bool readBlockInfoFromStream(tBlockinfo&, tIStream&);
protected:
    virtual bool writeToStream(tOStream&);
    virtual bool readResponse(tIStream&);
};

class CGIrcCommandGetLogFile : public CGIrcCommand
{
protected:
    Int32 mi32BlockDataSize;
    tfiledata mFileData;
public:
    void setBlockRequest(UInt16, UInt8, UInt16);
    Int32 getResponseBlockDataSize() const;
    __attribute__((noinline)) tfiledata const* getResponseFileData() const { return &mFileData; }
protected:
    virtual bool writeToStream(tOStream&);
    virtual bool readResponse(tIStream&);
};

class CGIrcCommandStartOperation : public CGIrcCommand
{
public:
    void setSessionControlCommand(bool);
    void setInternalCommand(EDevIrcFunctionID, UInt16);
protected:
    virtual bool writeToStream(tOStream&);
    virtual bool readResponse(tIStream&);
};

inline EDevIrcCommands CGIrcCommand::getResponseCommand() const
{
    return static_cast<EDevIrcCommands>(mResponseHeader.command);
}

inline UInt16 CGIrcCommand::getErrorInfo() const
{
    return mErrorInfo;
}

inline UInt16 CGIrcCommandNotify::getResponseFunctionID()
{
    return mResponseHeader.functionId;
}

inline Int32 CGIrcCommandGetBlockInfo::getResponseBlockCount() const
{
    return mi32BlockCount;
}

inline void CGIrcCommandGetLogFile::setBlockRequest(UInt16 functionId, UInt8 instance, UInt16 blockNumber)
{
    mRequest.header.functionId = functionId;
    mRequest.data.logfile.instance = instance;
    mRequest.data.logfile.blockNumber = blockNumber;
}

inline Int32 CGIrcCommandGetLogFile::getResponseBlockDataSize() const
{
    return mi32BlockDataSize;
}

inline void CGIrcCommandStartOperation::setSessionControlCommand(bool bSessionOn)
{
    mRequest.header.functionId = SessionControl;
    mRequest.data.parameter = bSessionOn ? 1 : 2;
}

inline void CGIrcCommandStartOperation::setInternalCommand(EDevIrcFunctionID cmd, UInt16 parameter)
{
    mRequest.header.functionId = cmd;
    mRequest.data.parameter = parameter;
}
}

#endif
