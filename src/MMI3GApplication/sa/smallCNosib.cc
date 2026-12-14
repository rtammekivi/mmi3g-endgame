/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
extern char vtA0905c910[] __asm__("d_09989878");
extern char vtB0905c910[] __asm__("d_099898fc");
void dq0905c910(char *) __asm__("FUN_0905bdf8");
void dp0905c910(char *) __asm__("FUN_0906bf40");
void db0905c910(char *) __asm__("FUN_086fdc78");
void f0905c910(char *self) __asm__("FUN_0905c910");
void f0905c910(char *self)
{
    char *vt = vtA0905c910;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtB0905c910;
    dq0905c910(q);
    dp0905c910(p);
    db0905c910(self);
}


extern char vtA0905df1c[] __asm__("d_0998a760");
extern char vtB0905df1c[] __asm__("d_0998a7e4");
void dq0905df1c(char *) __asm__("FUN_0905d85c");
void dp0905df1c(char *) __asm__("FUN_0906f554");
void db0905df1c(char *) __asm__("FUN_086fdc78");
void f0905df1c(char *self) __asm__("FUN_0905df1c");
void f0905df1c(char *self)
{
    char *vt = vtA0905df1c;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtB0905df1c;
    dq0905df1c(q);
    dp0905df1c(p);
    db0905df1c(self);
}

