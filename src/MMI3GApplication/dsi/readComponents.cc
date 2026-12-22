/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN9CHBStringC1EPKcj=0x08078018 _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#define CHBSTRING_SIZED_CTOR
#include "CHBString.h"
#include "CHBTrace.h"
#include "libcImports.h"

struct FILE;

extern const CHBTraceInfo s_componentsTrace __asm__("d_09cf5d48");
extern const char s_configKey[] __asm__("s_095d3790");
extern const char s_notSet[] __asm__("s_095d37a4");
extern const char s_readMode[] __asm__("d_095d37b4");
extern const char s_opened[] __asm__("s_095d37b8");
extern const char s_whitelistLine[] __asm__("d_095d37d4");
extern const char s_whitelistLastLine[] __asm__("s_095d37f0");
extern const char s_whitelistUsed[] __asm__("s_095d380c");
extern const char s_blacklist[] __asm__("s_095d3820");
extern const char s_whitelist[] __asm__("s_095d382c");
extern const char s_insert[] __asm__("s_095d3838");
extern const char s_openFailed[] __asm__("s_095d3848");

extern "C" char *getenv(const char *name) __asm__("FUN_08049494");
extern "C" FILE *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
extern "C" char *fgets(char *line, int size, FILE *file) __asm__("FUN_080497a4");
extern "C" int memcmp(const void *a, const void *b, unsigned size) __asm__("FUN_0804b0cc");

struct CDSIComponentNames {
    int insert(const CHBString &name) __asm__("FUN_086fa6e8");
};

extern CDSIComponentNames s_enabledComponents __asm__("d_09cf5cb0");
extern CDSIComponentNames s_disabledComponents __asm__("d_09cf5cc8");

CHBString &trimText(CHBString &text) __asm__("FUN_08078b58");
void readComponents() __asm__("FUN_086fa75c");

void readComponents()
{
    CHBTrace trace(&s_componentsTrace);
    char line[256];
    memset(line, 0, sizeof(line));
    const char *name = getenv(s_configKey);
    if (!name) {
        trace.info(s_notSet, s_configKey);
        return;
    }
    FILE *file;
    int isBlacklist = 1;
    file = fopen(name, s_readMode);
    if (file) {
        trace.info(s_opened, name);
        while (fgets(line, sizeof(line), file)) {
            if (!memcmp(line, s_whitelistLine, 26) || !memcmp(line, s_whitelistLastLine, 25)) {
                trace.info(s_whitelistUsed);
                isBlacklist = 0;
            } else if (line[0] != '#') {
                CHBString text;
                if (line[strlen(line) - 2] == '\r')
                    text = CHBString(line, strlen(line) - 2);
                else if (line[strlen(line) - 1] == '\n')
                    text = CHBString(line, strlen(line) - 1);
                else
                    text = CHBString(line, strlen(line));
                trimText(text);
                if (text.length()) {
                    (isBlacklist ? s_disabledComponents : s_enabledComponents).insert(text);
                    if (trace.isEnabled(64))
                        trace.debug(s_insert, text.c_str(), isBlacklist ? s_blacklist : s_whitelist);
                }
            }
        }
        fclose(file);
    } else {
        trace.error(s_openFailed, name);
    }
}
