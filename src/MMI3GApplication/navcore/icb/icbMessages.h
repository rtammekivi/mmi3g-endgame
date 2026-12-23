#ifndef ICBMESSAGES_H
#define ICBMESSAGES_H

struct STraceChannel;

struct SIcbTime {
    unsigned m_valid;
    char m_year;
    char m_month;
    char m_day;
    char m_hour;
    char m_minute;
    char m_second;
    char m_weekday;
    char m_week;
    char m_zoneHours;
    char m_zoneMinutes;
    char m_summerHours;
    char m_summerMinutes;
    char m_format;
};

struct SIcbMessage {
    int m_number;
    int m_type;
    int m_result;
    union {
        int m_value;
        SIcbTime m_time;
    };
};

struct SIcbRequest {
    int m_number;
    int m_type;
    union {
        int m_value;
        SIcbTime m_time;
    };
    char m_unknown28[16];
};

struct SNavTime {
    char m_hundredth;
    char m_second;
    char m_minute;
    char m_hour;
    char m_day;
    char m_month;
    char m_year;
    char m_weekday;
    char m_week;
    char m_unknown9;
    char m_zone;
    short m_summer;
};

struct SGpsData {
    char m_unknown0;
    char m_hour;
    char m_minute;
    char m_second;
    char m_hundredth;
    char m_day;
    char m_month;
    char m_year;
    char m_unknown8[28];
    int m_version;
    int m_almanac;
    char m_unknown44[7];
    char m_fix;
    char m_unknown52[2];
    short m_time;
};

enum { NO_CHANGE = -1, FLAG_POWER_DOWN = 4, FLAG_MUTE = 64 };
enum {
    ICB_VOICE_START = 204,
    ICB_VOICE_RESULT,
    ICB_VOICE_ABORT,
    ICB_SPEECH = 218,
    ICB_ABORT_SINGLE = 3003,
    ICB_REPEAT_SINGLE,
    ICB_MUTE_ON,
    ICB_MUTE_OFF,
    ICB_MUTE_ON_RESULT,
    ICB_MUTE_OFF_RESULT,
    ICB_POWER_DOWN = 3028,
    ICB_POWER_STATUS_REQUEST,
    ICB_POWER_STATUS,
    ICB_POWER_UP,
    ICB_UNKNOWN3032,
    ICB_SET_TIME,
    ICB_TIME,
    ICB_ACKNOWLEDGE_START,
    ICB_ACKNOWLEDGE_END,
    ICB_IDLE_REQUEST,
    ICB_IDLE
};

extern STraceChannel traceIcb __asm__("d_09a5bf44");
extern STraceChannel traceIcbQueue __asm__("d_09a5bf54");
extern STraceChannel traceIcbParameter __asm__("d_09a5bf64");
extern STraceChannel traceIcbDebug __asm__("d_09a5bf34");
extern STraceChannel traceIcbError __asm__("d_09a5b6a4");
extern STraceChannel traceIcbWarning __asm__("d_09a5b694");
extern unsigned navFlags __asm__("d_09d11b3c");
extern char s_icbDebugLevel __asm__("d_09a5bf79");
extern char s_clockDebugLevel __asm__("d_09a5bf78");

extern "C" unsigned atomic_set_value(unsigned *value, unsigned bits);
extern "C" unsigned atomic_clr_value(unsigned *value, unsigned bits);

void icbTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int formatText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int readClock() __asm__("FUN_08e882c4");
int lockNav() __asm__("FUN_08e88dc8");
int unlockNav() __asm__("FUN_08e88de0");
int powerDownState(int bits) __asm__("FUN_08ec9540");
void requestPowerDown(int time) __asm__("FUN_08ec956c");
void cancelPowerDown(int time) __asm__("FUN_08ec95fc");
void initMessage(SIcbMessage *message, int number, int type) __asm__("FUN_08ec9840");
void sendMessage(const SIcbMessage *message, const char *text) __asm__("FUN_08ec9874");
void sendPowerStatus(int number, int gpsOff, int navOff) __asm__("FUN_08ec9970");
void sendIdleMode(int number, int isOnlyChange) __asm__("FUN_08ec9a28");
void sendTime() __asm__("FUN_08ec9ebc");
int receiveMessages() __asm__("FUN_08ec9ac0");
int handleVoiceMessage(const SIcbRequest *request) __asm__("FUN_08ecaefc");
void speechChanged(int state) __asm__("FUN_08ecb0f4");
int readGpsData(SGpsData *data) __asm__("FUN_08ef0a98");
short gpsVersion() __asm__("FUN_08eca0f8");
int gpsType() __asm__("FUN_08eca15c");
void resetGps(const char *reason, int mode, int minimumTime) __asm__("FUN_08eca1d0");
void sendGpsLine(const char *line) __asm__("FUN_08eca2cc");
int checkGpsTime() __asm__("FUN_08eca400");
void powerDownStep() __asm__("FUN_08ec9388");
void powerStatusStep() __asm__("FUN_08ec96f4");

static inline short isSet(unsigned flags)
{
    return flags != 0;
}

#endif
