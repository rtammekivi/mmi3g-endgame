/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadStringSet __asm__("d_09d02ed0");
extern const CHBTraceInfo traceWriteStringSet __asm__("d_09d02edc");
extern const CHBTraceInfo traceReadIntSet __asm__("d_09d02ee8");
extern const CHBTraceInfo traceWriteIntSet __asm__("d_09d02ef4");
extern const char textReadStringSet[] __asm__("s_096b124c");
extern const char textWriteStringSet[] __asm__("s_096b12a0");
extern const char textReadIntSet[] __asm__("s_096b1304");
extern const char textWriteIntSet[] __asm__("s_096b1358");

void CPersistencePresCtrl::requestReadStringSet(const int &nameSpace, const long long &key, const int &count)
{
    CHBTrace trace(&traceReadStringSet);
    trace.info(textReadStringSet, nameSpace, key, count);
    database()->requestReadStringSet(nameSpace, key, count);
}

void CPersistencePresCtrl::requestWriteStringSet(const int &nameSpace, const long long &key, const int &count,
                                                 const CPersistenceStringArray &data)
{
    CHBTrace trace(&traceWriteStringSet);
    if (trace.isEnabled(64))
        trace.debug(textWriteStringSet, nameSpace, key, count, data.size());
    database()->requestWriteStringSet(nameSpace, key, count, data);
}

void CPersistencePresCtrl::requestReadIntSet(const int &nameSpace, const long long &key, const int &count)
{
    CHBTrace trace(&traceReadIntSet);
    trace.info(textReadIntSet, nameSpace, key, count);
    database()->requestReadIntSet(nameSpace, key, count);
}

void CPersistencePresCtrl::requestWriteIntSet(const int &nameSpace, const long long &key, const int &count,
                                                 const CPersistenceIntArray &data)
{
    CHBTrace trace(&traceWriteIntSet);
    if (trace.isEnabled(64))
        trace.debug(textWriteIntSet, nameSpace, key, count, data.size());
    database()->requestWriteIntSet(nameSpace, key, count, data);
}
