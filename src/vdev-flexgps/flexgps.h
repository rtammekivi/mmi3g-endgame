#include <pthread.h>

enum {
    GPS_ANTSTATUS_INIT,
    GPS_ANTSTATUS_DONTKNOW,
    GPS_ANTSTATUS_OK,
    GPS_ANTSTATUS_SHORT,
    GPS_ANTSTATUS_OPEN
};

struct FlexGPS_Version {
    char pad0[0x28];
    int valid;
    char pad2c[0x34 - 0x2c];
    int minor;
    int major;
};

struct FlexGPS_Ant {
    char pad0[0x1c];
    unsigned int state;
};

struct FlexGPS {
    char pad0[0x13c];
    struct FlexGPS_Version ver;
    char pad178[0x17c - 0x178];
    struct FlexGPS_Ant ant;
};

extern struct FlexGPS g_FlexGPS __asm__("d_08092a90");
extern pthread_mutex_t FlexGPS_VersionMutex __asm__("d_0808d6dc");
extern int DbgFd __asm__("d_08092c7c");
extern int DbgLvlInfo __asm__("d_08092a7c");

int DbgLvlOut(int fd, int lvl, const char *fmt, ...);
