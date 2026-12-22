/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c memset=0x0804b7cc opendir=0x0804ba88 readdir=0x08049f4c closedir=0x0804cee0 strcmp=0x0804bcd4 strerror=0x080491bc */
#include "CHBTrace.h"

extern const CHBTraceInfo s_findTrace __asm__("d_09cf5950");
extern const char s_proc[] __asm__("s_095cfb68");
extern const char s_openFailed[] __asm__("s_095cfb7c");
extern const char s_readFailed[] __asm__("s_095cfb8c");
extern const short *s_characterTypes __asm__("d_09a610f0");

struct CDirectoryEntry {
    int m_0[5];
    char m_name[1];
};

extern "C" {
void *memset(void *data, int value, unsigned size);
void *opendir(const char *name);
CDirectoryEntry *readdir(void *directory);
int closedir(void *directory);
int strcmp(const char *a, const char *b);
char *strerror(int error);
}

int *errnoAddress() __asm__("FUN_0804acc0");
int toNumber(const char *text, char **end, int base) __asm__("FUN_08049dfc");

struct CSwdlProcessList {
    int find(const char *name) __asm__("FUN_086ee618");
    const char *nameOf(const char *process, char *buffer) __asm__("FUN_086ee50c");
};

int CSwdlProcessList::find(const char *name)
{
    CDirectoryEntry *entry = 0;
    CHBTrace trace(&s_findTrace);
    char buffer[50];
    memset(buffer, 0, sizeof(buffer));
    int process = -1;
    void *directory = opendir(s_proc);
    if (!directory) {
        int *code = errnoAddress();
        if (trace.isEnabled(64))
            trace.debug(s_openFailed, s_proc, strerror(*code));
        closedir(directory);
        return -1;
    }
    *errnoAddress() = 0;
    while ((entry = readdir(directory))) {
        const char *text = entry->m_name;
        int isDigit = s_characterTypes[text[0]] & 32;
        if (isDigit) {
            const char *found = nameOf(text, buffer);
            if (found && strcmp(name, found) == 0) {
                process = toNumber(text, 0, 10);
                break;
            }
            *errnoAddress() = 0;
        }
    }
    int *code = errnoAddress();
    if (*code) {
        if (trace.isEnabled(64))
            trace.debug(s_readFailed, strerror(*code));
        closedir(directory);
        return -1;
    }
    closedir(directory);
    return process;
}
