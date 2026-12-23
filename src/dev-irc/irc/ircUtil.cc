/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN11CGIrcConfigC1Ev=0x08067008 _Znwj=0x0806a470 _Znaj=0x0806a498 _ZdaPv=0x0806a4d4 */
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/neutrino.h>

extern const char ircSourceFile[] __asm__("s_080726cc");

#include "irc.h"

extern char *__progname;

extern int runningFlag __asm__("d_08074d4c");
extern int exitStatus __asm__("d_08074d48");
extern sigset_t ircSignals __asm__("d_080761f4");

void ircExit(int code) __asm__("FUN_08067920");
int ircParseInt(const char *text) __asm__("FUN_08067a14");
void ircDump(const char *data, int size, int width) __asm__("FUN_080677d4");
void ircSignalHandler(int signal) __asm__("FUN_08067b70");

void ircError(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "%s: ", __progname);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

void ircTrace(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    printf("%s: ", __progname);
    vprintf(fmt, ap);
    va_end(ap);
}

void ircDump(const char *data, int size, int width)
{
    char *text = new char[width + 10];
    char *hex = new char[width * 3 + 10];
    if ((data != 0 && size > 0) != 0 && (hex != 0 && text != 0) != 0) {
        char *t = text;
        char *h = hex;
        int start = 0;
        int column = 0;
        for (int i = 0; i < size; i++) {
            if (column >= width) {
                *t = 0;
                *h = 0;
                printf("[%4d] %s| %s\n", start, hex, text);
                t = text;
                h = hex;
                column = 0;
                start = i;
            }
            *t = *data;
            sprintf(h, "%02X ", (unsigned char)*t);
            if ((*t < 32 || *t == 127) != 0)
                *t = ' ';
            t++;
            h += 3;
            data++;
            column++;
        }
        for (; column < width; column++) {
            *t++ = ' ';
            sprintf(h, "   ");
            h += 3;
        }
        *t = 0;
        *h = 0;
        printf("[%4d] %s| %s\n", start, hex, text);
    }
    if (hex)
        delete[] hex;
    if (text)
        delete[] text;
}

void ircExit(int code)
{
    if (runningFlag) {
        exitStatus = code;
        runningFlag = 0;
    }
}

unsigned int ircSlogTime()
{
    unsigned long long time;
    unsigned int result;
    if (ClockTime(CLOCK_MONOTONIC, 0, &time) != -1) {
        unsigned long long ticks = time / 10000000;
        result = ticks & 0xffffff;
        if (ircTraceLevel > 8)
            ircTrace("getHundredthSecond: nano sec: %lld, tenmillisecs:  %lld\n", time, ticks);
    } else {
        if (ircTraceLevel > 0)
            ircError("error in reading ticks from kernel\n");
        result = 0;
    }
    return result;
}

int ircParseInt(const char *text)
{
    return text ? strtol(text, 0, 0) : 0;
}

CGIrcConfig *ircReadConfig(int argc, char **argv)
{
    int option = 0;
    char fileName[1025];
    int verbosity = -1;
    int priority = -1;
    fileName[0] = 0;
    do {
        option = getopt(argc, argv, "c:p:v");
        switch (option) {
        case 'v':
            if (verbosity < 0)
                verbosity = 1;
            else
                verbosity++;
            break;
        case 'c':
            sscanf(optarg, "%s", fileName);
            break;
        case 'p':
            sscanf(optarg, "%d", &priority);
            break;
        case '?':
            ircExit(-2);
            break;
        }
    } while (option != -1);
    CGIrcConfig *config = new CGIrcConfig;
    if (fileName[0]) {
        if (ircTraceLevel > 3)
            ircTrace(" reading '%s'\n", fileName);
        config->load(fileName);
    }
    if (priority >= 0)
        config->set("Priority", priority);
    if (verbosity >= 0)
        config->set("Verbosity", verbosity);
    ircTraceLevel = config->traceLevel();
    return config;
}

void ircSignalHandler(int signal)
{
    switch (signal) {
    case SIGTERM:
    case SIGKILL:
    case SIGINT:
        if (ircTraceLevel > 3)
            ircTrace("received signal %d, handle it\n", signal);
        ircExit(-1);
        break;
    }
}

void ircWatchShutdown()
{
    sigemptyset(&ircSignals);
    sigaddset(&ircSignals, SIGTERM);
    sigaddset(&ircSignals, SIGKILL);
    sigaddset(&ircSignals, SIGINT);
    SignalProcmask(0, 0, SIG_UNBLOCK, &ircSignals, 0);
    if (ircTraceLevel > 9)
        ircTrace("setting up signal handlers\n");
    signal(SIGTERM, ircSignalHandler);
    signal(SIGKILL, ircSignalHandler);
    signal(SIGINT, ircSignalHandler);
}

void ircStartThread(int (*run)(void *), void *arg, CGIrcConfig *config)
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&attr, SCHED_RR);
    if (config)
        attr.param.sched_priority = config->priority();
    pthread_attr_setstacksize(&attr, 0x10000);
    if (pthread_create(0, &attr, (void *(*)(void *))run, arg) != 0) {
        if (ircTraceLevel > 0)
            ircError("::pthread_create failed.");
        ircExit(-1);
    } else
        pthread_attr_destroy(&attr);
}
