/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
struct CHBMutex;
extern CHBMutex s_firstMutex __asm__("d_09cf588c");
extern CHBMutex s_secondMutex __asm__("d_09cf5884");
extern CHBMutex s_thirdMutex __asm__("d_09cf587c");
void createMutex(CHBMutex *mutex, int isRecursive, int isShared) __asm__("FUN_080847d8");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void initSwdlMutexes(int initialize, int priority) __asm__("FUN_086e3188");

void initSwdlMutexes(int initialize, int priority)
{
    if (int isActive = priority == 0xffff && initialize == 1)
        createMutex(&s_firstMutex, 1, 0);
    if (int isActive = priority == 0xffff && initialize == 1)
        createMutex(&s_secondMutex, 1, 0);
    if (int isActive = priority == 0xffff && initialize == 1)
        createMutex(&s_thirdMutex, 1, 0);
    if (int isActive = priority == 0xffff && initialize == 0)
        destroyMutex(&s_thirdMutex);
    if (int isActive = priority == 0xffff && initialize == 0)
        destroyMutex(&s_secondMutex);
    if (int isActive = priority == 0xffff && initialize == 0)
        destroyMutex(&s_firstMutex);
}
