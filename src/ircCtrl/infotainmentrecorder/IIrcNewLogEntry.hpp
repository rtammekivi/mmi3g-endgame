#ifndef IIRCNEWLOGENTRY_HPP
#define IIRCNEWLOGENTRY_HPP

#include "framework/core/tscontainers/CHBString.hpp"

namespace GIrc
{
enum EAudioLogOperation
{
    Reserved = 0,
    ALLOCATING = 1,
    ALLOCATED = 2,
    ALLOC_ERROR = 3,
    DEALLOCATING = 4,
    DEALLOCATED = 5,
    DEALLOC_ERROR = 6,
    CONNECTING = 7,
    CONNECTED = 8,
    CONN_ERROR = 9,
    DISCONNECTING = 10,
    DISCONNECTED = 11,
    DISCONN_ERROR = 12,
    MUTE = 13,
    DEMUTE = 14,
    VOL_NULL = 15,
    VOL_ERROR = 16,
    VOL_AVAILABLE = 17,
    START_Anouncement = 18,
    STOP_Anouncement = 19
};

typedef EAudioLogOperation TAudioOperation;

enum BTConnection
{
    SIMAP_Handset_1 = 0,
    SIMAP_Handset_2 = 1,
    SIMAP_Mobile = 2,
    HFP = 3,
    A2DP_1 = 4,
    A2DP_2 = 5
};

typedef BTConnection TBTConnection;

enum Powerstates
{
    PowerDownDelay_started = 0,
    PowerDownDelay_stopped = 1,
    PowerDownDelay_auto = 2,
    BTVisibility_off = 3,
    BTVisibility_on = 4,
    BTVisibility_auto = 5
};

typedef Powerstates TPowerstates;

enum GeneralPhonebook
{
    BTLinkLoss = 0,
    TelBookFailure = 1,
    CAllStackFailure = 2,
    SMSDownloadFailure = 3
};

typedef GeneralPhonebook TGeneralPhonebook;

enum TELException
{
    TCTRL_Exception = 0,
    BTCTRL_Exception = 1
};

enum AudioFileFormat
{
    UnknownFormat = 0,
    Plain = 1,
    AVI = 2,
    Mpg = 3
};

typedef AudioFileFormat TAudioFileFormat;

enum NavStopReason
{
    ManualStop = 0,
    DestReached = 1
};

enum EEnvLogSelector
{
    Voltage = 0,
    Fottemp = 1
};

enum auto_zoom_t
{
    AUTO_ZOOM_ON = 0,
    AUTO_ZOOM_INTERSECTION = 1,
    AUTO_ZOOM_OFF = 2
};

enum map_colors_t
{
    MAP_COLORS_DAY = 0,
    MAP_COLORS_NIGHT = 1,
    MAP_COLORS_AUTO = 2
};

enum map_orientation_t
{
    MAP_ORIENTATION_NORTH_UP = 0,
    MAP_ORIENTATION_HEADING_UP = 1,
    MAP_ORIENTATION_AUTO = 2
};

enum map_type_t
{
    MAP_TYPE_POSITION = 0,
    MAP_TYPE_POSITION_3D = 1,
    MAP_TYPE_OVERVIEW = 2,
    MAP_TYPE_OVERVIEW_3D = 3
};

enum landmarks_2d_t
{
    MAP_LANDMARK_SETTING_ONE = 0,
    MAP_LANDMARK_SETTING_TWO = 1,
    MAP_LANDMARK_SETTING_THREE = 2,
    MAP_LANDMARK_SETTING_FOUR = 3
};

struct map_info_t
{
    Int32 zoom_level_m;
    auto_zoom_t auto_zoom;
    map_colors_t map_colors;
    map_orientation_t main_map_orientation;
    map_type_t main_map_type;
    bool draw_routes;
    bool highway_map;
    bool parking_map_view_mode;
    bool left_map;
    map_orientation_t left_map_orientation;
    map_type_t left_map_type;
    bool traffic_event_arrows;
    bool landmarks_3d;
    bool memory_point_names;
    landmarks_2d_t landmarks_2d;
    bool traffic_event_icons;
};

enum route_reason_t
{
    ROUTE_GUIDANCE_MANUALLY = 0,
    ROUTE_GUIDANCE_OFF_ROUTE = 1,
    ROUTE_GUIDANCE_TRAFFIC_MESSAGE = 2
};

enum sensor_t
{
    SENSOR_WHEEL_COUNT = 0,
    SENSOR_GYRO_RIGHT = 1,
    SENSOR_GYRO_LEFT = 2
};

void OnOff_wake_up_reason_LogEntry(UInt8, bool, Int32);
void OnOff_last_current_MMI_state_LogEntry(UInt8, bool, Int32);
void OnOff_last_selected_MMI_state_LogEntry(UInt8, bool, Int32);
void OnOff_current_MMI_state_LogEntry(UInt8, bool, Int32);
void OnOff_selected_MMI_state_LogEntry(UInt8, bool, Int32);
void OnOff_terminal_S15_state_LogEntry(UInt8, bool, Int32);
void OnOff_state_transition_LogEntry(UInt8, bool, Int32);
void OnOff_shutdown_reason_LogEntry(UInt8, bool, Int32);
void OnOff_timer_start_LogEntry(UInt8, UInt32, bool, Int32);
void OnOff_timer_stop_LogEntry(UInt8, bool, Int32);
void OnOff_timer_expire_LogEntry(UInt8, bool, Int32);
void OnOff_mileage_LogEntry(UInt32, bool, Int32);
void OnOff_ophours_LogEntry(UInt32, bool, Int32);
void AudioManagment_LogEntry(TAudioOperation, UInt8, UInt8, UInt8, UInt64, bool, Int32);
void AudioAnouncement_LogEntry(Int32, Int16, bool, bool, Int32);
void KeyBd_LogEntry(Int32, Int32, Int32, bool, Int32);
void Timer_LogEntry(UInt32, UInt32, UInt32, UInt32, UInt32, UInt32, char const*, bool, Int32);
void Timer_LogEntry(UInt32, UInt32, UInt32, UInt32, UInt32, UInt32, char const*, char const*, bool, Int32);
void TimerRU_LogEntry(UInt32, UInt32, UInt32, UInt32, UInt32, UInt32, char const*, char const*, bool, Int32, UInt16);
void MMIPanel_LogEntry(char const*, bool, Int32);
void WatchDog_LogEntry(char const*, char const*, bool, Int32);
void Exception_LogEntry(char const*, int, int, char, void const*, bool, Int32);
void Stamp_LogEntry(UInt8, bool, Int32);
void Misc_LogEntry(char const*, char, char const*, bool, Int32);
void Memory_LogEntry(UInt32, UInt32, bool, Int32);
void TelHfp_CallDropDynamicData_LogEntry(char const*, char const*, char const*, bool, Int32);
void TelHfp_StaticData_LogEntry(char const*, char const*, char const*, char const*, char const*, char const*, bool, Int32);
void Tel_Boot_LogEntry(bool, Int32);
void Tel_Call_Start_LogEntry(bool, Int32);
void Tel_Call_Stop_LogEntry(UInt32, bool, Int32);
void Tel_Drop_LogEntry(char const*, char const*, char const*, bool, Int32);
void BT_Boot_LogEntry(bool, Int32);
void BT_LinkLoss_HandSet_LogEntry(bool, Int32);
void BT_LinkLoss_Mobile_LogEntry(bool, Int32);
void BT_Connection_LogEntry(TBTConnection, bool, bool, Int32);
void TEL_PowerStates_LogEntry(TPowerstates, bool, Int32);
void GeneralPhonebook_LogEntry(TGeneralPhonebook, char*, bool, Int32);
void TEL_Exception_LogEntry(TELException, char*, bool, Int32);
void BT_DeviceList_LogEntry(char const**, char const**, char const**, bool, Int32);
void USB_LogEntry(UInt32, UInt32, char, char, char, char, bool, Int32);
void SD_LogEntry(UInt32, char, char, bool, Int32);
void MEDIA_LogEntry(UInt8, UInt32, bool, Int32);
void MEDIA_LogEntry(char*, UInt32, UInt32, TAudioFileFormat, bool, Int32);
void MEDIA_LogEntry_new(char*, UInt32, UInt32, UInt32, char*, bool, bool, Int32);
void TRIGGER_LogEntry(Int32, bool, Int32);
void TUNER_HW_LogEntry(UInt8, UInt8, bool, Int32);
void TelExit_LogEntry(char*, char*, char*, bool, Int32);
void TunerIRQ_LogEntry(UInt8, char const*, bool, Int32);
void MOST_UnlockReason_LogEntry(UInt16, bool, Int32);
void MOST_ConfigState_LogEntry(UInt8, UInt16*, int, bool, Int32);
void MOST_MPRMinus_LogEntry(UInt8, bool, Int32);
void MOST_MPRPlus_LogEntry(UInt8, bool, Int32);
void MOST_MOSTState_LogEntry(UInt8, bool, Int32);
void ENVData_LogEntry(UInt8, UInt32, bool, Int32);
void Settings_Timer_LogEntry(bool, bool, Int32);
int Flush_Files();
int Flush_Files_Ready(int);
void Init_Log_Files(UInt16);
void Backup_Log_Files(UInt16);
void EnableTrigger(bool*);
void Diagnosis_LogEntry(char const*, UInt8, UInt8, UInt8, UInt8, UInt32, UInt8, char const*, UInt8, char const*, bool, Int32);
void MapInfo_LogEntry(Int32, Int32, Int32, Int32, Int32, bool, Int32);
void MapInfo_LogEntry(map_info_t const*, bool, Int32);
void Sds_LogEntry(UInt32, UInt32, char const*, char const*, bool, Int32);
void Nav_StateOfOperation_LogEntry(Int8, Int8, bool, Int32);
void Nav_DatabaseState_LogEntry(CHBString&, CHBString&, bool, Int32);
void Nav_TmcInfo_LogEntry(CHBString&, bool, Int32);
void Nav_LocationDescr_LogEntry(CHBString&, bool, Int32);
void Nav_StartRG_LogEntry(Int32, Int32, Int32, Int32, Int8, CHBString&, bool, Int32);
void Nav_StopRG_LogEntry(UInt32, UInt32, NavStopReason, bool, Int32);
void Nav_ReCalcRoutes_LogEntry(CHBString&, bool, Int32);
void Nav_Maneuver_LogEntry(Int32, UInt8, UInt8, bool, Int32);
void Nav_SatRec_LogEntry(Int32, bool, Int32);
void Nav_RGStarted_LogEntry(route_reason_t, Int16, Int16, Int16, Int16, Int32, Int32, bool, Int32);
void Nav_Calibration_LogEntry(sensor_t, Int32, UInt32, bool, Int32);
void Nav_FaultyETCGate_LogEntry(bool, Int32);
void Nav_Error_LogEntry(UInt8, UInt8, UInt32, UInt16, bool, Int32);
void DriveLogEntry(char, char, char, char, Int32, Int32, Int32, Int32, bool, Int32);
}

#endif
