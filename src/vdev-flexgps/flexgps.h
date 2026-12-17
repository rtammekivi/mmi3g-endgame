#include <pthread.h>

enum {
    GPS_ANTSTATUS_INIT,
    GPS_ANTSTATUS_DONTKNOW,
    GPS_ANTSTATUS_OK,
    GPS_ANTSTATUS_SHORT,
    GPS_ANTSTATUS_OPEN
};

struct FlexGPS_HwStatus {
    int w[18];
};

struct FlexGPS_RxElem {
    unsigned int ts;
    char pad4[0x14 - 4];
    int len;
    short type;
    short x1a;
    int x1c;
    unsigned int ts2;
    char data[1];
};

struct FlexGPS_Config {
    char name[0x20];
    unsigned short x20;
    unsigned short x22;
    unsigned short x24;
    unsigned short x26;
    unsigned short x28;
    unsigned short x2a;
};

struct FlexGPS_UpdateInfo {
    const void *pLoader;
    int loaderLen;
    const void *pFirmware;
    int firmwareLen;
};

struct FlexGPS {
    int mode;
    int model;
    int drvState;
    int resetCnt;
    int sioFd;
    int baud;
    int parity;
    short telPerSec;
    int (*resetCb)(int on);
    int (*setBootMode)(int rom);
    unsigned long telNr;
    unsigned int qElemCnt;
    struct FlexGPS_QElem *rxQueue;
    unsigned int noRxElemCnt;
    int nmeaCnt;
    int ubxCnt;
    char pad40[4];
    long sioCnt;
    long sioSinceTel;
    int sioNotInTel;
    int decoderCnt;
    int txCnt;
    int unknownNmeaCnt;
    int nmeaDiff;
    unsigned int ubxDiff;
    int extraUbxCnt;
    int lastDiff;
    int lastDeint;
    int deintTooFew;
    int deintTooMany;
    int x78;
    int x7c;
    int coreVersion;
    unsigned long cfgVersion;
    char cfgName[32];
    char swVersion[30];
    char hwVersion[10];
    char romVersion[30];
    char extVersion[30];
    struct FlexGPS_HwStatus hw;
    int verX18;
    int verX1c;
    int verX20;
    int x160;
    int verValid;
    int restartCnt;
    int x16c;
    int verMinor;
    int verMajor;
    int updMode;
    int startTime;
    int updResult;
    struct FlexGPS_UpdateInfo update;
    int updBaudrate;
    unsigned int antState;
    int extAntState;
    long flashState;
    int hwStatusValid;
    int resetFlags;
    char pad1ac[0x1bc - 0x1ac];
    union {
        int cfgUserVersion;
        unsigned char *cfgBuf;
    };
    int cfgUser;
    int cfgLen;
};

extern struct FlexGPS g_FlexGPS __asm__("d_08092a90");
extern pthread_mutex_t FlexGPS_VersionMutex __asm__("d_0808d6dc");
extern int DbgFd __asm__("d_08092c7c");
extern int DbgLvlInfo __asm__("d_08092a7c");

extern int FlexGPS_TxCaller __asm__("d_0808e4ac");
extern int FlexGPS_RxDumpFd __asm__("d_08092a80");
extern int FlexGPS_RxSioCnt __asm__("d_08092c64");

int DbgLvlOut(int fd, int lvl, const char *fmt, ...);
struct FlexGPS_RxElem *FlexGPS_TelegrammQueueElement_getLeer(int len) __asm__("FUN_08049600");
int FlexGPS_NMEA_HandleTelegramm(unsigned int ts, const char *msg, int len) __asm__("FUN_080417a0");
int FlexGPS_SendUbx(int cls, int id, const void *data, int len) __asm__("FUN_08049340");
void FlexGPS_HexDump(int addr, unsigned short len, int off, const char *title, int fd) __asm__("FUN_0804a1e0");

int FlexGPS_NMEA_HandleTXT(void *ctx, const char *msg, int len) __asm__("FUN_080407e0");

struct FlexGPS_StoerGen {
    int cmd;
    long cnt;
    unsigned long val;
};

extern struct FlexGPS_StoerGen FlexGPS_StoerGenCmd __asm__("d_08092c68");
int FlexGPS_ChangeGPS_SIO_Timing(int fd, int fast);
short FlexGPS_getCoreVersion(void);
int GpsGetUbxConfigVersion(short ver) __asm__("FUN_08054dc0");
int GpsGetUbxConfig(int cfg, struct FlexGPS_Config *out) __asm__("FUN_08054f00");

struct FlexGPS_QElem {
    char *buf;
    unsigned long flags;
    struct FlexGPS_QElem *next;
    unsigned long telNr;
    unsigned long bufSize;
    unsigned int len;
    char pad18[0x24 - 0x18];
    char data[1];
};
