/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "navLists.h"

struct SFileDirectory;

struct SSensorData {
    unsigned short m_status;
    unsigned short m_eol;
    unsigned short m_4;
    short m_6[3];
    short m_gyro;
    unsigned short m_14;
    unsigned short m_16;
};

struct SGpsData {
    unsigned char m_type;
    signed char m_hour;
    signed char m_minute;
    signed char m_second;
    signed char m_hundredth;
    signed char m_day;
    signed char m_month;
    signed char m_year;
    int m_longitude;
    int m_latitude;
    int m_altitude;
    char m_20[6];
    short m_speed;
    short m_direction;
    char m_30[10];
    int m_almanac;
    short m_precision[3];
    char m_50;
    signed char m_fix;
    int m_52;
};

int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int openDirectory(SFileDirectory *directory, const char *pattern) __asm__("FUN_08eb17b4");
const char *getNextFile(SFileDirectory *directory) __asm__("FUN_08eb17cc");
int peekSensorData(SSensorData *data) __asm__("FUN_08ef0a68");
int getGpsData(SGpsData *data) __asm__("FUN_08ef0a98");
int getSatellites() __asm__("FUN_08ef0ac8");
short stepRouteLine(short line, int step) __asm__("FUN_08ed20bc");
int updateRouteLines(int mode) __asm__("FUN_08ed22d4");
int getRouteLineRange(short *count, short *first) __asm__("FUN_08ed2080");
int getRouteLine(short line, int *distance, short *flags) __asm__("FUN_08ed2cb0");
int getRouteLineName(short line, char *text, int size, int type, int a, int b, int c, const char *separator, int d, int e,
    const char *unknown) __asm__("FUN_08ed2d3c");
void repeatSpeech() __asm__("FUN_082b95f0");
void abortSpeech() __asm__("FUN_082f1df4");
int isSpeaking() __asm__("FUN_082f1d28");
const char *findDatabaseFile(int key) __asm__("FUN_08eba83c");
const char *runRouteCommand(int key) __asm__("FUN_08eba914");
const char *getGpsText() __asm__("FUN_08ebb20c");
const char *getSensorText() __asm__("FUN_08ebb358");
const char *runSpeechCommand(int key) __asm__("FUN_08ebb3f8");

extern const char *currentFile __asm__("d_09d23150");
extern SFileDirectory databaseDirectory __asm__("d_09d23154");
extern const char *filePattern __asm__("d_09a5be80");
extern short routeLine __asm__("d_09a5be84");
extern short routeFormat __asm__("d_09a5be86");
extern char routeText[20] __asm__("d_09d231a0");
extern char commandText[150] __asm__("d_09d23098");

extern const char emptyText[] __asm__("s_09891758");
extern const char sP5Text[] __asm__("s_0989175c");
extern const char gPText[] __asm__("s_09891764");
extern const char aRText[] __asm__("s_0989176c");
extern const char pDText[] __asm__("s_09891774");
extern const char noDirFoundText[] __asm__("s_0989177c");
extern const char endText[] __asm__("s_098917ec");
extern const char endlosschleifeAbgebrochenText[] __asm__("s_098917f4");
extern const char errorInRTLText[] __asm__("s_09891874");
extern const char fehlerInKdvRtlUpdateText[] __asm__("s_09891884");
extern const char kdvRtlUpdateWurdeMalText[] __asm__("s_09891924");
extern const char indexVonAnzahlText[] __asm__("s_0989195c");
extern const char formatText[] __asm__("s_09891974");
extern const char emptyText2[] __asm__("s_09891980");
extern const char uNKNOWNText[] __asm__("s_09891984");
extern const char mText[] __asm__("s_0989198c");
extern const char emptyText3[] __asm__("s_09891998");
extern const char routeMeterText[] __asm__("s_0989199c");
extern const char getgpsdataFailedText[] __asm__("s_09891a34");
extern const char dIGPSNoGpsDataText[] __asm__("s_09891e8c");
extern const char unknownGpsBlocktypText[] __asm__("s_09891b20");
extern const char dIGPSErrText[] __asm__("s_09891ea0");
extern const char gPSDateTimePosFixText[] __asm__("s_09891eac");
extern const char peeksensordataFailedText[] __asm__("s_098919bc");
extern const char dISENSORNoDataText[] __asm__("s_09891f34");
extern const char sENSORStatRizMagGyroText[] __asm__("s_09891f48");
extern const char aclineDispeech1RepeatSpeechOutputText[] __asm__("s_09891f94");
extern const char repeatText[] __asm__("s_09891fbc");
extern const char aclineDispeech2AbortSpeechOutputText[] __asm__("s_09891fc4");
extern const char abortText[] __asm__("s_09891fec");
extern const char aclineDispeech3AbortSpeechOutputText[] __asm__("s_09891ff4");
extern const char toggleAbortText[] __asm__("s_0989201c");
extern const char aclineDispeech3RepeatSpeechOutputText[] __asm__("s_0989202c");
extern const char toggleRepeatText[] __asm__("s_09892054");
extern const char sPEECHSpkMuteText[] __asm__("s_09892064");

enum { MAX_UPDATES = 100000 };

const char *findDatabaseFile(int key)
{
    switch (key) {
    case '1':
    case '4':
        break;
    case '2':
        filePattern = emptyText;
        currentFile = 0;
        break;
    case '3':
        filePattern = sP5Text;
        currentFile = 0;
        break;
    case '5':
        filePattern = gPText;
        currentFile = 0;
        break;
    case '6':
        filePattern = aRText;
        currentFile = 0;
        break;
    case '7':
        filePattern = pDText;
        currentFile = 0;
        break;
    default:
        return 0;
    }
    if (!currentFile && openDirectory(&databaseDirectory, filePattern))
        navTrace(xacTraceChannel, noDirFoundText, -1, 277);
    const char *file = getNextFile(&databaseDirectory);
    currentFile = file;
    if (!file)
        file = endText;
    return file;
}

const char *runRouteCommand(int key)
{
    const char *text;
    short count;
    short first;
    short flags;
    int distance;
    int i;
    int error;
    switch (key) {
    case '1':
        i = 0;
        for (;;) {
            error = updateRouteLines(0);
            if (error)
                break;
            i++;
            if (i > MAX_UPDATES) {
                navTrace(xacTraceChannel, endlosschleifeAbgebrochenText, -1, 368);
                text = errorInRTLText;
                goto end;
            }
        }
        if (error < 0) {
            navTrace(xacTraceChannel, fehlerInKdvRtlUpdateText, error, 374, i);
            text = errorInRTLText;
            goto end;
        }
        navTrace(navInfo, kdvRtlUpdateWurdeMalText, i);
    case '4':
        getRouteLineRange(&count, &first);
        navTrace(navInfo, indexVonAnzahlText, first, count);
        routeLine = first;
        break;
    case '2':
        routeLine = stepRouteLine(routeLine, 1);
        break;
    case '3':
        routeLine = stepRouteLine(routeLine, -1);
        break;
    case '5':
        routeFormat++;
        if (routeFormat > 2)
            routeFormat = 0;
        printText(commandText, sizeof(commandText), formatText, routeFormat);
        text = commandText;
        goto end;
    case 'm':
        routeFormat = 1;
        printText(commandText, sizeof(commandText), formatText, routeFormat);
        text = commandText;
        goto end;
    default:
        text = 0;
        goto end;
    }
    if (getRouteLine(routeLine, &distance, &flags)) {
        text = errorInRTLText;
    } else if ((short)getRouteLineName(routeLine, routeText, sizeof(routeText), 224, 0, 0, 1, emptyText2, 0, 0, uNKNOWNText)) {
        text = errorInRTLText;
    } else {
        switch (routeFormat) {
        case 1:
            printText(commandText, sizeof(commandText), mText, distance, routeText);
            break;
        case 2:
            printText(commandText, sizeof(commandText), emptyText3, routeText);
            break;
        default:
            printText(commandText, sizeof(commandText), routeMeterText, routeLine, distance, flags, routeText);
            break;
        }
        text = commandText;
    }
end:
    return text;
}

const char *getGpsText()
{
    const char *text;
    SGpsData data;
    int result = getGpsData(&data);
    if (result) {
        navTrace(xacTraceChannel, getgpsdataFailedText, result, 885);
        text = dIGPSNoGpsDataText;
    } else if (data.m_type != 1) {
        navTrace(xacTraceChannel, unknownGpsBlocktypText, -1, 890, data.m_type);
        text = dIGPSErrText;
    } else {
        int satellites = getSatellites();
        printText(commandText, sizeof(commandText), gPSDateTimePosFixText, data.m_day, data.m_month, (data.m_year + 2000) % 100, data.m_hour,
            data.m_minute, data.m_second, data.m_hundredth, data.m_longitude, data.m_latitude, data.m_altitude, data.m_fix & 15,
            satellites & 127, (short)(satellites >> 7) & 127, data.m_almanac, data.m_precision[0], data.m_precision[1],
            data.m_precision[2], data.m_direction, data.m_speed);
        return commandText;
    }
    return text;
}

const char *getSensorText()
{
    SSensorData data;
    int result = peekSensorData(&data);
    if (result) {
        navTrace(xacTraceChannel, peeksensordataFailedText, result, 983);
        return dISENSORNoDataText;
    }
    printText(commandText, sizeof(commandText), sENSORStatRizMagGyroText, data.m_status, data.m_16, data.m_eol, data.m_4, 0, 0, 0, 0, 0,
        data.m_gyro, data.m_14);
    return commandText;
}

const char *runSpeechCommand(int key)
{
    switch (key) {
    case '1':
        repeatSpeech();
        navTrace(navInfo, aclineDispeech1RepeatSpeechOutputText);
        return repeatText;
    case '2':
        abortSpeech();
        navTrace(navInfo, aclineDispeech2AbortSpeechOutputText);
        return abortText;
    case '3':
        if (isSpeaking()) {
            abortSpeech();
            navTrace(navInfo, aclineDispeech3AbortSpeechOutputText);
            return toggleAbortText;
        }
        repeatSpeech();
        navTrace(navInfo, aclineDispeech3RepeatSpeechOutputText);
        return toggleRepeatText;
    default:
        int speaking = isSpeaking();
        printText(commandText, sizeof(commandText), sPEECHSpkMuteText, speaking, 0);
        return commandText;
    }
}
