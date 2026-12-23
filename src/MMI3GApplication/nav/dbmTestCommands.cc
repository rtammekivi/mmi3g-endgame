/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: stricmp=0x0804a764 strnicmp=0x0804c2bc atoi=0x0804c9d8 atomic_clr_value=0x08049e6c */
#include "navDatabase.h"
#include "navLists.h"

struct SFileDirectory;

struct SStartPlace {
    int m_id;
    const char *m_name;
    int m_position[3];
};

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
const char *getGpsText(int) __asm__("FUN_08ebb20c");
const char *getSensorText(int) __asm__("FUN_08ebb358");
const char *runSpeechCommand(int key) __asm__("FUN_08ebb3f8");
const char *switchSensorLines(int key) __asm__("FUN_08ebb0f8");
const char *runCommand(const char *command, int key) __asm__("FUN_08ebb4e4");
int isEventSet(unsigned int event) __asm__("FUN_08eba7e4");
int clearEvent(unsigned int event) __asm__("FUN_08eba810");
const char *getModemText(const char *text, int size) __asm__("FUN_08e8542c");
void setDemoPlace(int place) __asm__("FUN_08eac3c0");
int getStartPlace(int index, SStartPlace *place) __asm__("FUN_08edb370");
void clearDatabaseMemory() __asm__("FUN_08ebe370");
int getInstallState(int isForced) __asm__("FUN_08eb2664");
void sendGpsLine(const char *line, int isForced) __asm__("FUN_08eca2cc");
void saveSystemConfig() __asm__("FUN_08e84f40");
void clearSystemConfig() __asm__("FUN_08e85058");
void loadSystemConfig() __asm__("FUN_08e85038");
void saveSpeechLanguage(const char *code) __asm__("FUN_08e84bfc");
void saveDataLanguage(const char *code) __asm__("FUN_08e84c3c");
void readDataLanguage(char *code) __asm__("FUN_08e84ec0");
void readSpeechLanguage(char *code) __asm__("FUN_08e84f00");
extern "C" int stricmp(const char *first, const char *second);
extern "C" int strnicmp(const char *first, const char *second, unsigned int size);
extern "C" int atoi(const char *text);
extern "C" unsigned int atomic_clr_value(volatile unsigned int *target, unsigned int bits);

typedef const char *(*KeyCommand)(int key);

extern KeyCommand repeatedCommand __asm__("d_09d23094");
extern char commandInput[32] __asm__("d_09d23130");
extern volatile unsigned int databaseEvents __asm__("d_09d11b3c");
extern short isPanicForced __asm__("d_09a5beb8");
extern short isCorridorSplit __asm__("d_09a5beb6");
extern const char modemCommand[] __asm__("d_0989207c");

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
extern const char mDM0Text[] __asm__("s_09892080");
extern const char mDM1Text[] __asm__("s_09892088");
extern const char dbmText[] __asm__("s_09892090");
extern const char gruessDichText[] __asm__("s_09892094");
extern const char digpsText[] __asm__("s_098920a4");
extern const char disensorText[] __asm__("s_098920ac");
extern const char dispeechText[] __asm__("s_098920b8");
extern const char drtlText[] __asm__("s_098920c4");
extern const char dsiText[] __asm__("s_098920cc");
extern const char dsdText[] __asm__("s_098920d0");
extern const char demoOffText[] __asm__("s_098920d4");
extern const char demoOnText[] __asm__("s_098920e0");
extern const char demoOnText2[] __asm__("s_098920e8");
extern const char demoStartUnknownText[] __asm__("s_098920f4");
extern const char demoOnText3[] __asm__("s_0989210c");
extern const char dkillText[] __asm__("s_0989211c");
extern const char killDbmMemText[] __asm__("s_09892124");
extern const char dmemsizeText[] __asm__("s_09892134");
extern const char dbmMemsize0xText[] __asm__("s_09892140");
extern const char dbmMemsizeNotFullyOperableText[] __asm__("s_0989215c");
extern const char dgcaText[] __asm__("s_09892184");
extern const char pSTMCLRALMSText[] __asm__("s_0989218c");
extern const char aLMANACSCLEAREDText[] __asm__("s_0989219c");
extern const char dgceText[] __asm__("s_098921b0");
extern const char ePHEMERISCLEAREDText[] __asm__("s_098921b8");
extern const char dcdText[] __asm__("s_098921cc");
extern const char dcreadText[] __asm__("s_098921d0");
extern const char cdReadNyiText[] __asm__("s_098921d8");
extern const char ddpText[] __asm__("s_098921e4");
extern const char activatePanikRoutineNextTimeText[] __asm__("s_098921e8");
extern const char ddpPanikOnText[] __asm__("s_0989220c");
extern const char ddkeText[] __asm__("s_0989221c");
extern const char ladeKorridorEinzelnText[] __asm__("s_09892224");
extern const char ddkeKorrEinzelnText[] __asm__("s_0989223c");
extern const char ddknText[] __asm__("s_09892250");
extern const char ladeKorridorNormalText[] __asm__("s_09892258");
extern const char ddknKorrNormalText[] __asm__("s_09892270");
extern const char dssaveText[] __asm__("s_09892284");
extern const char aclineSavesSysconfigText[] __asm__("s_0989228c");
extern const char dsSaveFlashText[] __asm__("s_098922a4");
extern const char dsclearText[] __asm__("s_098922b4");
extern const char aclineClearsSysconfigText[] __asm__("s_098922bc");
extern const char dsClearFlashText[] __asm__("s_098922d8");
extern const char dsloadText[] __asm__("s_098922e8");
extern const char aclineLoadsSysconfigText[] __asm__("s_098922f0");
extern const char dsLoadFlashText[] __asm__("s_09892308");
extern const char dsText[] __asm__("s_09892318");
extern const char dbmNixText[] __asm__("s_0989231c");
extern const char aclineSetsLanguageToText[] __asm__("s_09892328");
extern const char dsText2[] __asm__("s_09892348");

enum { MAX_UPDATES = 100000, EVENT_DEMO = 8, STATE_INSTALLED = 3 };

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

const char *getGpsText(int)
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

const char *getSensorText(int)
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

const char *runCommand(const char *command, int key)
{
    const char *text;
    if (command) {
        repeatedCommand = 0;
        commandInput[0] = 0;
        if (!stricmp(command, modemCommand)) {
            if (isEventSet(EVENT_DEMO))
                return getModemText(mDM0Text, 0);
            return getModemText(mDM1Text, 0);
        }
        if (!stricmp(command, dbmText))
            return gruessDichText;
        if (!stricmp(command, digpsText)) {
            repeatedCommand = getGpsText;
            return getGpsText(0);
        }
        if (!stricmp(command, disensorText)) {
            repeatedCommand = getSensorText;
            return getSensorText(0);
        }
        if (!strnicmp(command, dispeechText, 8)) {
            command += 8;
            repeatedCommand = runSpeechCommand;
            return runSpeechCommand(*command);
        }
        if (!strnicmp(command, drtlText, 4)) {
            command += 4;
            int key = *command;
            if (!key)
                key = '1';
            repeatedCommand = runRouteCommand;
            return runRouteCommand(key);
        }
        if (!strnicmp(command, dsiText, 3)) {
            command += 3;
            repeatedCommand = switchSensorLines;
            int key = *command;
            if (!key)
                key = 's';
            return switchSensorLines(key);
        }
        if (!strnicmp(command, dsdText, 3)) {
            const char *number = command + 3;
            if (!*number) {
                if (isEventSet(EVENT_DEMO)) {
                    atomic_clr_value(&databaseEvents, EVENT_DEMO);
                    return demoOffText;
                }
                clearEvent(EVENT_DEMO);
                return demoOnText;
            }
            int place = atoi(number);
            if (!place)
                place = 1;
            if (place < 0) {
                setDemoPlace(place);
                clearEvent(EVENT_DEMO);
                printText(commandText, sizeof(commandText), demoOnText2, place);
            } else {
                SStartPlace start;
                if (getStartPlace(place, &start) < 0) {
                    printText(commandText, sizeof(commandText), demoStartUnknownText, place);
                } else {
                    setDemoPlace(place);
                    clearEvent(EVENT_DEMO);
                    printText(commandText, sizeof(commandText), demoOnText3, place, start.m_name);
                }
            }
            return commandText;
        }
        if (!stricmp(command, dkillText)) {
            clearDatabaseMemory();
            return killDbmMemText;
        }
        if (!stricmp(command, dmemsizeText)) {
            if (getInstallState(0) == STATE_INSTALLED) {
                const SMemoryChain *chain = &navDatabase->m_memory;
                int size = chain->m_tail.m_memory - chain->m_head.m_memory;
                printText(commandText, sizeof(commandText), dbmMemsize0xText, size, size);
            } else {
                printText(commandText, sizeof(commandText), dbmMemsizeNotFullyOperableText);
            }
            return commandText;
        }
        if (!stricmp(command, dgcaText)) {
            sendGpsLine(pSTMCLRALMSText, 1);
            return aLMANACSCLEAREDText;
        }
        if (!stricmp(command, dgceText)) {
            sendGpsLine(pSTMCLRALMSText, 1);
            return ePHEMERISCLEAREDText;
        }
        if (!strnicmp(command, dcdText, 3)) {
            command += 3;
            int key = *command;
            if (!key)
                key = '3';
            repeatedCommand = findDatabaseFile;
            return findDatabaseFile(key);
        }
        if (!stricmp(command, dcreadText)) {
            printText(commandText, sizeof(commandText), cdReadNyiText);
            return commandText;
        }
        if (!stricmp(command, ddpText)) {
            navTrace(navInfo, activatePanikRoutineNextTimeText);
            isPanicForced = 1;
            return ddpPanikOnText;
        }
        if (!stricmp(command, ddkeText)) {
            navTrace(navInfo, ladeKorridorEinzelnText);
            isCorridorSplit = 1;
            return ddkeKorrEinzelnText;
        }
        if (!stricmp(command, ddknText)) {
            navTrace(navInfo, ladeKorridorNormalText);
            isCorridorSplit = 0;
            return ddknKorrNormalText;
        }
        if (!stricmp(command, dssaveText)) {
            navTrace(navInfo, aclineSavesSysconfigText);
            saveSystemConfig();
            return dsSaveFlashText;
        }
        if (!stricmp(command, dsclearText)) {
            navTrace(navInfo, aclineClearsSysconfigText);
            clearSystemConfig();
            return dsClearFlashText;
        }
        if (!stricmp(command, dsloadText)) {
            navTrace(navInfo, aclineLoadsSysconfigText);
            loadSystemConfig();
            return dsLoadFlashText;
        }
        if (strnicmp(command, dsText, 2))
            return dbmNixText;
        char data[4];
        char speech[4];
        command += 2;
        if (*command) {
            navTrace(navInfo, aclineSetsLanguageToText, command);
            saveSpeechLanguage(command);
            saveDataLanguage(command);
        }
        readDataLanguage(data);
        readSpeechLanguage(speech);
        printText(commandText, sizeof(commandText), dsText2, data, speech);
        text = commandText;
    } else {
        text = 0;
        if (repeatedCommand)
            text = repeatedCommand(key);
    }
    return text;
}
