/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strcmp=0x0804bcd4 fopen=0x0804b778 fclose=0x0804b98c */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" {
int strcmp(const char *a, const char *b);
struct FILE;
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *f);
}

extern const CHBTraceInfo traceFileExists __asm__("d_09cfc6a4");
extern const char schemeFile[] __asm__("s_096526f0");
extern const char modeRead[] __asm__("s_096526f8");
extern const char msgNoFile[] __asm__("s_096526fc");

struct CBrowserUrlMap {
    const char *scheme(CHBString url) __asm__("FUN_08820fd0");
};

class CBrowserPresCtrlFile {
public:
    int fileExists(const CHBString &url) __asm__("FUN_0881208c");

private:
    char m_0[0x3b4];
    CBrowserUrlMap m_urls;
};

int CBrowserPresCtrlFile::fileExists(const CHBString &url)
{
    CHBTrace trace(&traceFileExists);
    if (strcmp(schemeFile, m_urls.scheme(url)) != 0)
        return 1;
    CHBString path = url.mid(url.length() - 7);
    FILE *f = fopen(path.c_str(), modeRead);
    if (f == 0) {
        if (trace.isEnabled(64))
            trace.debug(msgNoFile, path.c_str());
        return 0;
    }
    fclose(f);
    return 1;
}
