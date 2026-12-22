/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CErrorEnvironmentC1Ev=0x08c7aa10 _ZN17CErrorEnvironmentD1Ev=0x08c7aa60 */
#include "CPNavUpdateCtrl.h"

int openFile(const char *path, const char *mode) __asm__("FUN_0804b778");
int closeFile(int file) __asm__("FUN_0804b98c");
int writeFile(const void *data, int size, int count, int file) __asm__("FUN_0804c5e8");

extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const char sRb[] __asm__("d_0956f360");
extern const char sCannotOpenForRead[] __asm__("s_0956fafc");
extern const char sReadLine[] __asm__("s_0956fb4c");
extern const char sPkgdb[] __asm__("s_0956fb9c");
extern const char sComment[] __asm__("d_0956fba4");
extern const char sWriteLineUnchanged[] __asm__("s_0956fba8");
extern const char sLineEnd[] __asm__("d_0956fbf4");
extern const char sWriteLineChanged[] __asm__("s_0956fbf8");
extern const char sANYDatabaseTest[] __asm__("s_0956fc40");
extern const char sWb[] __asm__("d_0956fc54");
extern const char sCannotOpenForWrite[] __asm__("s_0956fc58");

int CPNavUpdateCtrl::rewriteAciosFile(const CHBString &path)
{
    CHBTrace trace(&traceWorker);
    CHBString content;
    int file = openFile(path.c_str(), sRb);
    if (file == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCannotOpenForRead, path.c_str());
        return 0;
    }
    CHBStringIterator position;
    CHBString before;
    CHBString after;
    CHBString line;
    while (readLine(line, file) == 1) {
        if (trace.isEnabled(64))
            trace.debug(sReadLine, line.c_str(), line.length());
        position = line.find(CHBString(sPkgdb));
        if ((position == line.end() || CHBString(sComment) == line.left(1)) != false) {
            if (trace.isEnabled(64))
                trace.debug(sWriteLineUnchanged);
            content += line;
            content += sLineEnd;
        } else {
            before = line.left(position);
            after = line.mid(position);
            if (trace.isEnabled(64))
                trace.debug(sWriteLineChanged);
            content += sANYDatabaseTest;
            content += after;
            content += sLineEnd;
        }
    }
    if (file != 0)
        closeFile(file);
    file = openFile(path.c_str(), sWb);
    if (file == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCannotOpenForWrite, path.c_str());
        return 0;
    }
    writeFile(content.c_str(), 1, content.size(), file);
    closeFile(file);
    return 1;
}
