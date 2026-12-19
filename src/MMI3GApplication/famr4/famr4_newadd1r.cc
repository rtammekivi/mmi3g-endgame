/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M088915b8C1EPcRKi=0x088909dc _ZN9M08892084C1EPcRKi=0x08890a30 _ZN9M08892d70C1EPcRKi=0x08890c90 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti088915b8 __asm__("d_09cffe08");
extern const char m088915b8[] __asm__("s_0968a694");
struct M088915b8 {
    char m[16];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M088915b8(char *owner, const int &a);
};
void add088915b8(char *, M088915b8 *) __asm__("FUN_08883278");
void f088915b8(char *self, const int &a) __asm__("FUN_088915b8");
void f088915b8(char *self, const int &a)
{
    CHBTrace t(&ti088915b8);
    t.info(m088915b8, a);
    add088915b8(self + 1224, new M088915b8(self, a));
}

extern const CHBTraceInfo ti08892084 __asm__("d_09cffdfc");
extern const char m08892084[] __asm__("s_0968a958");
struct M08892084 {
    char m[16];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08892084(char *owner, const int &a);
};
void add08892084(char *, M08892084 *) __asm__("FUN_08883278");
void f08892084(char *self, const int &a) __asm__("FUN_08892084");
void f08892084(char *self, const int &a)
{
    CHBTrace t(&ti08892084);
    t.info(m08892084, a);
    add08892084(self + 1224, new M08892084(self, a));
}

extern const CHBTraceInfo ti08892d70 __asm__("d_09cffbec");
extern const char m08892d70[] __asm__("s_0968acdc");
struct M08892d70 {
    char m[16];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08892d70(char *owner, const int &a);
};
void add08892d70(char *, M08892d70 *) __asm__("FUN_08883278");
void f08892d70(char *self, const int &a) __asm__("FUN_08892d70");
void f08892d70(char *self, const int &a)
{
    CHBTrace t(&ti08892d70);
    t.info(m08892d70, a);
    add08892d70(self + 1224, new M08892d70(self, a));
}
