#include <inttypes.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/neutrino.h>

#include "infotainmentrecorder/private/IrcUtil.hpp"

namespace GIrc
{
Int32 gi32VerboseLevel = 0;
static Int32 gi32ExitCode = 0;
static bool gbKeepRunning = true;

void printError(char const* format, ...)
{
    va_list parmList;
    va_start(parmList, format);
    fprintf(stderr, "%s: ", __progname);
    vfprintf(stderr, format, parmList);
    va_end(parmList);
}

void printLog(char const* format, ...)
{
    va_list parmList;
    va_start(parmList, format);
    printf("%s: ", __progname);
    vprintf(format, parmList);
    va_end(parmList);
}

void printHexArray(char const* array, Int32 size, Int32 columns)
{
    char* ascii = new char[columns + 10];
    char* hex = new char[columns * 3 + 10];
    if ((array != 0 && size > 0) && (hex != 0 && ascii != 0))
    {
        char* pAscii = ascii;
        char* pHex = hex;
        Int32 colStart = 0;
        Int32 colCount = 0;
        for (Int32 datacnt = 0; datacnt < size; ++datacnt)
        {
            if (colCount >= columns)
            {
                *pAscii = 0;
                *pHex = 0;
                printf("[%4d] %s| %s\n", colStart, hex, ascii);
                pAscii = ascii;
                pHex = hex;
                colCount = 0;
                colStart = datacnt;
            }
            *pAscii = *array;
            sprintf(pHex, "%02X ", static_cast<UInt8>(*pAscii));
            if (*pAscii < 32 || *pAscii == 127)
            {
                *pAscii = ' ';
            }
            ++pAscii;
            pHex += 3;
            ++colCount;
            ++array;
        }
        while (colCount < columns)
        {
            *pAscii++ = ' ';
            sprintf(pHex, "   ");
            pHex += 3;
            ++colCount;
        }
        *pAscii = 0;
        *pHex = 0;
        printf("[%4d] %s| %s\n", colStart, hex, ascii);
    }
    if (hex) delete[] hex;
    if (ascii) delete[] ascii;
}

void triggerShutdown(Int32 exitCode)
{
    if (gbKeepRunning)
    {
        gi32ExitCode = exitCode;
        gbKeepRunning = false;
    }
}

bool keepRunning()
{
    return gbKeepRunning;
}

Int32 getExitCode()
{
    return gi32ExitCode;
}

UInt32 getHundredthSecond()
{
    uint64_t nanosecs;
    uint64_t tenmillisecs;
    int ret;
    UInt32 result;
    ret = ClockTime(CLOCK_MONOTONIC, 0, &nanosecs);
    if (ret != -1)
    {
        tenmillisecs = nanosecs / 10000000;
        result = tenmillisecs & 0xffffff;
        if (gi32VerboseLevel > 8)
            printLog("getHundredthSecond: nano sec: %lld, tenmillisecs:  %lld\n", nanosecs, tenmillisecs);
    }
    else
    {
        if (gi32VerboseLevel > 0) printError("error in reading ticks from kernel\n");
        result = 0;
    }
    return result;
}

Int32 parseInt32Value(char const* value)
{
    UInt32 i32Val = 0;
    if (value)
    {
        i32Val = strtol(value, 0, 0);
    }
    return i32Val;
}

CGIrcConfig* readArguments(Int32 argc, char** pArgv)
{
    Int32 opt = 0;
    Int32 iCmdVerboseLev = -1;
    Int32 iCmdPriority = -1;
    char configFilePath[1025];
    configFilePath[0] = 0;
    do
    {
        opt = getopt(argc, pArgv, "c:p:v");
        switch (opt)
        {
        case 'v':
            if (iCmdVerboseLev < 0)
                iCmdVerboseLev = 1;
            else
                ++iCmdVerboseLev;
            break;
        case 'c':
            sscanf(optarg, "%s", configFilePath);
            break;
        case 'p':
            sscanf(optarg, "%d", &iCmdPriority);
            break;
        case '?':
            triggerShutdown(-2);
            break;
        }
    } while (opt != -1);
    CGIrcConfig* config = new CGIrcConfig();
    if (configFilePath[0])
    {
        if (gi32VerboseLevel > 3) printLog(" reading '%s'\n", configFilePath);
        config->readConfigFile(configFilePath);
    }
    if (iCmdPriority >= 0)
    {
        config->addApplicationValue("Priority", iCmdPriority);
    }
    if (iCmdVerboseLev >= 0)
    {
        config->addApplicationValue("Verbosity", iCmdVerboseLev);
    }
    gi32VerboseLevel = config->getVerbosity();
    return config;
}

void signal_handler(int signal_raised)
{
    switch (signal_raised)
    {
    case SIGTERM:
    case SIGKILL:
    case SIGINT:
        if (gi32VerboseLevel > 3) printLog("received signal %d, handle it\n", signal_raised);
        triggerShutdown(-1);
        break;
    }
}

static sigset_t gSignalSet;

void setUpSignals()
{
    sigemptyset(&gSignalSet);
    sigaddset(&gSignalSet, SIGTERM);
    sigaddset(&gSignalSet, SIGKILL);
    sigaddset(&gSignalSet, SIGINT);
    SignalProcmask(0, 0, SIG_UNBLOCK, &gSignalSet, 0);
    if (gi32VerboseLevel > 9) printLog("setting up signal handlers\n");
    signal(SIGTERM, signal_handler);
    signal(SIGKILL, signal_handler);
    signal(SIGINT, signal_handler);
}

void startIrcThread(void* (*runnable)(void*), void* pParam, CGIrcConfig* config)
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&attr, SCHED_RR);
    if (config)
    {
        attr.param.sched_priority = config->getPriority();
    }
    pthread_attr_setstacksize(&attr, 65536);
    if (pthread_create(0, &attr, runnable, pParam) != 0)
    {
        if (gi32VerboseLevel > 0) printError("::pthread_create failed.");
        triggerShutdown(-1);
    }
    else
    {
        pthread_attr_destroy(&attr);
    }
}
}
