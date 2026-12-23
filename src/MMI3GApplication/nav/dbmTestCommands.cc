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

int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int openDirectory(SFileDirectory *directory, const char *pattern) __asm__("FUN_08eb17b4");
const char *getNextFile(SFileDirectory *directory) __asm__("FUN_08eb17cc");
int peekSensorData(SSensorData *data) __asm__("FUN_08ef0a68");
void repeatSpeech() __asm__("FUN_082b95f0");
void abortSpeech() __asm__("FUN_082f1df4");
int isSpeaking() __asm__("FUN_082f1d28");
const char *findDatabaseFile(int key) __asm__("FUN_08eba83c");
const char *getSensorText() __asm__("FUN_08ebb358");
const char *runSpeechCommand(int key) __asm__("FUN_08ebb3f8");

extern const char *currentFile __asm__("d_09d23150");
extern SFileDirectory databaseDirectory __asm__("d_09d23154");
extern const char *filePattern __asm__("d_09a5be80");
extern char commandText[150] __asm__("d_09d23098");

extern const char emptyText[] __asm__("s_09891758");
extern const char sP5Text[] __asm__("s_0989175c");
extern const char gPText[] __asm__("s_09891764");
extern const char aRText[] __asm__("s_0989176c");
extern const char pDText[] __asm__("s_09891774");
extern const char noDirFoundText[] __asm__("s_0989177c");
extern const char endText[] __asm__("s_098917ec");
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
