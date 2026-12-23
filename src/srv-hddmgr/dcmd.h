#ifndef HDDMGR_DCMD_H
#define HDDMGR_DCMD_H

#include <devctl.h>
#include "hddmgr.h"

#define HDDMGR_STATE_NOT_CHECKED 0
#define HDDMGR_STATE_CHECKING 1
#define HDDMGR_STATE_CHECKED 2

#define STRATEGY_ADVISORY 1
#define STRATEGY_SUPPRESSED 2
#define STRATEGY_SUPERVISOR 4
#define STRATEGY_PATH 8

#define PARTITION_READ_ONLY 1
#define PARTITION_READ_WRITE 2
#define PARTITION_DIRTY 4
#define PARTITION_FORMAT 8
#define PARTITION_FORMAT_OK 0x10
#define PARTITION_FORMAT_FAILED 0x20
#define PARTITION_CHECK 0x40
#define PARTITION_CHECK_OK 0x80
#define PARTITION_CHECK_FAILED 0x100

typedef struct {
    int state;
    unsigned timestamp;
    unsigned conditions;
    int reserved[2];
} dcmd_state_t;

typedef struct {
    int state;
    unsigned timestamp;
    unsigned conditions;
    int reserved[2];
    int timeLeft;
    int nextState;
    unsigned lastConditions;
} dcmd_state_ext_t;

typedef struct {
    int temp;
    int gradient;
    int interval;
    int max;
    int min;
    int margin;
    int gradientThreshold;
    int gradientInterval;
    int reserved[4];
} dcmd_temp_t;

typedef struct {
    int height;
    int max;
    int min;
    int margin;
    int reserved[4];
} dcmd_height_t;

typedef struct {
    unsigned value;
    int reserved[3];
} dcmd_value_t;

typedef struct {
    unsigned value;
    int reserved[7];
} dcmd_request_t;

typedef struct {
    int failing;
    unsigned alarms;
    unsigned timestamp;
    int reserved[5];
} dcmd_drive_status_t;

typedef struct {
    unsigned values[14];
    int maxTemp;
    int temp;
    int reserved[7];
    unsigned timestamp;
} dcmd_drive_params_t;

typedef struct {
    unsigned limits[28];
    unsigned mask;
    int reserved[11];
} dcmd_drive_settings_t;

typedef struct {
    int temp;
    int gradient;
    int interval;
    int height;
    int reserved[4];
} dcmd_environment_t;

typedef struct {
    int tempDetachDelay;
    int heightDetachDelay;
    int diagDetachDelay;
    int idleInitDelay;
    int idleDelay;
    int activeDelay;
    int reserved[10];
} dcmd_timing_t;

typedef struct {
    char model[44];
    char serial[24];
    char firmware[76];
} dcmd_identity_t;

typedef struct {
    unsigned value;
    int reserved[3];
    char path[256];
} dcmd_path_t;

typedef struct {
    int release;
    int reserved[7];
    char path[256];
} dcmd_set_state_t;

typedef struct {
    int test;
    int reserved[2];
    unsigned result;
} dcmd_diagnostics_t;

typedef struct {
    unsigned sector;
    int reserved[3];
    unsigned char data[512];
} dcmd_smart_log_t;

typedef struct {
    int state;
    unsigned conditions;
    int reserved[5];
} dcmd_debug_state_t;

typedef struct {
    unsigned value;
    int reserved[31];
} dcmd_echo_t;

typedef struct {
    char type[16];
    int blockSize;
    unsigned usedHigh;
    unsigned usedLow;
    unsigned freeHigh;
    unsigned freeLow;
    unsigned availHigh;
    unsigned availLow;
} fs_info_t;

typedef struct {
    int index;
    char name[256];
    fs_info_t fs;
    unsigned flags;
} dcmd_partition_t;

typedef union {
    unsigned value;
    dcmd_state_t state;
    dcmd_state_ext_t stateExt;
    dcmd_temp_t temp;
    dcmd_height_t height;
    dcmd_value_t strategy;
    dcmd_drive_status_t driveStatus;
    dcmd_drive_params_t driveParams;
    dcmd_drive_settings_t driveSettings;
    dcmd_value_t setHeight;
    dcmd_environment_t environment;
    dcmd_path_t path;
    dcmd_identity_t identity;
    dcmd_timing_t timing;
    dcmd_set_state_t setState;
    dcmd_value_t powerMode;
    dcmd_value_t ready;
    unsigned char sector[512];
    dcmd_smart_log_t smartLog;
    dcmd_diagnostics_t diagnostics;
    dcmd_request_t request;
    dcmd_partition_t partition;
    dcmd_value_t debugMode;
    dcmd_debug_state_t debugState;
    dcmd_echo_t echo;
} dcmd_data_t;

#define DCMD_HB_HDDMGR_GETSTATE __DIOF(_DCMD_MISC, 0x50, dcmd_state_t)
#define DCMD_HB_HDDMGR_GETSTATE_EXT __DIOF(_DCMD_MISC, 0x51, dcmd_state_ext_t)
#define DCMD_HB_HDDMGR_GETTEMP __DIOF(_DCMD_MISC, 0x52, dcmd_temp_t)
#define DCMD_HB_HDDMGR_GETHEIGHT __DIOF(_DCMD_MISC, 0x53, dcmd_height_t)
#define DCMD_HB_HDDMGR_GETSTRATEGY __DIOF(_DCMD_MISC, 0x54, dcmd_value_t)
#define DCMD_HB_HDDMGR_GETDRVSTATUS __DIOF(_DCMD_MISC, 0x55, dcmd_drive_status_t)
#define DCMD_HB_HDDMGR_GETDRVPARAMS __DIOF(_DCMD_MISC, 0x56, dcmd_drive_params_t)
#define DCMD_HB_HDDMGR_GETDRVSETTINGS __DIOF(_DCMD_MISC, 0x57, dcmd_drive_settings_t)
#define DCMD_HB_HDDMGR_SETHEIGHT __DIOT(_DCMD_MISC, 0x58, dcmd_value_t)
#define DCMD_HB_HDDMGR_GETPATHSTRATEGY __DIOTF(_DCMD_MISC, 0x59, dcmd_path_t)
#define DCMD_HB_HDDMGR_GETENVIRONMENT __DIOF(_DCMD_MISC, 0x5a, dcmd_environment_t)
#define DCMD_HB_HDDMGR_SETPATHSTRATEGY __DIOT(_DCMD_MISC, 0x5b, dcmd_path_t)
#define DCMD_HB_HDDMGR_GETDRIVEIDENTITY __DIOF(_DCMD_MISC, 0x5c, dcmd_identity_t)
#define DCMD_HB_HDDMGR_GETTIMINGSETTINGS __DIOF(_DCMD_MISC, 0x5d, dcmd_timing_t)
#define DCMD_HB_HDDMGR_SETSTATE __DIOT(_DCMD_MISC, 0x5e, dcmd_set_state_t)
#define DCMD_HB_HDDMGR_GETPATHINSCOPE __DIOTF(_DCMD_MISC, 0x5f, dcmd_path_t)
#define DCMD_HB_HDDMGR_GETDRIVESTATUS __DIOF(_DCMD_MISC, 0x60, dcmd_value_t)
#define DCMD_HB_HDDMGR_EXECUTEDIAGNOSTICS __DIOTF(_DCMD_MISC, 0x61, dcmd_diagnostics_t)
#define DCMD_HB_HDDMGR_GETSMARTTHRESHOLDS __DIOF(_DCMD_MISC, 0x62, unsigned char[512])
#define DCMD_HB_HDDMGR_GETSMARTDATA __DIOF(_DCMD_MISC, 0x63, unsigned char[512])
#define DCMD_HB_HDDMGR_GETSMARTLOG __DIOTF(_DCMD_MISC, 0x64, dcmd_smart_log_t)
#define DCMD_HB_HDDMGR_GETDRIVEREADY __DIOF(_DCMD_MISC, 0x65, dcmd_value_t)
#define DCMD_HB_HDDMGR_LOADBITMAPS __DIOT(_DCMD_MISC, 0x66, dcmd_request_t)
#define DCMD_HB_HDDMGR_GETPATHMOUNTINFO __DIOTF(_DCMD_MISC, 0x67, dcmd_path_t)
#define DCMD_HB_HDDMGR_SETPATHMOUNTMODE __DIOTF(_DCMD_MISC, 0x68, dcmd_path_t)
#define DCMD_HB_HDDMGR_TRIGGERDISKCHECK __DIOT(_DCMD_MISC, 0x69, dcmd_request_t)
#define DCMD_HB_HDDMGR_GETPARTITIONINFO __DIOTF(_DCMD_MISC, 0x6a, dcmd_partition_t)
#define DCMD_HB_HDDMGR_SETDEBUGMODE __DIOT(_DCMD_MISC, 0xd0, dcmd_value_t)
#define DCMD_HB_HDDMGR_SETDEBUGSTATE __DIOT(_DCMD_MISC, 0xd1, dcmd_debug_state_t)
#define DCMD_HB_HDDMGR_SETDEBUGTEMP __DIOT(_DCMD_MISC, 0xd2, dcmd_value_t)
#define DCMD_HB_HDDMGR_DEBUGECHO __DIOTF(_DCMD_MISC, 0xd3, dcmd_echo_t)
#define DCMD_HB_HDDMGR_DEBUGUNSUPPORTED __DIOT(_DCMD_MISC, 0xd4, dcmd_value_t)

#endif
