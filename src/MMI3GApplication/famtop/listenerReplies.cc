/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace90 __asm__("d_09d83590");
extern const char sc534[] __asm__("s_099ec534");
extern const char sc570[] __asm__("s_099ec570");
extern const char sc5b4[] __asm__("s_099ec5b4");
extern const char sc5f8[] __asm__("s_099ec5f8");
extern const char sc64c[] __asm__("s_099ec64c");
struct GCFStruct;
int GCFStruct_GetIdentifier(GCFStruct *g, const char *k, char **v) __asm__("FUN_0804beb0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int getErrorCode(void *self, GCFStruct *g) __asm__("FUN_0923093c");
extern const char sResult[] __asm__("s_099ea74c");
extern const char sTimeout[] __asm__("s_099ea754");
extern const char sOk[] __asm__("s_099ea768");
extern const char sNotSupported[] __asm__("s_099ea778");
extern const char sNotAllowed[] __asm__("s_099ea790");
extern const char sParamError[] __asm__("s_099ea7a8");
extern const char sSystemError[] __asm__("s_099ea7c4");
extern const char sErrorCode[] __asm__("s_099ea7dc");
int getErrorCode(void *self, GCFStruct *g)
{
    int rc = 1;
    char *s = 0;
    CHBTrace t(&trace90);
    if (!g) {
        rc = 5;
    } else if (GCFStruct_GetIdentifier(g, sResult, &s) == 0) {
        if (StarRec_PAL_strcmp(sTimeout, s) == 0)
            rc = 0;
        else if (StarRec_PAL_strcmp(sOk, s) == 0)
            rc = 1;
        else if (StarRec_PAL_strcmp(sNotSupported, s) == 0)
            rc = 2;
        else if (StarRec_PAL_strcmp(sNotAllowed, s) == 0)
            rc = 3;
        else if (StarRec_PAL_strcmp(sParamError, s) == 0)
            rc = 4;
        else if (StarRec_PAL_strcmp(sSystemError, s) == 0)
            rc = 5;
        else
            rc = 5;
        if (rc != 1 && s)
            t.error(sErrorCode, s);
    }
    return rc;
}
struct Listener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int done(int rc, void *cookie);
};
void f09232b18(void *self, Listener *l, void *obj, void *cookie) __asm__("FUN_09232b18");
void f09232b18(void *self, Listener *l, void *obj, void *cookie)
{
    CHBTrace t(&trace90);
    t.info(sc534);
    int rc;
    if (obj) {
        rc = getErrorCode(self, (GCFStruct *)obj);
        if (rc != 1)
            t.error(sc570);
    } else {
        t.error(sc5b4);
        rc = 5;
    }
    if (l) {
        if (l->done(rc, cookie))
            t.error(sc5f8);
    } else {
        t.error(sc64c);
    }
}
extern const char sbef0[] __asm__("s_099ebef0");
extern const char safac[] __asm__("s_099eafac");
extern const char safb8[] __asm__("s_099eafb8");
extern const char sbf04[] __asm__("s_099ebf04");
extern const char sbf44[] __asm__("s_099ebf44");
extern const char sbf94[] __asm__("s_099ebf94");
extern const char sbfdc[] __asm__("s_099ebfdc");
struct Listener2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int done(int rc);
};
void f09232464(void *self, Listener2 *l, GCFStruct *g) __asm__("FUN_09232464");
void f09232464(void *self, Listener2 *l, GCFStruct *g)
{
    int rc = 1;
    char *s = 0;
    CHBTrace t(&trace90);
    if (GCFStruct_GetIdentifier(g, sbef0, &s) == 0) {
        if (StarRec_PAL_strcmp(safac, s) == 0)
            rc = 0;
        else if (StarRec_PAL_strcmp(safb8, s) != 0)
            t.error(sbf04);
        if (l) {
            if (l->done(rc))
                t.error(sbf44);
        } else {
            t.error(sbf94);
        }
    } else {
        t.error(sbfdc);
    }
}
