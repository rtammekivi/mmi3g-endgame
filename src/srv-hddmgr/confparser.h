#ifndef CONFPARSER_H
#define CONFPARSER_H

#include <stdio.h>

enum {
    CONF_INTEGER = 1,
    CONF_STRING = 2,
    CONF_FLAGS = 3,
    CONF_PROCESS = 4,
    CONF_PATH = 5,
    CONF_PREFIX = 7,
    CONF_REQUEST = 8,
    CONF_MOUNT = 9,
    CONF_STATE = 10
};

typedef struct conf_entry {
    char type;
    char max;
    char stride;
    unsigned char size;
    void *addr;
    const char *name;
} conf_entry_t;

extern const char confProgramName[] __asm__("d_08055610");
extern const char *persistencyRequestNames[2] __asm__("d_08056a6c");
extern const char *const confFlagNames[5] __asm__("d_08054a1c");
extern const char *const confAccessNames[5] __asm__("d_08054a54");
extern const conf_entry_t confEntries[] __asm__("d_08054cf8");
extern const conf_entry_t persistencyEntries[] __asm__("d_08055004");

char *confReadLine(char *buf, unsigned size, FILE *fp) __asm__("FUN_0804f44c");
unsigned confParseFlags(char *str) __asm__("FUN_0804f588");
int confParseAccess(char *str) __asm__("FUN_0804f670");
int confParseRequest(char *str) __asm__("FUN_0804f774");
int confSplitArgs(char *str, char **argv, int max) __asm__("FUN_0804f804");
int confParseMount(const char *str) __asm__("FUN_0804f898");
const char *confRequestName(int request) __asm__("FUN_0804fcf0");
int confParseState(char *str) __asm__("FUN_0804fd20");
int confParseFile(const char *path, const conf_entry_t *table) __asm__("FUN_0804fd64");
int persistencyStore(const char *path, const hddmgr_persistency_t *data) __asm__("FUN_08050224");
int hddMgrConfigure(int argc, char **argv) __asm__("FUN_08050444");
int eepromRead(unsigned *value) __asm__("FUN_08050624");
int eepromWrite(unsigned value) __asm__("FUN_080506d0");

const char *hddMgrFsmStateName(int state) __asm__("FUN_0804d0b0");
int hddMgrFsmStateFromName(const char *name) __asm__("FUN_0804d0f0");

#endif
