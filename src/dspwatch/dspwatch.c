#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "nvts.h"

struct sched_channel {
    unsigned char valid;
    unsigned char bits;
    unsigned short pad;
    unsigned transferCounter;
    unsigned errorCounter;
    unsigned dataAvailablePush;
    unsigned dataAvailableCache;
    unsigned nextTransferSize;
    unsigned pushPut;
    unsigned pushGet;
    unsigned cachePut;
    unsigned cacheGet;
    unsigned extrnPut;
    unsigned extrnGet;
};

struct sched_debug {
    unsigned magic[2];
    unsigned lastRun;
    unsigned transferCount;
    unsigned transferErrorCount;
    unsigned transferWatchdogCount;
    unsigned pad[3];
    unsigned char transferActive;
    unsigned char pad2[3];
    struct sched_channel channel[32];
};

struct codec_task {
    unsigned state;
    unsigned command;
    unsigned fatalErrors;
    unsigned stackAllocated;
    unsigned stackUsed;
    unsigned md5Errors;
    unsigned inBufRemaining;
    unsigned pad[4];
};

struct codec_debug {
    unsigned magic[2];
    struct codec_task task[25];
    unsigned pad[3];
    unsigned heartBeatPeriod;
    unsigned heartBeat;
    unsigned pad2[3];
    unsigned framesDropped;
    unsigned samplesPlayed;
    unsigned lastVideoPts;
    unsigned firstAudioPts;
    float clockSpeed;
    unsigned currentTime;
};

struct client_alloc {
    unsigned x0;
    unsigned client;
};

struct device_alloc {
    unsigned client;
    unsigned dev;
};

struct dspwatch_ctx {
    unsigned client;
    unsigned dev;
    struct nv_client_param free;
    unsigned pad;
    struct nv_mem_param map;
    struct sched_debug *sched;
    struct codec_debug *codecs;
};

struct cmd_entry {
    int id;
    int arg;
    int (*fn)(int);
    const char *name;
};

int OnQuit(int arg);
int OnDumpAll(int arg);
int OnDumpScheduler(int arg);
int OnDumpCodecs(int arg);
int OnDumpForever(int arg);
int OnShowHelp(int arg);

const struct cmd_entry CmdDispatchTable[] = {
    { 0, 0, OnQuit, "q" },
    { 1, 0, OnDumpAll, "da" },
    { 2, 0, OnDumpScheduler, "ds" },
    { 3, 0, OnDumpCodecs, "dc" },
    { 4, 0, OnDumpForever, "df" },
    { 5, 0, OnShowHelp, "h" },
};

char *Table_DBG_TASKIDX[] = {
    "NULL", "AC3DEC", "MP2VDEC", "AMIXERPLAY", "VMIXER", "MONITOR", "MP3DEC", "PCMDEC", "MP3ENC", "AMIXERCAPT",
    "SBCENC", "WMADEC", "WMVDEC", "AACDEC", "MP4VDEC", "DIVXDEC", "H264BP", "H264MP", "DTCP", "DTSDEC", "SBCDEC",
};

char *Table_DBG_TASKACTION[] = {
    "NULL_ACTION",
    "CODEC_INITIALISED",
    "BLOCKEDON_MONITOR_SEM",
    "UNBLOCKEDON_MONITOR_SEM",
    "BLOCKEDON_AMIXER_SEM",
    "UNBLOCKEDON_AMIXER_SEM",
    "BLOCKEDON_VMIXER_SEM",
    "UNBLOCKEDON_VMIXER_SEM",
    "BLOCKEDON_PLAYBACKDRIVER_SEM",
    "UNBLOCKEDON_PLAYBACKDRIVER_SEM",
    "BLOCKEDON_CAPTUREDRIVER_SEM",
    "UNBLOCKEDON_CAPTUREDRIVER_SEM",
    "ENTER_UPPER_DECODE",
    "EXIT_UPPER_DECODE",
    "ENTER_CORE_DECODE",
    "EXIT_CORE_DECODE",
};

char *Table_DBG_TASKCOMMAND[] = {
    "NULL_COMMAND",
    "DATA_AVAILABLE",
    "DATA_NOT_AVAILABLE",
    "AVSYNC_ABORT_RECEIVED",
    "AVSYNC_ABORT_DONE",
    "CODEC_ABORT_RECEIVED",
    "CODEC_ABORT_DONE",
    "END_RECEIVED",
    "END_DONE",
};

char *Table_DBG_TASKERROR[] = {
    "NO_ERROR",
    "WARNING",
    "FATAL_ERROR_UNSUPPORTED_PARAMETER",
    "FATAL_ERROR_PARSE_BITSTREAM",
    "FATAL_ERROR_DECODE_FRAME",
    "FATAL_ERROR_READ_DATA",
    "FATAL_ERROR_WRONG_LENGTH",
    "FATAL_ERROR_WRONG_TAG",
};

static char szCmd[255];
static struct dspwatch_ctx Ctx;

unsigned AllocateClientAndDevice(unsigned dev)
{
    struct client_alloc ca;
    struct device_alloc da;
    unsigned client;

    memset(&ca, 0, sizeof(ca));
    if (NvTSAlloc(1, &ca, sizeof(ca))) {
        printf("ERROR: client allocation failed\n");
        return 0;
    }
    client = ca.client;
    memset(&da, 0, sizeof(da));
    da.client = client;
    da.dev = dev;
    if (NvTSAlloc(2, &da, sizeof(da))) {
        printf("ERROR: device allocation failed\n");
        return 0;
    }
    return client;
}

int OnQuit(int arg)
{
    return 0;
}

int OnDumpForever(int arg)
{
    while (1) {
        printf("calling dumper \n");
        OnDumpAll(0);
        sleep(1);
    }
}

int OnDumpAll(int arg)
{
    OnDumpScheduler(arg);
    OnDumpCodecs(arg);
    return 1;
}

int OnDumpScheduler(int arg)
{
    struct sched_debug *s;
    struct sched_channel *ch;
    unsigned i;

    s = Ctx.sched;
    printf("\nScheduler State :\n");
    printf("schedulerLastRun           =   0x%08X\n", s->lastRun);
    printf("transferCount              =   0x%08X\n", s->transferCount);
    printf("transferErrorCount         =   0x%08X\n", s->transferErrorCount);
    printf("transferWatchdogCount      =   0x%08X\n", s->transferWatchdogCount);
    printf("transferActive             =   0x%08X\n", s->transferActive);
    printf("\nInternal states of Valid Channels: \n");
    ch = s->channel;
    for (i = 0; i < 32; ch++, i++) {
        if (ch->valid) {
            printf("\n  Channel %d state : \n", i);
            if (ch->bits & 4)
                printf("    Valid Channel (DSP Push)   =   %d\n", i);
            else
                printf("    Valid Channel (DSP Cache)  =   %d\n", i);
            printf("    transferCounter            =   0x%08X\n", ch->transferCounter);
            printf("    errorCounter               =   0x%08X\n", ch->errorCounter);
            if (ch->bits & 2)
                printf("    illegal host update has occurred\n");
            printf("    Active Wait                =   %s\n", ch->bits & 1 ? "Yes" : "No");
            printf("    bitState                   =   0x%08X\n", ch->bits);
            printf("    push put  0x%08X,  push get 0x%08X,  dataAvailablePush 0x%08X\n", ch->pushPut, ch->pushGet,
                   ch->dataAvailablePush);
            printf("    cache put 0x%08X, cache get 0x%08X, dataAvailableCache 0x%08X\n", ch->cachePut, ch->cacheGet,
                   ch->dataAvailableCache);
            printf("    extrn put 0x%08X, extrn get 0x%08X, next transfer size 0x%08X\n", ch->extrnPut, ch->extrnGet,
                   ch->nextTransferSize);
        }
    }
    return 1;
}

void cacheInvalidate(char *addr, int size)
{
    int i;

    for (i = 0; i < size; i += 32)
        __asm__ __volatile__("ocbi @%0" : : "r"(addr + i));
    __asm__ __volatile__("ocbi @%0" : : "r"(addr + size - 1));
}

int OnDumpCodecs(int arg)
{
    struct codec_debug *cd;
    struct codec_task *tasks;
    unsigned i;
    unsigned state;
    unsigned command;
    unsigned errors;

    cd = Ctx.codecs;
    tasks = cd->task;
    cacheInvalidate((char *)cd, sizeof(*cd));
    printf("DumpCodecs\n");
    for (i = 24; i; i--) {
        command = tasks[i].command;
        state = tasks[i].state;
        if (state) {
            printf(" Task Name:  %s  \n", Table_DBG_TASKIDX[i]);
            printf(" \t \t Task State:  %s  \n", Table_DBG_TASKACTION[state]);
            printf(" \t \t Last Command/Action:  %s  \n", Table_DBG_TASKCOMMAND[command]);
            printf(" \t \t Stack Allocated:  %d  \n", tasks[i].stackAllocated);
            printf(" \t \t Stack Used:  %d  \n", tasks[i].stackUsed);
            printf(" \t \t inBufRemaining:  %d  \n", tasks[i].inBufRemaining);
        }
    }
    printf(" AVSync Clock Information:  \n");
    printf(" \t \t No. of frames dropped   :  %d  \n", cd->framesDropped);
    printf(" \t \t Current Time            :  %d  \n", cd->currentTime);
    printf(" \t \t last video PTS          :  %u  \n", cd->lastVideoPts);
    printf(" \t \t first audio PTS         :  %u  \n", cd->firstAudioPts);
    printf(" \t \t audio samples played    :  %u  \n", cd->samplesPlayed);
    printf(" \t \t clock speed             :  %f  \n", cd->clockSpeed);
    for (i = 24; i; i--) {
        errors = tasks[i].fatalErrors + tasks[i].md5Errors;
        if (errors) {
            printf(" Errors in Task:  %s  \n", Table_DBG_TASKIDX[i]);
            printf(" \t \t MD5 Error Count:  %d  \n \n", tasks[i].md5Errors);
            printf(" \t \t Fatal Error Count:  %d  \n", tasks[i].fatalErrors);
        }
    }
    printf(" DSP HeartBeatPeriod:  %u sec  \n", cd->heartBeatPeriod / 1000);
    printf(" DSP HeartBeat:  %u  \n", cd->heartBeat);
    return 1;
}

int OnShowHelp(int arg)
{
    printf("Help: \n");
    printf("    - q to Quit\n");
    printf("    - da to dump all diagnostics info\n");
    printf("    - ds to dump scheduler info\n");
    printf("    - dc to dump codec info\n");
    printf("    - h  to get command help\n");
    return 1;
}

int ExecuteCmd(char *cmd)
{
    unsigned i = 0;

    for (i = 0; i < sizeof(CmdDispatchTable) / sizeof(CmdDispatchTable[0]); i++) {
        if (strncmp(cmd, CmdDispatchTable[i].name, strlen(CmdDispatchTable[i].name)) == 0)
            return CmdDispatchTable[i].fn(CmdDispatchTable[i].arg);
    }
    return -1;
}

int FreeClientAndDevice(void)
{
    Ctx.free.handle = Ctx.client;
    Ctx.free.x = Ctx.dev;
    Ctx.free.fd = Ctx.client;
    if (NvTSFree(1, &Ctx.free))
        return -1;
    return 0;
}

unsigned *FindDebugArea(unsigned magic0, unsigned magic1)
{
    unsigned i = 0;
    unsigned *p = (unsigned *)Ctx.map.addr;

    for (; i < 0xfffff; i++, p++) {
        if (p[0] == magic0 && p[1] == magic1)
            return p;
    }
    return NULL;
}

int main(int argc, char **argv)
{
    int run = 1;

    Ctx.dev = 0x1000000a;
    Ctx.client = AllocateClientAndDevice(Ctx.dev);
    if (!Ctx.client) {
        printf("ERROR: Unable to create client and device\n");
        return -1;
    }
    printf("Client = %X\n", Ctx.client);
    if (&Ctx.map)
        memset(&Ctx.map, 0, sizeof(Ctx.map));
    Ctx.map.handle = Ctx.client;
    Ctx.map.x = Ctx.dev;
    Ctx.map.kind = 0;
    Ctx.map.id = 48;
    Ctx.map.pad = 0;
    Ctx.map.last = 0x3fffff;
    if (NvTSAlloc(7, &Ctx.map, sizeof(Ctx.map))) {
        printf("ERROR: Memory Mapping allocation failed\n");
        FreeClientAndDevice();
        return -1;
    }
    printf("Memory Mapped address = %X\n", Ctx.map.addr);
    Ctx.sched = (struct sched_debug *)FindDebugArea(0x53434844, 0x4c524454);
    if (!Ctx.sched) {
        printf("ERROR: Unable to find debug area\n");
        FreeClientAndDevice();
        return -1;
    }
    Ctx.codecs = (struct codec_debug *)FindDebugArea(0x44535057, 0x41544348);
    if (!Ctx.codecs) {
        printf("ERROR: Unable to find debug area\n");
        FreeClientAndDevice();
        return -1;
    }
    while (run) {
        szCmd[0] = 0;
        printf(" - ");
        gets(szCmd);
        run = ExecuteCmd(szCmd);
        if (run == -1)
            printf("*** Invalid Command\n");
    }
    FreeClientAndDevice();
    return 0;
}
