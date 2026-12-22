/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"

inline void *operator new(unsigned, void *place) throw()
{
    return place;
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCPDMSUserDefinedFunctionsRegisterFunctions __asm__("d_09ce16d0");
extern const char textCPDMSUserDefinedFunctionsRegisterFunctions[] __asm__("s_0958ab24");
extern CHBString defaultString __asm__("d_09ce16cc");
extern CHBString defaultString2 __asm__("d_09ce16c8");
extern CHBString defaultString3 __asm__("d_09ce16c4");
extern CHBString defaultString4 __asm__("d_09ce16c0");
extern CHBString string __asm__("d_09ce16b8");
extern const char textEmpty[] __asm__("s_0958a980");

void registerDMSUserDefinedFunctions(int initialize, int priority) __asm__("FUN_085cb1d0");

void registerDMSUserDefinedFunctions(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCPDMSUserDefinedFunctionsRegisterFunctions, textCPDMSUserDefinedFunctionsRegisterFunctions);
    if (int c = g)
        new (&defaultString) CHBString;
    if (int c = g)
        new (&defaultString2) CHBString;
    if (int c = g)
        new (&defaultString3) CHBString;
    if (int c = g)
        new (&defaultString4) CHBString;
    if (int c = g)
        constructString(&string, textEmpty);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        destroyString(&string);
    if (int c = g)
        destroyString(&defaultString4);
    if (int c = g)
        destroyString(&defaultString3);
    if (int c = g)
        destroyString(&defaultString2);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        destroyString(&defaultString);
    if (int c = g)
        traceInfoFini(&traceCPDMSUserDefinedFunctionsRegisterFunctions);
}
