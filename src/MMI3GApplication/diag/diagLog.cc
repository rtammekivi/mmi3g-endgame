/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 memcpy=0x08049910 memmove=0x0804929c strlen=0x0804cc08 sprintf=0x0804bf58 fopen=0x0804b778 fprintf=0x0804a7f0 fclose=0x0804b98c printf=0x08048fc4 vsprintf=0x08048ffc */
#include "CHBTrace.h"
#include "CDiagDataBlocks.h"
#include "CDiagMessage.h"
#include "diagLog.h"
#include "diagNames.h"

struct FILE;

struct MemoryInfo {
    int m_arena;
    int m_4[6];
    int m_used;
    int m_32[2];
};

extern "C" {
FILE *fopen(const char *name, const char *mode);
int fprintf(FILE *file, const char *format, ...);
int fclose(FILE *file);
int printf(const char *format, ...);
int vsprintf(char *to, const char *format, __builtin_va_list args);
void *memmove(void *to, const void *from, size_t size);
unsigned clock() __asm__("FUN_0804cccc");
MemoryInfo mallinfo() __asm__("FUN_0804c348");
}

unsigned long long monotonicTime(int unused) __asm__("FUN_080807f0");
void *operator new[](size_t size) throw();

enum {
    LEVEL_COUNT = 6,
    MAX_RECORDS = 200,
    TRACE_LEVEL_INFO = 8,
    CLOCKS_PER_SECOND = 1000000
};

struct CDiagRecord {
    unsigned char m_event;
    int m_info;
    unsigned m_clock;
    unsigned long long m_time;
};

extern const CHBTraceInfo diagTraceInfo __asm__("d_09d78ed8");
extern unsigned char logOutput __asm__("d_09a5cbb8");
extern unsigned char dataLevel __asm__("d_09a5cbbc");
extern unsigned char performanceLevel __asm__("d_09a5cbbd");
extern unsigned char isLevelChanged[LEVEL_COUNT] __asm__("d_09a5cb78");
extern unsigned char levels[LEVEL_COUNT] __asm__("d_09a5cbb8");
extern unsigned short recordCount __asm__("d_09a5cb70");
extern CDiagRecord *records __asm__("d_09a5cb74");
extern double startTime __asm__("d_09a5cb80");
extern int isBuffered __asm__("d_09a5cb88");
extern unsigned bufferPosition __asm__("d_09a5cb90");
extern char *logBuffer __asm__("d_09a5cb94");
extern const char *logFileName __asm__("d_09a5cb98");
extern char line[] __asm__("d_09d78f68");

void updateTraceMode() __asm__("FUN_08fd4d7c");
void updateLevel1() __asm__("FUN_08fd4dcc");
void updateLevel2() __asm__("FUN_08fd4e1c");
void updateLevel3() __asm__("FUN_08fd4e6c");
void updateLevel4() __asm__("FUN_08fd4ebc");
void updateDataLevel() __asm__("FUN_08fd4f10");
void updateLevel6() __asm__("FUN_08fd4f60");
void updateLevel7() __asm__("FUN_08fd4fb0");
void updateLevel8() __asm__("FUN_08fd5004");
void updatePerformance() __asm__("FUN_08fd5058");
void updateMemory() __asm__("FUN_08fd50a8");

extern const char sText3[] __asm__("d_0996f2ec");
extern const char sNoParameters[] __asm__("s_0996f450");
extern const char sCommandDScopeXIdXD[] __asm__("s_0996f460");
extern const char sText[] __asm__("s_0996f4ac");
extern const char sText2[] __asm__("s_0996f4b4");
extern const char sNDataBytesDData[] __asm__("s_0996f4bc");
extern const char s02x[] __asm__("s_0996f4d4");
extern const char sMemDArenaDBigBlocks[] __asm__("s_0996f514");
extern const char sText4[] __asm__("d_0996f54c");
extern const char sA[] __asm__("d_0996f550");
extern const char sText5[] __asm__("d_0996f554");
extern const char sDbgStartTime061f[] __asm__("s_0996f558");
extern const char s061f[] __asm__("s_0996f574");
extern const char sServiceExec[] __asm__("s_0996f580");
extern const char sSystemOut[] __asm__("s_0996f590");
extern const char sExternOut[] __asm__("s_0996f5a0");
extern const char sSystemIn[] __asm__("s_0996f5b0");
extern const char sExternIn[] __asm__("s_0996f5c0");
extern const char sNextLayerResult[] __asm__("s_0996f5d0");
extern const char sNextLayerDenial[] __asm__("s_0996f5e0");
extern const char sDBusRequestIn[] __asm__("s_0996f5f0");
extern const char sServiceDenial[] __asm__("s_0996f600");
extern const char sServiceResponse[] __asm__("s_0996f610");
extern const char sDebugTimeInfo[] __asm__("s_0996f620");
extern const char sDBusResponseIn[] __asm__("s_0996f630");
extern const char sDBusRequestOut[] __asm__("s_0996f640");
extern const char sDBusResponseOut[] __asm__("s_0996f650");
extern const char sExternDevice[] __asm__("s_0996f660");
extern const char sNextLayerPass[] __asm__("s_0996f670");
extern const char sUnknown[] __asm__("s_0996f680");

void diagLogMessage(const char *text, const CDiagMessage *message)
{
    int isSkipped = !diagTraceMode || !message;
    if (isSkipped)
        return;
    diagPrintTime();
    diagPrint(sCommandDScopeXIdXD, text,
        diagOperationName((unsigned char)message->operation()), message->operation(), message->scope(), message->id(),
        message->index(), diagTypeName(message->type()), message->type(),
        message->parameters() ? message->parameters()->toString() : sNoParameters);
    diagFlush(sText);
}

void diagLogBlocks(const char *text, const CDiagDataBlocks *blocks, int value)
{
    if (!dataLevel)
        return;
    diagPrintTime();
    diagPrint(text, value);
    blocks->dump();
    diagFlush(sText2);
}

void diagLogBytes(const char *text, int size, const unsigned char *data, int value)
{
    if (!data)
        return;
    diagPrintTime();
    if (!dataLevel)
        return;
    diagPrint(text, value);
    diagPrint(sNDataBytesDData, size);
    for (unsigned short i = 0; i < size; i++)
        diagPrint(s02x, data[i]);
    diagFlush(sText2);
}

void diagLog(const char *text)
{
    if (performanceLevel == DIAG_PERFORMANCE_MEMORY) {
        diagPrint(text);
        MemoryInfo info = mallinfo();
        diagPrint(sMemDArenaDBigBlocks, info.m_arena, info.m_used);
        diagFlush(sText3);
    }
}

void diagPrint(const char *format, ...)
{
    __builtin_va_list args;
    if (!logOutput)
        return;
    __builtin_va_start(args, format);
    vsprintf(line, format, args);
    unsigned output = logOutput;
    if (output == DIAG_LOG_CONSOLE) {
        printf(sText4, line);
    } else if (output == DIAG_LOG_FILE) {
        FILE *file = fopen(logFileName, sA);
        if (file) {
            fprintf(file, sText4, line);
            fclose(file);
        }
    } else if (output > DIAG_LOG_LAST_DIRECT && isBuffered == 1) {
        unsigned size = output * 10000 - 100000;
        if ((!logBuffer && size) != 0) {
            logBuffer = new char[size];
            *logBuffer = 0;
        }
        if (logBuffer) {
            if (bufferPosition + strlen(line) > size - 1) {
                if (logOutput == DIAG_LOG_FROZEN)
                    return;
                unsigned dropped = size / 4;
                memmove(logBuffer, logBuffer + dropped, size - dropped - 1);
                bufferPosition -= dropped;
            }
            sprintf(logBuffer + bufferPosition, sText4, line);
            bufferPosition += strlen(line);
        }
    }
}

void diagUpdateLevels()
{
    unsigned char i;
    for (i = 1; i < LEVEL_COUNT; i++) {
        if (isLevelChanged[i]) {
            levels[i] = 0;
            isLevelChanged[i] = 0;
        }
    }
    updateTraceMode();
    updateLevel1();
    updateLevel2();
    updateLevel3();
    updateLevel4();
    updateDataLevel();
    updateLevel6();
    updateLevel7();
    updateLevel8();
    updatePerformance();
    updateMemory();
    for (i = 1; i < LEVEL_COUNT; i++) {
        if (isLevelChanged[i] == 1) {
            logOutput = DIAG_LOG_FROZEN;
            break;
        }
    }
}

void diagFlush(const char *text)
{
    CHBTrace trace(&diagTraceInfo);
    diagPrint(sText4, text);
    if (trace.isEnabled(TRACE_LEVEL_INFO)) {
        if (logBuffer) {
            trace.info(logBuffer);
            bufferPosition = 0;
        }
        return;
    }
    diagPrint(sText5);
}

void diagPrintTime()
{
    if (logOutput == DIAG_LOG_FROZEN)
        return;
    if (startTime == 0) {
        startTime = clock();
        diagPrint(sDbgStartTime061f, startTime / CLOCKS_PER_SECOND);
    }
    diagPrint(s061f, (clock() - startTime) / CLOCKS_PER_SECOND);
}

void diagRecord(unsigned char event, int info, int restart)
{
    if (performanceLevel != DIAG_PERFORMANCE_ON)
        return;
    if (restart)
        recordCount = 0;
    if (recordCount < MAX_RECORDS) {
        if (!records)
            records = new CDiagRecord[MAX_RECORDS];
        records[recordCount].m_event = event;
        records[recordCount].m_info = info;
        records[recordCount].m_clock = clock();
        records[recordCount].m_time = monotonicTime(0);
        recordCount++;
    }
}

const char *diagEventName(int event)
{
    const char *name;
    switch (event) {
    case DIAG_EVENT_EXTERN_IN:
        name = sExternIn;
        break;
    case DIAG_EVENT_EXTERN_OUT:
        name = sExternOut;
        break;
    case DIAG_EVENT_SYSTEM_IN:
        name = sSystemIn;
        break;
    case DIAG_EVENT_SYSTEM_OUT:
        name = sSystemOut;
        break;
    case DIAG_EVENT_NEXT_LAYER_PASS:
        name = sNextLayerPass;
        break;
    case DIAG_EVENT_NEXT_LAYER_RESULT:
        name = sNextLayerResult;
        break;
    case DIAG_EVENT_NEXT_LAYER_DENIAL:
        name = sNextLayerDenial;
        break;
    case DIAG_EVENT_SERVICE_EXEC:
        name = sServiceExec;
        break;
    case DIAG_EVENT_SERVICE_RESPONSE:
        name = sServiceResponse;
        break;
    case DIAG_EVENT_SERVICE_DENIAL:
        name = sServiceDenial;
        break;
    case DIAG_EVENT_DEBUG_TIME_INFO:
        name = sDebugTimeInfo;
        break;
    case DIAG_EVENT_DBUS_REQUEST_IN:
        name = sDBusRequestIn;
        break;
    case DIAG_EVENT_DBUS_RESPONSE_IN:
        name = sDBusResponseIn;
        break;
    case DIAG_EVENT_DBUS_REQUEST_OUT:
        name = sDBusRequestOut;
        break;
    case DIAG_EVENT_DBUS_RESPONSE_OUT:
        name = sDBusResponseOut;
        break;
    case DIAG_EVENT_EXTERN_DEVICE:
        name = sExternDevice;
        break;
    default:
        name = sUnknown;
        break;
    }
    return name;
}

