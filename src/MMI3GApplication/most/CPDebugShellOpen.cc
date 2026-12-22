/* cflags: -gcc=3.4 -fno-builtin -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strlen=0x0804cc08 memset=0x0804b7cc strcat=0x0804a8ec __stackavail=0x0804a080 */
#include "CHBTrace.h"

extern const CHBTraceInfo openInfo __asm__("d_09cf6c6c");
extern const char stdoutSuffix[] __asm__("d_095deea8");
extern const char stdinSuffix[] __asm__("d_095deeb0");
extern const char openInText[] __asm__("d_095deeb8");
extern const char openOutText[] __asm__("d_095deee8");

extern "C" unsigned strlen(const char *text);
extern "C" void *memset(void *data, int value, unsigned size);
extern "C" char *strcat(char *text, const char *tail);
extern "C" unsigned __stackavail();

#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)

class CHBChannel {
public:
    bool open(const char *path, int flags) __asm__("FUN_0807ff70");

private:
    int m_0[3];
};

class CPDebugShell {
public:
    bool open(const char *path) __asm__("FUN_087436a8");

private:
    CHBChannel m_in;
    CHBChannel m_out;
};

bool CPDebugShell::open(const char *path)
{
    CHBTrace trace(&openInfo);
    bool result = false;
    if (path) {
        unsigned outSize = strlen(path) + strlen(stdoutSuffix) + 1;
        unsigned inSize = strlen(path) + strlen(stdinSuffix) + 1;
        char *outPath = outSize ? (char *)alloca(outSize) : 0;
        char *inPath = inSize ? (char *)alloca(inSize) : 0;
        bool ready = outPath && inPath;
        if (ready) {
            memset(outPath, 0, outSize);
            memset(inPath, 0, inSize);
            strcat(outPath, path);
            strcat(outPath, stdoutSuffix);
            strcat(inPath, path);
            strcat(inPath, stdinSuffix);
            result = m_in.open(inPath, 3);
            trace.info(openInText, outPath, result);
            result &= m_out.open(outPath, 3);
            trace.info(openOutText, outPath, result);
        }
    }
    return result;
}
