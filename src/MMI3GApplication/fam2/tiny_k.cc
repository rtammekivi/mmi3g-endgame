/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo ti085ee678 __asm__("d_09ce255c");
int find085ee678(char *, const int *) __asm__("FUN_085ee614");
char *at085ee678(char *, int) __asm__("FUN_085ee474");
int f085ee678(char *self, int *b) __asm__("FUN_085ee678");
int f085ee678(char *self, int *b)
{
    CHBTrace trace(&ti085ee678);
    char *a = self + 4;
    int r = -1;
    int k = *b;
    int i = find085ee678(a, &k);
    if (i != -1)
        r = *(int *)(at085ee678(a, i) + 32);
    return r;
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti085ee748 __asm__("d_09ce2574");
int find085ee748(char *, const int *) __asm__("FUN_085ee614");
char *at085ee748(char *, int) __asm__("FUN_085ee474");
int f085ee748(char *self, int *b) __asm__("FUN_085ee748");
int f085ee748(char *self, int *b)
{
    CHBTrace trace(&ti085ee748);
    char *a = self + 4;
    int r = -1;
    int k = *b;
    int i = find085ee748(a, &k);
    if (i != -1)
        r = *(int *)(at085ee748(a, i) + 28);
    return r;
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti085ee818 __asm__("d_09ce258c");
int find085ee818(char *, const int *) __asm__("FUN_085ee614");
char *at085ee818(char *, int) __asm__("FUN_085ee474");
int f085ee818(char *self, int *b) __asm__("FUN_085ee818");
int f085ee818(char *self, int *b)
{
    CHBTrace trace(&ti085ee818);
    char *a = self + 4;
    int r = -1;
    int k = *b;
    int i = find085ee818(a, &k);
    if (i != -1)
        r = *(int *)(at085ee818(a, i) + 24);
    return r;
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti085ee8e8 __asm__("d_09ce25a4");
int find085ee8e8(char *, const int *) __asm__("FUN_085ee614");
char *at085ee8e8(char *, int) __asm__("FUN_085ee474");
int f085ee8e8(char *self, int *b) __asm__("FUN_085ee8e8");
int f085ee8e8(char *self, int *b)
{
    CHBTrace trace(&ti085ee8e8);
    char *a = self + 4;
    int r = -1;
    int k = *b;
    int i = find085ee8e8(a, &k);
    if (i != -1)
        r = *(int *)(at085ee8e8(a, i) + 20);
    return r;
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti085eeaf8 __asm__("d_09ce2610");
int find085eeaf8(char *, const int *) __asm__("FUN_085ee614");
char *at085eeaf8(char *, int) __asm__("FUN_085ee474");
int f085eeaf8(char *self, int *b) __asm__("FUN_085eeaf8");
int f085eeaf8(char *self, int *b)
{
    CHBTrace trace(&ti085eeaf8);
    char *a = self + 4;
    int r = -1;
    int k = *b;
    int i = find085eeaf8(a, &k);
    if (i != -1)
        r = *(int *)(at085eeaf8(a, i) + 0);
    return r;
}
