/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
int memoryRequest0(void *self, void *request, void *answer) __asm__("FUN_086f6f48");
int memoryRequest1(void *self, void *request, void *answer) __asm__("FUN_086f68d8");
int memoryRequest2(void *self, void *request, void *answer) __asm__("FUN_086f6760");
int memoryRequest3(void *self, void *request, void *answer) __asm__("FUN_086f65b8");
int memoryRequest4(void *self, void *request, void *answer) __asm__("FUN_086f63fc");
int memoryRequest5(void *self, void *request, void *answer) __asm__("FUN_086f62d4");
int memoryRequest6(void *self, void *request, void *answer) __asm__("FUN_086f64c0");
int memoryRequest7(void *self, void *request, void *answer) __asm__("FUN_086f6ae4");
int memoryRequest12(void *self, void *request, void *answer) __asm__("FUN_086f6d2c");

int dispatchMemoryRequest(void *self, unsigned function, void *request, void *answer) __asm__("FUN_086f7070");
int dispatchMemoryRequest(void *self, unsigned function, void *request, void *answer)
{
    int result = 2;
    switch (function) {
    case 0:
        result = memoryRequest0(self, request, answer);
        break;
    case 1:
        result = memoryRequest1(self, request, answer);
        break;
    case 2:
        result = memoryRequest2(self, request, answer);
        break;
    case 3:
        result = memoryRequest3(self, request, answer);
        break;
    case 4:
        result = memoryRequest4(self, request, answer);
        break;
    case 5:
        result = memoryRequest5(self, request, answer);
        break;
    case 6:
        result = memoryRequest6(self, request, answer);
        break;
    case 7:
        result = memoryRequest7(self, request, answer);
        break;
    case 12:
        result = memoryRequest12(self, request, answer);
        break;
    }
    return result;
}

int routineRequest0(void *self, void *request, void *answer) __asm__("FUN_086f8650");
int routineRequest1(void *self, void *request, void *answer) __asm__("FUN_086f8224");
int routineRequest2(void *self, void *request, void *answer) __asm__("FUN_086f7be8");
int routineRequest3(void *self, void *request, void *answer) __asm__("FUN_086f7e60");
int routineRequest7(void *self, void *request, void *answer) __asm__("FUN_086f7778");
int routineRequest8(void *self, void *request, void *answer) __asm__("FUN_086f7544");
int routineRequest9(void *self, void *request, void *answer) __asm__("FUN_086f73b0");
int routineRequest10(void *self, void *request, void *answer) __asm__("FUN_086f7628");
int routineRequest11(void *self, void *request, void *answer) __asm__("FUN_086f7d14");

int dispatchRoutineRequest(void *self, unsigned function, void *request, void *answer) __asm__("FUN_086f88d4");
int dispatchRoutineRequest(void *self, unsigned function, void *request, void *answer)
{
    int result = 2;
    switch (function) {
    case 0:
        result = routineRequest0(self, request, answer);
        break;
    case 1:
        result = routineRequest1(self, request, answer);
        break;
    case 2:
        result = routineRequest2(self, request, answer);
        break;
    case 3:
        result = routineRequest3(self, request, answer);
        break;
    case 7:
        result = routineRequest7(self, request, answer);
        break;
    case 8:
        result = routineRequest8(self, request, answer);
        break;
    case 9:
        result = routineRequest9(self, request, answer);
        break;
    case 10:
        result = routineRequest10(self, request, answer);
        break;
    case 11:
        result = routineRequest11(self, request, answer);
        break;
    }
    return result;
}

int versionRequest0(void *self, void *request, void *answer) __asm__("FUN_086f91bc");
int versionRequest1(void *self, void *request, void *answer) __asm__("FUN_086f9258");
int versionRequest2(void *self, void *request, void *answer) __asm__("FUN_086f91e4");
int versionRequest3(void *self, void *request, void *answer) __asm__("FUN_086f91f8");

int dispatchVersionRequest(void *self, unsigned function, void *request, void *answer) __asm__("FUN_086f92dc");
int dispatchVersionRequest(void *self, unsigned function, void *request, void *answer)
{
    int result = 2;
    switch (function) {
    case 0:
        result = versionRequest0(self, request, answer);
        break;
    case 1:
        result = versionRequest1(self, request, answer);
        break;
    case 3:
        result = versionRequest3(self, request, answer);
        break;
    case 2:
        result = versionRequest2(self, request, answer);
        break;
    }
    return result;
}

int startRoutine(void *self, void *request, void *answer) __asm__("FUN_086f8f50");
int calculateRoutine(void *self, void *request, void *answer) __asm__("FUN_086f8f64");
int routineResult(void *self, void *answer) __asm__("FUN_086f8fd0");

int dispatchChecksumRequest(void *self, int function, void *request, void *answer) __asm__("FUN_086f900c");
int dispatchChecksumRequest(void *self, int function, void *request, void *answer)
{
    switch (function) {
    case 0:
        return startRoutine(self, request, answer);
    case 1:
        return calculateRoutine(self, request, answer);
    case 2:
        return routineResult(self, answer);
    default:
        return 2;
    }
}
