/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Tab {
    int v0, v1, v2, v3, v4, z;
    const char *p;
    const char *q;
};

extern int flag08088758 __asm__("d_09a3187c");
extern Tab tab08088758 __asm__("d_09a6b6b8");
extern const char *ptrA08088758 __asm__("d_09a31880");
extern const char *ptrB08088758 __asm__("d_09a31884");
extern const char strA08088758[] __asm__("d_093d6cf8");
extern const char strB08088758[] __asm__("d_093d6d04");

Tab *get08088758() __asm__("FUN_08088758");

Tab *get08088758()
{
    if (flag08088758 == 0) {
        ptrA08088758 = strA08088758;
        ptrB08088758 = strB08088758;
        tab08088758.v0 = 3;
        tab08088758.v1 = 3;
        tab08088758.v2 = 2;
        tab08088758.v3 = 3;
        tab08088758.p = strA08088758;
        tab08088758.q = strB08088758;
        tab08088758.v4 = 1;
        tab08088758.z = 0;
        flag08088758 = 1;
    }
    return &tab08088758;
}

extern int flag0808a44c __asm__("d_09a31888");
extern Tab tab0808a44c __asm__("d_09a6b704");
extern const char *ptrA0808a44c __asm__("d_09a3188c");
extern const char *ptrB0808a44c __asm__("d_09a31890");
extern const char strA0808a44c[] __asm__("d_093d6f34");
extern const char strB0808a44c[] __asm__("d_093d6f5c");

Tab *get0808a44c() __asm__("FUN_0808a44c");

Tab *get0808a44c()
{
    if (flag0808a44c == 0) {
        ptrA0808a44c = strA0808a44c;
        ptrB0808a44c = strB0808a44c;
        tab0808a44c.v0 = 14;
        tab0808a44c.v1 = 4;
        tab0808a44c.v2 = 8;
        tab0808a44c.v3 = 10;
        tab0808a44c.p = strA0808a44c;
        tab0808a44c.q = strB0808a44c;
        tab0808a44c.v4 = 3;
        tab0808a44c.z = 0;
        flag0808a44c = 1;
    }
    return &tab0808a44c;
}

extern int flag080d1c24 __asm__("d_09a3190c");
extern Tab tab080d1c24 __asm__("d_09a6c740");
extern const char *ptrA080d1c24 __asm__("d_09a31910");
extern const char *ptrB080d1c24 __asm__("d_09a31914");
extern const char strA080d1c24[] __asm__("d_093e2210");
extern const char strB080d1c24[] __asm__("d_093e2230");

Tab *get080d1c24() __asm__("FUN_080d1c24");

Tab *get080d1c24()
{
    if (flag080d1c24 == 0) {
        ptrA080d1c24 = strA080d1c24;
        ptrB080d1c24 = strB080d1c24;
        tab080d1c24.v0 = 8;
        tab080d1c24.v1 = 5;
        tab080d1c24.v2 = 0;
        tab080d1c24.v3 = 8;
        tab080d1c24.p = strA080d1c24;
        tab080d1c24.q = strB080d1c24;
        tab080d1c24.v4 = 2;
        tab080d1c24.z = 0;
        flag080d1c24 = 1;
    }
    return &tab080d1c24;
}

extern int flag080ebb44 __asm__("d_09a3192c");
extern Tab tab080ebb44 __asm__("d_09a6ca3c");
extern const char *ptrA080ebb44 __asm__("d_09a31930");
extern const char *ptrB080ebb44 __asm__("d_09a31934");
extern const char strA080ebb44[] __asm__("d_093e6534");
extern const char strB080ebb44[] __asm__("d_093e6550");

Tab *get080ebb44() __asm__("FUN_080ebb44");

Tab *get080ebb44()
{
    if (flag080ebb44 == 0) {
        ptrA080ebb44 = strA080ebb44;
        ptrB080ebb44 = strB080ebb44;
        tab080ebb44.v0 = 5;
        tab080ebb44.v1 = 3;
        tab080ebb44.v2 = 0;
        tab080ebb44.v3 = 7;
        tab080ebb44.p = strA080ebb44;
        tab080ebb44.q = strB080ebb44;
        tab080ebb44.v4 = 3;
        tab080ebb44.z = 0;
        flag080ebb44 = 1;
    }
    return &tab080ebb44;
}

extern int flag080f009c __asm__("d_09a31938");
extern Tab tab080f009c __asm__("d_09a6cab4");
extern const char *ptrA080f009c __asm__("d_09a3193c");
extern const char *ptrB080f009c __asm__("d_09a31940");
extern const char strA080f009c[] __asm__("d_093e693c");
extern const char strB080f009c[] __asm__("d_093e6950");

Tab *get080f009c() __asm__("FUN_080f009c");

Tab *get080f009c()
{
    if (flag080f009c == 0) {
        ptrA080f009c = strA080f009c;
        ptrB080f009c = strB080f009c;
        tab080f009c.v0 = 5;
        tab080f009c.v1 = 2;
        tab080f009c.v2 = 1;
        tab080f009c.v3 = 5;
        tab080f009c.p = strA080f009c;
        tab080f009c.q = strB080f009c;
        tab080f009c.v4 = 3;
        tab080f009c.z = 0;
        flag080f009c = 1;
    }
    return &tab080f009c;
}

extern int flag080f2ce0 __asm__("d_09a31944");
extern Tab tab080f2ce0 __asm__("d_09a6cb04");
extern const char *ptrA080f2ce0 __asm__("d_09a31948");
extern const char *ptrB080f2ce0 __asm__("d_09a3194c");
extern const char strA080f2ce0[] __asm__("d_093e6c0c");
extern const char strB080f2ce0[] __asm__("d_093e6c10");

Tab *get080f2ce0() __asm__("FUN_080f2ce0");

Tab *get080f2ce0()
{
    if (flag080f2ce0 == 0) {
        ptrA080f2ce0 = strA080f2ce0;
        ptrB080f2ce0 = strB080f2ce0;
        tab080f2ce0.v0 = 4;
        tab080f2ce0.v1 = 1;
        tab080f2ce0.v2 = 9;
        tab080f2ce0.v3 = 1;
        tab080f2ce0.p = strA080f2ce0;
        tab080f2ce0.q = strB080f2ce0;
        tab080f2ce0.v4 = 1;
        tab080f2ce0.z = 0;
        flag080f2ce0 = 1;
    }
    return &tab080f2ce0;
}

extern int flag08106de0 __asm__("d_09a31950");
extern Tab tab08106de0 __asm__("d_09a6cb88");
extern const char *ptrA08106de0 __asm__("d_09a31954");
extern const char *ptrB08106de0 __asm__("d_09a31958");
extern const char strA08106de0[] __asm__("d_093e8874");
extern const char strB08106de0[] __asm__("d_093e8aac");

Tab *get08106de0() __asm__("FUN_08106de0");

Tab *get08106de0()
{
    if (flag08106de0 == 0) {
        ptrA08106de0 = strA08106de0;
        ptrB08106de0 = strB08106de0;
        tab08106de0.v0 = 65;
        tab08106de0.v1 = 34;
        tab08106de0.v2 = 70;
        tab08106de0.v3 = 142;
        tab08106de0.p = strA08106de0;
        tab08106de0.q = strB08106de0;
        tab08106de0.v4 = 51;
        tab08106de0.z = 0;
        flag08106de0 = 1;
    }
    return &tab08106de0;
}

extern int flag081772c8 __asm__("d_09a32060");
extern Tab tab081772c8 __asm__("d_09a6dcfc");
extern const char *ptrA081772c8 __asm__("d_09a32064");
extern const char *ptrB081772c8 __asm__("d_09a32068");
extern const char strA081772c8[] __asm__("d_094014f8");
extern const char strB081772c8[] __asm__("d_094015c0");

Tab *get081772c8() __asm__("FUN_081772c8");

Tab *get081772c8()
{
    if (flag081772c8 == 0) {
        ptrA081772c8 = strA081772c8;
        ptrB081772c8 = strB081772c8;
        tab081772c8.v0 = 84;
        tab081772c8.v1 = 14;
        tab081772c8.v2 = 94;
        tab081772c8.v3 = 50;
        tab081772c8.p = strA081772c8;
        tab081772c8.q = strB081772c8;
        tab081772c8.v4 = 14;
        tab081772c8.z = 0;
        flag081772c8 = 1;
    }
    return &tab081772c8;
}

extern int flag081cc5d8 __asm__("d_09a328f8");
extern Tab tab081cc5d8 __asm__("d_09a760b8");
extern const char *ptrA081cc5d8 __asm__("d_09a328fc");
extern const char *ptrB081cc5d8 __asm__("d_09a32900");
extern const char strA081cc5d8[] __asm__("d_0940e728");
extern const char strB081cc5d8[] __asm__("d_0940e7bc");

Tab *get081cc5d8() __asm__("FUN_081cc5d8");

Tab *get081cc5d8()
{
    if (flag081cc5d8 == 0) {
        ptrA081cc5d8 = strA081cc5d8;
        ptrB081cc5d8 = strB081cc5d8;
        tab081cc5d8.v0 = 10;
        tab081cc5d8.v1 = 10;
        tab081cc5d8.v2 = 11;
        tab081cc5d8.v3 = 37;
        tab081cc5d8.p = strA081cc5d8;
        tab081cc5d8.q = strB081cc5d8;
        tab081cc5d8.v4 = 14;
        tab081cc5d8.z = 0;
        flag081cc5d8 = 1;
    }
    return &tab081cc5d8;
}

extern int flag081ce7a4 __asm__("d_09a32904");
extern Tab tab081ce7a4 __asm__("d_09a76104");
extern const char *ptrA081ce7a4 __asm__("d_09a32908");
extern const char *ptrB081ce7a4 __asm__("d_09a3290c");
extern const char strA081ce7a4[] __asm__("d_0940e984");
extern const char strB081ce7a4[] __asm__("d_0940e9e8");

Tab *get081ce7a4() __asm__("FUN_081ce7a4");

Tab *get081ce7a4()
{
    if (flag081ce7a4 == 0) {
        ptrA081ce7a4 = strA081ce7a4;
        ptrB081ce7a4 = strB081ce7a4;
        tab081ce7a4.v0 = 6;
        tab081ce7a4.v1 = 7;
        tab081ce7a4.v2 = 3;
        tab081ce7a4.v3 = 25;
        tab081ce7a4.p = strA081ce7a4;
        tab081ce7a4.q = strB081ce7a4;
        tab081ce7a4.v4 = 9;
        tab081ce7a4.z = 0;
        flag081ce7a4 = 1;
    }
    return &tab081ce7a4;
}

extern int flag081d0a74 __asm__("d_09a32910");
extern Tab tab081d0a74 __asm__("d_09a76150");
extern const char *ptrA081d0a74 __asm__("d_09a32914");
extern const char *ptrB081d0a74 __asm__("d_09a32918");
extern const char strA081d0a74[] __asm__("d_0940ebb0");
extern const char strB081d0a74[] __asm__("d_0940ec1c");

Tab *get081d0a74() __asm__("FUN_081d0a74");

Tab *get081d0a74()
{
    if (flag081d0a74 == 0) {
        ptrA081d0a74 = strA081d0a74;
        ptrB081d0a74 = strB081d0a74;
        tab081d0a74.v0 = 4;
        tab081d0a74.v1 = 5;
        tab081d0a74.v2 = 21;
        tab081d0a74.v3 = 27;
        tab081d0a74.p = strA081d0a74;
        tab081d0a74.q = strB081d0a74;
        tab081d0a74.v4 = 8;
        tab081d0a74.z = 0;
        flag081d0a74 = 1;
    }
    return &tab081d0a74;
}

extern int flag081d3454 __asm__("d_09a3291c");
extern Tab tab081d3454 __asm__("d_09a7619c");
extern const char *ptrA081d3454 __asm__("d_09a32920");
extern const char *ptrB081d3454 __asm__("d_09a32924");
extern const char strA081d3454[] __asm__("d_0940edbc");
extern const char strB081d3454[] __asm__("d_0940ef10");

Tab *get081d3454() __asm__("FUN_081d3454");

Tab *get081d3454()
{
    if (flag081d3454 == 0) {
        ptrA081d3454 = strA081d3454;
        ptrB081d3454 = strB081d3454;
        tab081d3454.v0 = 18;
        tab081d3454.v1 = 18;
        tab081d3454.v2 = 3;
        tab081d3454.v3 = 85;
        tab081d3454.p = strA081d3454;
        tab081d3454.q = strB081d3454;
        tab081d3454.v4 = 25;
        tab081d3454.z = 0;
        flag081d3454 = 1;
    }
    return &tab081d3454;
}

extern int flag081d64d0 __asm__("d_09a32928");
extern Tab tab081d64d0 __asm__("d_09a761e8");
extern const char *ptrA081d64d0 __asm__("d_09a3292c");
extern const char *ptrB081d64d0 __asm__("d_09a32930");
extern const char strA081d64d0[] __asm__("d_0940f0e4");
extern const char strB081d64d0[] __asm__("d_0940f120");

Tab *get081d64d0() __asm__("FUN_081d64d0");

Tab *get081d64d0()
{
    if (flag081d64d0 == 0) {
        ptrA081d64d0 = strA081d64d0;
        ptrB081d64d0 = strB081d64d0;
        tab081d64d0.v0 = 4;
        tab081d64d0.v1 = 4;
        tab081d64d0.v2 = 9;
        tab081d64d0.v3 = 15;
        tab081d64d0.p = strA081d64d0;
        tab081d64d0.q = strB081d64d0;
        tab081d64d0.v4 = 7;
        tab081d64d0.z = 0;
        flag081d64d0 = 1;
    }
    return &tab081d64d0;
}

extern int flag081d83f4 __asm__("d_09a32934");
extern Tab tab081d83f4 __asm__("d_09a76234");
extern const char *ptrA081d83f4 __asm__("d_09a32938");
extern const char *ptrB081d83f4 __asm__("d_09a3293c");
extern const char strA081d83f4[] __asm__("d_0940f2a0");
extern const char strB081d83f4[] __asm__("d_0940f3b0");

Tab *get081d83f4() __asm__("FUN_081d83f4");

Tab *get081d83f4()
{
    if (flag081d83f4 == 0) {
        ptrA081d83f4 = strA081d83f4;
        ptrB081d83f4 = strB081d83f4;
        tab081d83f4.v0 = 13;
        tab081d83f4.v1 = 14;
        tab081d83f4.v2 = 2;
        tab081d83f4.v3 = 68;
        tab081d83f4.p = strA081d83f4;
        tab081d83f4.q = strB081d83f4;
        tab081d83f4.v4 = 29;
        tab081d83f4.z = 0;
        flag081d83f4 = 1;
    }
    return &tab081d83f4;
}

extern int flag081da75c __asm__("d_09a32940");
extern Tab tab081da75c __asm__("d_09a76280");
extern const char *ptrA081da75c __asm__("d_09a32944");
extern const char *ptrB081da75c __asm__("d_09a32948");
extern const char strA081da75c[] __asm__("d_0940f5a8");
extern const char strB081da75c[] __asm__("d_0940f5d0");

Tab *get081da75c() __asm__("FUN_081da75c");

Tab *get081da75c()
{
    if (flag081da75c == 0) {
        ptrA081da75c = strA081da75c;
        ptrB081da75c = strB081da75c;
        tab081da75c.v0 = 1;
        tab081da75c.v1 = 2;
        tab081da75c.v2 = 1;
        tab081da75c.v3 = 10;
        tab081da75c.p = strA081da75c;
        tab081da75c.q = strB081da75c;
        tab081da75c.v4 = 5;
        tab081da75c.z = 0;
        flag081da75c = 1;
    }
    return &tab081da75c;
}

extern int flag081dbdfc __asm__("d_09a3294c");
extern Tab tab081dbdfc __asm__("d_09a762cc");
extern const char *ptrA081dbdfc __asm__("d_09a32950");
extern const char *ptrB081dbdfc __asm__("d_09a32954");
extern const char strA081dbdfc[] __asm__("d_0940f764");
extern const char strB081dbdfc[] __asm__("d_0940f7a8");

Tab *get081dbdfc() __asm__("FUN_081dbdfc");

Tab *get081dbdfc()
{
    if (flag081dbdfc == 0) {
        ptrA081dbdfc = strA081dbdfc;
        ptrB081dbdfc = strB081dbdfc;
        tab081dbdfc.v0 = 3;
        tab081dbdfc.v1 = 3;
        tab081dbdfc.v2 = 2;
        tab081dbdfc.v3 = 17;
        tab081dbdfc.p = strA081dbdfc;
        tab081dbdfc.q = strB081dbdfc;
        tab081dbdfc.v4 = 6;
        tab081dbdfc.z = 0;
        flag081dbdfc = 1;
    }
    return &tab081dbdfc;
}

extern int flag081dd34c __asm__("d_09a32958");
extern Tab tab081dd34c __asm__("d_09a76318");
extern const char *ptrA081dd34c __asm__("d_09a3295c");
extern const char *ptrB081dd34c __asm__("d_09a32960");
extern const char strA081dd34c[] __asm__("d_0940f8fc");
extern const char strB081dd34c[] __asm__("d_0940f964");

Tab *get081dd34c() __asm__("FUN_081dd34c");

Tab *get081dd34c()
{
    if (flag081dd34c == 0) {
        ptrA081dd34c = strA081dd34c;
        ptrB081dd34c = strB081dd34c;
        tab081dd34c.v0 = 5;
        tab081dd34c.v1 = 6;
        tab081dd34c.v2 = 0;
        tab081dd34c.v3 = 26;
        tab081dd34c.p = strA081dd34c;
        tab081dd34c.q = strB081dd34c;
        tab081dd34c.v4 = 6;
        tab081dd34c.z = 0;
        flag081dd34c = 1;
    }
    return &tab081dd34c;
}

extern int flag081df208 __asm__("d_09a32964");
extern Tab tab081df208 __asm__("d_09a76364");
extern const char *ptrA081df208 __asm__("d_09a32968");
extern const char *ptrB081df208 __asm__("d_09a3296c");
extern const char strA081df208[] __asm__("d_0940fad8");
extern const char strB081df208[] __asm__("d_0940fbb8");

Tab *get081df208() __asm__("FUN_081df208");

Tab *get081df208()
{
    if (flag081df208 == 0) {
        ptrA081df208 = strA081df208;
        ptrB081df208 = strB081df208;
        tab081df208.v0 = 13;
        tab081df208.v1 = 12;
        tab081df208.v2 = 12;
        tab081df208.v3 = 56;
        tab081df208.p = strA081df208;
        tab081df208.q = strB081df208;
        tab081df208.v4 = 25;
        tab081df208.z = 0;
        flag081df208 = 1;
    }
    return &tab081df208;
}

extern int flag083911ec __asm__("d_09a37720");
extern Tab tab083911ec __asm__("d_09cd96f0");
extern const char *ptrA083911ec __asm__("d_09a37724");
extern const char *ptrB083911ec __asm__("d_09a37728");
extern const char strA083911ec[] __asm__("d_094e7598");
extern const char strB083911ec[] __asm__("d_094e761c");

Tab *get083911ec() __asm__("FUN_083911ec");

Tab *get083911ec()
{
    if (flag083911ec == 0) {
        ptrA083911ec = strA083911ec;
        ptrB083911ec = strB083911ec;
        tab083911ec.v0 = 33;
        tab083911ec.v1 = 7;
        tab083911ec.v2 = 9;
        tab083911ec.v3 = 33;
        tab083911ec.p = strA083911ec;
        tab083911ec.q = strB083911ec;
        tab083911ec.v4 = 7;
        tab083911ec.z = 0;
        flag083911ec = 1;
    }
    return &tab083911ec;
}

extern int flag08395a98 __asm__("d_09a3772c");
extern Tab tab08395a98 __asm__("d_09cd9740");
extern const char *ptrA08395a98 __asm__("d_09a37730");
extern const char *ptrB08395a98 __asm__("d_09a37734");
extern const char strA08395a98[] __asm__("d_094e7954");
extern const char strB08395a98[] __asm__("d_094e79d4");

Tab *get08395a98() __asm__("FUN_08395a98");

Tab *get08395a98()
{
    if (flag08395a98 == 0) {
        ptrA08395a98 = strA08395a98;
        ptrB08395a98 = strB08395a98;
        tab08395a98.v0 = 26;
        tab08395a98.v1 = 6;
        tab08395a98.v2 = 22;
        tab08395a98.v3 = 32;
        tab08395a98.p = strA08395a98;
        tab08395a98.q = strB08395a98;
        tab08395a98.v4 = 11;
        tab08395a98.z = 0;
        flag08395a98 = 1;
    }
    return &tab08395a98;
}

extern int flag08451370 __asm__("d_09a3785c");
extern Tab tab08451370 __asm__("d_09cdc474");
extern const char *ptrA08451370 __asm__("d_09a37860");
extern const char *ptrB08451370 __asm__("d_09a37864");
extern const char strA08451370[] __asm__("d_0951bd88");
extern const char strB08451370[] __asm__("d_0951be9c");

Tab *get08451370() __asm__("FUN_08451370");

Tab *get08451370()
{
    if (flag08451370 == 0) {
        ptrA08451370 = strA08451370;
        ptrB08451370 = strB08451370;
        tab08451370.v0 = 3;
        tab08451370.v1 = 10;
        tab08451370.v2 = 1;
        tab08451370.v3 = 69;
        tab08451370.p = strA08451370;
        tab08451370.q = strB08451370;
        tab08451370.v4 = 10;
        tab08451370.z = 0;
        flag08451370 = 1;
    }
    return &tab08451370;
}

extern int flag084561a0 __asm__("d_09a37880");
extern Tab tab084561a0 __asm__("d_09cdc564");
extern const char *ptrA084561a0 __asm__("d_09a37884");
extern const char *ptrB084561a0 __asm__("d_09a37888");
extern const char strA084561a0[] __asm__("d_0951c438");
extern const char strB084561a0[] __asm__("d_0951c448");

Tab *get084561a0() __asm__("FUN_084561a0");

Tab *get084561a0()
{
    if (flag084561a0 == 0) {
        ptrA084561a0 = strA084561a0;
        ptrB084561a0 = strB084561a0;
        tab084561a0.v0 = 6;
        tab084561a0.v1 = 4;
        tab084561a0.v2 = 1;
        tab084561a0.v3 = 4;
        tab084561a0.p = strA084561a0;
        tab084561a0.q = strB084561a0;
        tab084561a0.v4 = 4;
        tab084561a0.z = 0;
        flag084561a0 = 1;
    }
    return &tab084561a0;
}

extern int flag084591c0 __asm__("d_09a3788c");
extern Tab tab084591c0 __asm__("d_09cdc5b4");
extern const char *ptrA084591c0 __asm__("d_09a37890");
extern const char *ptrB084591c0 __asm__("d_09a37894");
extern const char strA084591c0[] __asm__("d_0951c680");
extern const char strB084591c0[] __asm__("d_0951c6a8");

Tab *get084591c0() __asm__("FUN_084591c0");

Tab *get084591c0()
{
    if (flag084591c0 == 0) {
        ptrA084591c0 = strA084591c0;
        ptrB084591c0 = strB084591c0;
        tab084591c0.v0 = 8;
        tab084591c0.v1 = 3;
        tab084591c0.v2 = 14;
        tab084591c0.v3 = 10;
        tab084591c0.p = strA084591c0;
        tab084591c0.q = strB084591c0;
        tab084591c0.v4 = 6;
        tab084591c0.z = 0;
        flag084591c0 = 1;
    }
    return &tab084591c0;
}

extern int flag0845c340 __asm__("d_09a37898");
extern Tab tab0845c340 __asm__("d_09cdc604");
extern const char *ptrA0845c340 __asm__("d_09a3789c");
extern const char *ptrB0845c340 __asm__("d_09a378a0");
extern const char strA0845c340[] __asm__("d_0951c8d4");
extern const char strB0845c340[] __asm__("d_0951c908");

Tab *get0845c340() __asm__("FUN_0845c340");

Tab *get0845c340()
{
    if (flag0845c340 == 0) {
        ptrA0845c340 = strA0845c340;
        ptrB0845c340 = strB0845c340;
        tab0845c340.v0 = 21;
        tab0845c340.v1 = 3;
        tab0845c340.v2 = 6;
        tab0845c340.v3 = 13;
        tab0845c340.p = strA0845c340;
        tab0845c340.q = strB0845c340;
        tab0845c340.v4 = 6;
        tab0845c340.z = 0;
        flag0845c340 = 1;
    }
    return &tab0845c340;
}

extern int flag0845ec74 __asm__("d_09a378a4");
extern Tab tab0845ec74 __asm__("d_09cdc654");
extern const char *ptrA0845ec74 __asm__("d_09a378a8");
extern const char *ptrB0845ec74 __asm__("d_09a378ac");
extern const char strA0845ec74[] __asm__("d_0951cb34");
extern const char strB0845ec74[] __asm__("d_0951cb58");

Tab *get0845ec74() __asm__("FUN_0845ec74");

Tab *get0845ec74()
{
    if (flag0845ec74 == 0) {
        ptrA0845ec74 = strA0845ec74;
        ptrB0845ec74 = strB0845ec74;
        tab0845ec74.v0 = 5;
        tab0845ec74.v1 = 2;
        tab0845ec74.v2 = 3;
        tab0845ec74.v3 = 9;
        tab0845ec74.p = strA0845ec74;
        tab0845ec74.q = strB0845ec74;
        tab0845ec74.v4 = 5;
        tab0845ec74.z = 0;
        flag0845ec74 = 1;
    }
    return &tab0845ec74;
}

extern int flag08462868 __asm__("d_09a378b0");
extern Tab tab08462868 __asm__("d_09cdc6a4");
extern const char *ptrA08462868 __asm__("d_09a378b4");
extern const char *ptrB08462868 __asm__("d_09a378b8");
extern const char strA08462868[] __asm__("d_0951cdd4");
extern const char strB08462868[] __asm__("d_0951ce28");

Tab *get08462868() __asm__("FUN_08462868");

Tab *get08462868()
{
    if (flag08462868 == 0) {
        ptrA08462868 = strA08462868;
        ptrB08462868 = strB08462868;
        tab08462868.v0 = 36;
        tab08462868.v1 = 7;
        tab08462868.v2 = 14;
        tab08462868.v3 = 21;
        tab08462868.p = strA08462868;
        tab08462868.q = strB08462868;
        tab08462868.v4 = 13;
        tab08462868.z = 0;
        flag08462868 = 1;
    }
    return &tab08462868;
}

extern int flag08465fa4 __asm__("d_09a378bc");
extern Tab tab08465fa4 __asm__("d_09cdc6f4");
extern const char *ptrA08465fa4 __asm__("d_09a378c0");
extern const char *ptrB08465fa4 __asm__("d_09a378c4");
extern const char strA08465fa4[] __asm__("d_0951d0b8");
extern const char strB08465fa4[] __asm__("d_0951d118");

Tab *get08465fa4() __asm__("FUN_08465fa4");

Tab *get08465fa4()
{
    if (flag08465fa4 == 0) {
        ptrA08465fa4 = strA08465fa4;
        ptrB08465fa4 = strB08465fa4;
        tab08465fa4.v0 = 15;
        tab08465fa4.v1 = 6;
        tab08465fa4.v2 = 5;
        tab08465fa4.v3 = 24;
        tab08465fa4.p = strA08465fa4;
        tab08465fa4.q = strB08465fa4;
        tab08465fa4.v4 = 15;
        tab08465fa4.z = 0;
        flag08465fa4 = 1;
    }
    return &tab08465fa4;
}

extern int flag0846887c __asm__("d_09a378c8");
extern Tab tab0846887c __asm__("d_09cdc754");
extern const char *ptrA0846887c __asm__("d_09a378cc");
extern const char *ptrQ0846887c __asm__("d_09a378d0");
extern const char strA0846887c[] __asm__("d_0951d3b0");

Tab *get0846887c() __asm__("FUN_0846887c");

Tab *get0846887c()
{
    if (flag0846887c == 0) {
        ptrA0846887c = strA0846887c;
        tab0846887c.v0 = 0;
        tab0846887c.v1 = 1;
        tab0846887c.v2 = 2;
        tab0846887c.v3 = 5;
        tab0846887c.p = strA0846887c;
        tab0846887c.q = ptrQ0846887c;
        tab0846887c.v4 = 3;
        tab0846887c.z = 0;
        flag0846887c = 1;
    }
    return &tab0846887c;
}

extern int flag0846fd1c __asm__("d_09a378d4");
extern Tab tab0846fd1c __asm__("d_09cdc7f4");
extern const char *ptrA0846fd1c __asm__("d_09a378d8");
extern const char *ptrB0846fd1c __asm__("d_09a378dc");
extern const char strA0846fd1c[] __asm__("d_0951d8dc");
extern const char strB0846fd1c[] __asm__("d_0951d930");

Tab *get0846fd1c() __asm__("FUN_0846fd1c");

Tab *get0846fd1c()
{
    if (flag0846fd1c == 0) {
        ptrA0846fd1c = strA0846fd1c;
        ptrB0846fd1c = strB0846fd1c;
        tab0846fd1c.v0 = 32;
        tab0846fd1c.v1 = 18;
        tab0846fd1c.v2 = 34;
        tab0846fd1c.v3 = 21;
        tab0846fd1c.p = strA0846fd1c;
        tab0846fd1c.q = strB0846fd1c;
        tab0846fd1c.v4 = 19;
        tab0846fd1c.z = 0;
        flag0846fd1c = 1;
    }
    return &tab0846fd1c;
}

extern int flag0847298c __asm__("d_09a378e0");
extern Tab tab0847298c __asm__("d_09cdc840");
extern const char *ptrA0847298c __asm__("d_09a378e4");
extern const char *ptrB0847298c __asm__("d_09a378e8");
extern const char strA0847298c[] __asm__("d_0951db28");
extern const char strB0847298c[] __asm__("d_0951db38");

Tab *get0847298c() __asm__("FUN_0847298c");

Tab *get0847298c()
{
    if (flag0847298c == 0) {
        ptrA0847298c = strA0847298c;
        ptrB0847298c = strB0847298c;
        tab0847298c.v0 = 1;
        tab0847298c.v1 = 1;
        tab0847298c.v2 = 1;
        tab0847298c.v3 = 4;
        tab0847298c.p = strA0847298c;
        tab0847298c.q = strB0847298c;
        tab0847298c.v4 = 2;
        tab0847298c.z = 0;
        flag0847298c = 1;
    }
    return &tab0847298c;
}

extern int flag08478474 __asm__("d_09a378ec");
extern Tab tab08478474 __asm__("d_09cdc890");
extern const char *ptrA08478474 __asm__("d_09a378f0");
extern const char *ptrB08478474 __asm__("d_09a378f4");
extern const char strA08478474[] __asm__("d_0951de1c");
extern const char strB08478474[] __asm__("d_0951de70");

Tab *get08478474() __asm__("FUN_08478474");

Tab *get08478474()
{
    if (flag08478474 == 0) {
        ptrA08478474 = strA08478474;
        ptrB08478474 = strB08478474;
        tab08478474.v0 = 21;
        tab08478474.v1 = 21;
        tab08478474.v2 = 24;
        tab08478474.v3 = 21;
        tab08478474.p = strA08478474;
        tab08478474.q = strB08478474;
        tab08478474.v4 = 1;
        tab08478474.z = 0;
        flag08478474 = 1;
    }
    return &tab08478474;
}

extern int flag0847e314 __asm__("d_09a37904");
extern Tab tab0847e314 __asm__("d_09cdc954");
extern const char *ptrA0847e314 __asm__("d_09a37908");
extern const char *ptrB0847e314 __asm__("d_09a3790c");
extern const char strA0847e314[] __asm__("d_0951e42c");
extern const char strB0847e314[] __asm__("d_0951e4a4");

Tab *get0847e314() __asm__("FUN_0847e314");

Tab *get0847e314()
{
    if (flag0847e314 == 0) {
        ptrA0847e314 = strA0847e314;
        ptrB0847e314 = strB0847e314;
        tab0847e314.v0 = 24;
        tab0847e314.v1 = 5;
        tab0847e314.v2 = 2;
        tab0847e314.v3 = 30;
        tab0847e314.p = strA0847e314;
        tab0847e314.q = strB0847e314;
        tab0847e314.v4 = 9;
        tab0847e314.z = 0;
        flag0847e314 = 1;
    }
    return &tab0847e314;
}

extern int flag084c8c74 __asm__("d_09a37950");
extern Tab tab084c8c74 __asm__("d_09cde988");
extern const char *ptrA084c8c74 __asm__("d_09a37954");
extern const char *ptrB084c8c74 __asm__("d_09a37958");
extern const char strA084c8c74[] __asm__("d_0953c048");
extern const char strB084c8c74[] __asm__("d_0953c2dc");

Tab *get084c8c74() __asm__("FUN_084c8c74");

Tab *get084c8c74()
{
    if (flag084c8c74 == 0) {
        ptrA084c8c74 = strA084c8c74;
        ptrB084c8c74 = strB084c8c74;
        tab084c8c74.v0 = 55;
        tab084c8c74.v1 = 55;
        tab084c8c74.v2 = 1;
        tab084c8c74.v3 = 165;
        tab084c8c74.p = strA084c8c74;
        tab084c8c74.q = strB084c8c74;
        tab084c8c74.v4 = 32;
        tab084c8c74.z = 0;
        flag084c8c74 = 1;
    }
    return &tab084c8c74;
}

extern int flag084cee3c __asm__("d_09a3795c");
extern Tab tab084cee3c __asm__("d_09cdea28");
extern const char *ptrA084cee3c __asm__("d_09a37960");
extern const char *ptrB084cee3c __asm__("d_09a37964");
extern const char strA084cee3c[] __asm__("d_0953c880");
extern const char strB084cee3c[] __asm__("d_0953c928");

Tab *get084cee3c() __asm__("FUN_084cee3c");

Tab *get084cee3c()
{
    if (flag084cee3c == 0) {
        ptrA084cee3c = strA084cee3c;
        ptrB084cee3c = strB084cee3c;
        tab084cee3c.v0 = 11;
        tab084cee3c.v1 = 13;
        tab084cee3c.v2 = 3;
        tab084cee3c.v3 = 42;
        tab084cee3c.p = strA084cee3c;
        tab084cee3c.q = strB084cee3c;
        tab084cee3c.v4 = 14;
        tab084cee3c.z = 0;
        flag084cee3c = 1;
    }
    return &tab084cee3c;
}

extern int flag084d83d4 __asm__("d_09a37968");
extern Tab tab084d83d4 __asm__("d_09cdeaa0");
extern const char *ptrA084d83d4 __asm__("d_09a3796c");
extern const char *ptrB084d83d4 __asm__("d_09a37970");
extern const char strA084d83d4[] __asm__("d_0953cec0");
extern const char strB084d83d4[] __asm__("d_0953d150");

Tab *get084d83d4() __asm__("FUN_084d83d4");

Tab *get084d83d4()
{
    if (flag084d83d4 == 0) {
        ptrA084d83d4 = strA084d83d4;
        ptrB084d83d4 = strB084d83d4;
        tab084d83d4.v0 = 42;
        tab084d83d4.v1 = 51;
        tab084d83d4.v2 = 15;
        tab084d83d4.v3 = 164;
        tab084d83d4.p = strA084d83d4;
        tab084d83d4.q = strB084d83d4;
        tab084d83d4.v4 = 32;
        tab084d83d4.z = 0;
        flag084d83d4 = 1;
    }
    return &tab084d83d4;
}

extern int flag086bfc70 __asm__("d_09a38494");
extern Tab tab086bfc70 __asm__("d_09ce5170");
extern const char *ptrA086bfc70 __asm__("d_09a3849c");
extern const char *ptrP086bfc70 __asm__("d_09a38498");
extern const char strA086bfc70[] __asm__("d_095c69d0");

Tab *get086bfc70() __asm__("FUN_086bfc70");

Tab *get086bfc70()
{
    if (flag086bfc70 == 0) {
        ptrA086bfc70 = strA086bfc70;
        tab086bfc70.v0 = 1;
        tab086bfc70.v1 = 0;
        tab086bfc70.v2 = 0;
        tab086bfc70.v3 = 0;
        tab086bfc70.p = ptrP086bfc70;
        tab086bfc70.q = strA086bfc70;
        tab086bfc70.v4 = 0;
        tab086bfc70.z = 0;
        flag086bfc70 = 1;
    }
    return &tab086bfc70;
}

extern int flag086c33cc __asm__("d_09a384a0");
extern Tab tab086c33cc __asm__("d_09ce51c0");
extern const char *ptrA086c33cc __asm__("d_09a384a4");
extern const char *ptrB086c33cc __asm__("d_09a384a8");
extern const char strA086c33cc[] __asm__("d_095c6d30");
extern const char strB086c33cc[] __asm__("d_095c6db8");

Tab *get086c33cc() __asm__("FUN_086c33cc");

Tab *get086c33cc()
{
    if (flag086c33cc == 0) {
        ptrA086c33cc = strA086c33cc;
        ptrB086c33cc = strB086c33cc;
        tab086c33cc.v0 = 22;
        tab086c33cc.v1 = 12;
        tab086c33cc.v2 = 11;
        tab086c33cc.v3 = 34;
        tab086c33cc.p = strA086c33cc;
        tab086c33cc.q = strB086c33cc;
        tab086c33cc.v4 = 17;
        tab086c33cc.z = 0;
        flag086c33cc = 1;
    }
    return &tab086c33cc;
}

extern int flag08705ae8 __asm__("d_09a395c8");
extern Tab tab08705ae8 __asm__("d_09cf62e0");
extern const char *ptrA08705ae8 __asm__("d_09a395cc");
extern const char *ptrB08705ae8 __asm__("d_09a395d0");
extern const char strA08705ae8[] __asm__("d_095d7438");
extern const char strB08705ae8[] __asm__("d_095d744c");

Tab *get08705ae8() __asm__("FUN_08705ae8");

Tab *get08705ae8()
{
    if (flag08705ae8 == 0) {
        ptrA08705ae8 = strA08705ae8;
        ptrB08705ae8 = strB08705ae8;
        tab08705ae8.v0 = 2;
        tab08705ae8.v1 = 1;
        tab08705ae8.v2 = 0;
        tab08705ae8.v3 = 5;
        tab08705ae8.p = strA08705ae8;
        tab08705ae8.q = strB08705ae8;
        tab08705ae8.v4 = 3;
        tab08705ae8.z = 0;
        flag08705ae8 = 1;
    }
    return &tab08705ae8;
}

extern int flag08706a0c __asm__("d_09a395d4");
extern Tab tab08706a0c __asm__("d_09cf632c");
extern const char *ptrA08706a0c __asm__("d_09a395d8");
extern const char *ptrB08706a0c __asm__("d_09a395dc");
extern const char strA08706a0c[] __asm__("d_095d75b0");
extern const char strB08706a0c[] __asm__("d_095d75c0");

Tab *get08706a0c() __asm__("FUN_08706a0c");

Tab *get08706a0c()
{
    if (flag08706a0c == 0) {
        ptrA08706a0c = strA08706a0c;
        ptrB08706a0c = strB08706a0c;
        tab08706a0c.v0 = 1;
        tab08706a0c.v1 = 1;
        tab08706a0c.v2 = 0;
        tab08706a0c.v3 = 4;
        tab08706a0c.p = strA08706a0c;
        tab08706a0c.q = strB08706a0c;
        tab08706a0c.v4 = 2;
        tab08706a0c.z = 0;
        flag08706a0c = 1;
    }
    return &tab08706a0c;
}

extern int flag087082b4 __asm__("d_09a395e0");
extern Tab tab087082b4 __asm__("d_09cf637c");
extern const char *ptrA087082b4 __asm__("d_09a395e8");
extern const char *ptrP087082b4 __asm__("d_09a395e4");
extern const char strA087082b4[] __asm__("d_095d7794");

Tab *get087082b4() __asm__("FUN_087082b4");

Tab *get087082b4()
{
    if (flag087082b4 == 0) {
        ptrA087082b4 = strA087082b4;
        tab087082b4.v0 = 1;
        tab087082b4.v1 = 0;
        tab087082b4.v2 = 2;
        tab087082b4.v3 = 0;
        tab087082b4.p = ptrP087082b4;
        tab087082b4.q = strA087082b4;
        tab087082b4.v4 = 0;
        tab087082b4.z = 0;
        flag087082b4 = 1;
    }
    return &tab087082b4;
}

extern int flag08712734 __asm__("d_09a395ec");
extern Tab tab08712734 __asm__("d_09cf63cc");
extern const char *ptrA08712734 __asm__("d_09a395f0");
extern const char *ptrB08712734 __asm__("d_09a395f4");
extern const char strA08712734[] __asm__("d_095d7c30");
extern const char strB08712734[] __asm__("d_095d7e74");

Tab *get08712734() __asm__("FUN_08712734");

Tab *get08712734()
{
    if (flag08712734 == 0) {
        ptrA08712734 = strA08712734;
        ptrB08712734 = strB08712734;
        tab08712734.v0 = 91;
        tab08712734.v1 = 42;
        tab08712734.v2 = 59;
        tab08712734.v3 = 145;
        tab08712734.p = strA08712734;
        tab08712734.q = strB08712734;
        tab08712734.v4 = 65;
        tab08712734.z = 0;
        flag08712734 = 1;
    }
    return &tab08712734;
}

extern int flag087199dc __asm__("d_09a395f8");
extern Tab tab087199dc __asm__("d_09cf6418");
extern const char *ptrA087199dc __asm__("d_09a395fc");
extern const char *ptrB087199dc __asm__("d_09a39600");
extern const char strA087199dc[] __asm__("d_095d8248");
extern const char strB087199dc[] __asm__("d_095d8358");

Tab *get087199dc() __asm__("FUN_087199dc");

Tab *get087199dc()
{
    if (flag087199dc == 0) {
        ptrA087199dc = strA087199dc;
        ptrB087199dc = strB087199dc;
        tab087199dc.v0 = 17;
        tab087199dc.v1 = 14;
        tab087199dc.v2 = 1;
        tab087199dc.v3 = 68;
        tab087199dc.p = strA087199dc;
        tab087199dc.q = strB087199dc;
        tab087199dc.v4 = 10;
        tab087199dc.z = 0;
        flag087199dc = 1;
    }
    return &tab087199dc;
}

extern int flag0871b974 __asm__("d_09a39604");
extern Tab tab0871b974 __asm__("d_09cf6464");
extern const char *ptrA0871b974 __asm__("d_09a39608");
extern const char *ptrB0871b974 __asm__("d_09a3960c");
extern const char strA0871b974[] __asm__("d_095d85c4");
extern const char strB0871b974[] __asm__("d_095d85c8");

Tab *get0871b974() __asm__("FUN_0871b974");

Tab *get0871b974()
{
    if (flag0871b974 == 0) {
        ptrA0871b974 = strA0871b974;
        ptrB0871b974 = strB0871b974;
        tab0871b974.v0 = 2;
        tab0871b974.v1 = 1;
        tab0871b974.v2 = 12;
        tab0871b974.v3 = 1;
        tab0871b974.p = strA0871b974;
        tab0871b974.q = strB0871b974;
        tab0871b974.v4 = 1;
        tab0871b974.z = 0;
        flag0871b974 = 1;
    }
    return &tab0871b974;
}

extern int flag0871df44 __asm__("d_09a39610");
extern Tab tab0871df44 __asm__("d_09cf64b0");
extern const char *ptrA0871df44 __asm__("d_09a39614");
extern const char *ptrB0871df44 __asm__("d_09a39618");
extern const char strA0871df44[] __asm__("d_095d87cc");
extern const char strB0871df44[] __asm__("d_095d87dc");

Tab *get0871df44() __asm__("FUN_0871df44");

Tab *get0871df44()
{
    if (flag0871df44 == 0) {
        ptrA0871df44 = strA0871df44;
        ptrB0871df44 = strB0871df44;
        tab0871df44.v0 = 1;
        tab0871df44.v1 = 1;
        tab0871df44.v2 = 13;
        tab0871df44.v3 = 4;
        tab0871df44.p = strA0871df44;
        tab0871df44.q = strB0871df44;
        tab0871df44.v4 = 2;
        tab0871df44.z = 0;
        flag0871df44 = 1;
    }
    return &tab0871df44;
}

extern int flag087211b8 __asm__("d_09a3961c");
extern Tab tab087211b8 __asm__("d_09cf6500");
extern const char *ptrA087211b8 __asm__("d_09a39620");
extern const char *ptrB087211b8 __asm__("d_09a39624");
extern const char strA087211b8[] __asm__("d_095d8ac8");
extern const char strB087211b8[] __asm__("d_095d8b60");

Tab *get087211b8() __asm__("FUN_087211b8");

Tab *get087211b8()
{
    if (flag087211b8 == 0) {
        ptrA087211b8 = strA087211b8;
        ptrB087211b8 = strB087211b8;
        tab087211b8.v0 = 16;
        tab087211b8.v1 = 12;
        tab087211b8.v2 = 1;
        tab087211b8.v3 = 38;
        tab087211b8.p = strA087211b8;
        tab087211b8.q = strB087211b8;
        tab087211b8.v4 = 23;
        tab087211b8.z = 0;
        flag087211b8 = 1;
    }
    return &tab087211b8;
}

extern int flag08726b5c __asm__("d_09a39634");
extern Tab tab08726b5c __asm__("d_09cf65a0");
extern const char *ptrA08726b5c __asm__("d_09a39638");
extern const char *ptrB08726b5c __asm__("d_09a3963c");
extern const char strA08726b5c[] __asm__("d_095d912c");
extern const char strB08726b5c[] __asm__("d_095d9188");

Tab *get08726b5c() __asm__("FUN_08726b5c");

Tab *get08726b5c()
{
    if (flag08726b5c == 0) {
        ptrA08726b5c = strA08726b5c;
        ptrB08726b5c = strB08726b5c;
        tab08726b5c.v0 = 2;
        tab08726b5c.v1 = 4;
        tab08726b5c.v2 = 6;
        tab08726b5c.v3 = 23;
        tab08726b5c.p = strA08726b5c;
        tab08726b5c.q = strB08726b5c;
        tab08726b5c.v4 = 13;
        tab08726b5c.z = 0;
        flag08726b5c = 1;
    }
    return &tab08726b5c;
}

extern int flag0872c36c __asm__("d_09a39640");
extern Tab tab0872c36c __asm__("d_09cf65f0");
extern const char *ptrA0872c36c __asm__("d_09a39644");
extern const char *ptrB0872c36c __asm__("d_09a39648");
extern const char strA0872c36c[] __asm__("d_095d95c0");
extern const char strB0872c36c[] __asm__("d_095d9698");

Tab *get0872c36c() __asm__("FUN_0872c36c");

Tab *get0872c36c()
{
    if (flag0872c36c == 0) {
        ptrA0872c36c = strA0872c36c;
        ptrB0872c36c = strB0872c36c;
        tab0872c36c.v0 = 32;
        tab0872c36c.v1 = 19;
        tab0872c36c.v2 = 13;
        tab0872c36c.v3 = 54;
        tab0872c36c.p = strA0872c36c;
        tab0872c36c.q = strB0872c36c;
        tab0872c36c.v4 = 28;
        tab0872c36c.z = 0;
        flag0872c36c = 1;
    }
    return &tab0872c36c;
}

extern int flag08732160 __asm__("d_09a3964c");
extern Tab tab08732160 __asm__("d_09cf6664");
extern const char *ptrA08732160 __asm__("d_09a39650");
extern const char *ptrB08732160 __asm__("d_09a39654");
extern const char strA08732160[] __asm__("d_095d9b70");
extern const char strB08732160[] __asm__("d_095d9c24");

Tab *get08732160() __asm__("FUN_08732160");

Tab *get08732160()
{
    if (flag08732160 == 0) {
        ptrA08732160 = strA08732160;
        ptrB08732160 = strB08732160;
        tab08732160.v0 = 26;
        tab08732160.v1 = 20;
        tab08732160.v2 = 21;
        tab08732160.v3 = 45;
        tab08732160.p = strA08732160;
        tab08732160.q = strB08732160;
        tab08732160.v4 = 10;
        tab08732160.z = 0;
        flag08732160 = 1;
    }
    return &tab08732160;
}

extern int flag08737f30 __asm__("d_09a39658");
extern Tab tab08737f30 __asm__("d_09cf66b0");
extern const char *ptrA08737f30 __asm__("d_09a3965c");
extern const char *ptrB08737f30 __asm__("d_09a39660");
extern const char strA08737f30[] __asm__("d_095d9ecc");
extern const char strB08737f30[] __asm__("d_095d9ef4");

Tab *get08737f30() __asm__("FUN_08737f30");

Tab *get08737f30()
{
    if (flag08737f30 == 0) {
        ptrA08737f30 = strA08737f30;
        ptrB08737f30 = strB08737f30;
        tab08737f30.v0 = 7;
        tab08737f30.v1 = 7;
        tab08737f30.v2 = 14;
        tab08737f30.v3 = 10;
        tab08737f30.p = strA08737f30;
        tab08737f30.q = strB08737f30;
        tab08737f30.v4 = 2;
        tab08737f30.z = 0;
        flag08737f30 = 1;
    }
    return &tab08737f30;
}

extern int flag088d2c3c __asm__("d_09a502a4");
extern Tab tab088d2c3c __asm__("d_09d0183c");
extern const char *ptrA088d2c3c __asm__("d_09a502ac");
extern const char *ptrP088d2c3c __asm__("d_09a502a8");
extern const char strA088d2c3c[] __asm__("d_096a5568");

Tab *get088d2c3c() __asm__("FUN_088d2c3c");

Tab *get088d2c3c()
{
    if (flag088d2c3c == 0) {
        ptrA088d2c3c = strA088d2c3c;
        tab088d2c3c.v0 = 2;
        tab088d2c3c.v1 = 0;
        tab088d2c3c.v2 = 0;
        tab088d2c3c.v3 = 0;
        tab088d2c3c.p = ptrP088d2c3c;
        tab088d2c3c.q = strA088d2c3c;
        tab088d2c3c.v4 = 0;
        tab088d2c3c.z = 0;
        flag088d2c3c = 1;
    }
    return &tab088d2c3c;
}

extern int flag088d3da0 __asm__("d_09a502b0");
extern Tab tab088d3da0 __asm__("d_09d0188c");
extern const char *ptrA088d3da0 __asm__("d_09a502b4");
extern const char *ptrB088d3da0 __asm__("d_09a502b8");
extern const char strA088d3da0[] __asm__("d_096a5750");
extern const char strB088d3da0[] __asm__("d_096a5754");

Tab *get088d3da0() __asm__("FUN_088d3da0");

Tab *get088d3da0()
{
    if (flag088d3da0 == 0) {
        ptrA088d3da0 = strA088d3da0;
        ptrB088d3da0 = strB088d3da0;
        tab088d3da0.v0 = 1;
        tab088d3da0.v1 = 1;
        tab088d3da0.v2 = 0;
        tab088d3da0.v3 = 1;
        tab088d3da0.p = strA088d3da0;
        tab088d3da0.q = strB088d3da0;
        tab088d3da0.v4 = 0;
        tab088d3da0.z = 0;
        flag088d3da0 = 1;
    }
    return &tab088d3da0;
}

extern int flag0895da04 __asm__("d_09a50434");
extern Tab tab0895da04 __asm__("d_09d0524c");
extern const char *ptrA0895da04 __asm__("d_09a50438");
extern const char *ptrB0895da04 __asm__("d_09a5043c");
extern const char strA0895da04[] __asm__("d_096eaa78");
extern const char strB0895da04[] __asm__("d_096eaac0");

Tab *get0895da04() __asm__("FUN_0895da04");

Tab *get0895da04()
{
    if (flag0895da04 == 0) {
        ptrA0895da04 = strA0895da04;
        ptrB0895da04 = strB0895da04;
        tab0895da04.v0 = 4;
        tab0895da04.v1 = 5;
        tab0895da04.v2 = 1;
        tab0895da04.v3 = 18;
        tab0895da04.p = strA0895da04;
        tab0895da04.q = strB0895da04;
        tab0895da04.v4 = 9;
        tab0895da04.z = 0;
        flag0895da04 = 1;
    }
    return &tab0895da04;
}

extern int flag089c8320 __asm__("d_09a504c4");
extern Tab tab089c8320 __asm__("d_09d08c88");
extern const char *ptrP089c8320 __asm__("d_09a504c8");
extern const char *ptrQ089c8320 __asm__("d_09a504cc");

Tab *get089c8320() __asm__("FUN_089c8320");

Tab *get089c8320()
{
    if (flag089c8320 == 0) {
        tab089c8320.v0 = 0;
        tab089c8320.v1 = 0;
        tab089c8320.v2 = 0;
        tab089c8320.v3 = 0;
        tab089c8320.p = ptrP089c8320;
        tab089c8320.q = ptrQ089c8320;
        tab089c8320.v4 = 0;
        tab089c8320.z = 0;
        flag089c8320 = 1;
    }
    return &tab089c8320;
}

extern int flag089c9868 __asm__("d_09a504d0");
extern Tab tab089c9868 __asm__("d_09d08ce4");
extern const char *ptrA089c9868 __asm__("d_09a504d4");
extern const char *ptrB089c9868 __asm__("d_09a504d8");
extern const char strA089c9868[] __asm__("d_0971da70");
extern const char strB089c9868[] __asm__("d_0971da74");

Tab *get089c9868() __asm__("FUN_089c9868");

Tab *get089c9868()
{
    if (flag089c9868 == 0) {
        ptrA089c9868 = strA089c9868;
        ptrB089c9868 = strB089c9868;
        tab089c9868.v0 = 1;
        tab089c9868.v1 = 1;
        tab089c9868.v2 = 1;
        tab089c9868.v3 = 1;
        tab089c9868.p = strA089c9868;
        tab089c9868.q = strB089c9868;
        tab089c9868.v4 = 1;
        tab089c9868.z = 0;
        flag089c9868 = 1;
    }
    return &tab089c9868;
}

extern int flag089ee664 __asm__("d_09a504e0");
extern Tab tab089ee664 __asm__("d_09d08eb4");
extern const char *ptrA089ee664 __asm__("d_09a504e4");
extern const char *ptrB089ee664 __asm__("d_09a504e8");
extern const char strA089ee664[] __asm__("d_09727e74");
extern const char strB089ee664[] __asm__("d_09727e90");

Tab *get089ee664() __asm__("FUN_089ee664");

Tab *get089ee664()
{
    if (flag089ee664 == 0) {
        ptrA089ee664 = strA089ee664;
        ptrB089ee664 = strB089ee664;
        tab089ee664.v0 = 3;
        tab089ee664.v1 = 3;
        tab089ee664.v2 = 1;
        tab089ee664.v3 = 7;
        tab089ee664.p = strA089ee664;
        tab089ee664.q = strB089ee664;
        tab089ee664.v4 = 4;
        tab089ee664.z = 0;
        flag089ee664 = 1;
    }
    return &tab089ee664;
}

extern int flag08d22f04 __asm__("d_09a5af94");
extern Tab tab08d22f04 __asm__("d_09d0d054");
extern const char *ptrA08d22f04 __asm__("d_09a5af98");
extern const char *ptrB08d22f04 __asm__("d_09a5af9c");
extern const char strA08d22f04[] __asm__("d_09832ae4");
extern const char strB08d22f04[] __asm__("d_09832ae8");

Tab *get08d22f04() __asm__("FUN_08d22f04");

Tab *get08d22f04()
{
    if (flag08d22f04 == 0) {
        ptrA08d22f04 = strA08d22f04;
        ptrB08d22f04 = strB08d22f04;
        tab08d22f04.v0 = 6;
        tab08d22f04.v1 = 1;
        tab08d22f04.v2 = 0;
        tab08d22f04.v3 = 1;
        tab08d22f04.p = strA08d22f04;
        tab08d22f04.q = strB08d22f04;
        tab08d22f04.v4 = 0;
        tab08d22f04.z = 0;
        flag08d22f04 = 1;
    }
    return &tab08d22f04;
}

extern int flag08d2499c __asm__("d_09a5afa0");
extern Tab tab08d2499c __asm__("d_09d0d0a4");
extern const char *ptrA08d2499c __asm__("d_09a5afa4");
extern const char *ptrB08d2499c __asm__("d_09a5afa8");
extern const char strA08d2499c[] __asm__("d_09832ccc");
extern const char strB08d2499c[] __asm__("d_09832cd0");

Tab *get08d2499c() __asm__("FUN_08d2499c");

Tab *get08d2499c()
{
    if (flag08d2499c == 0) {
        ptrA08d2499c = strA08d2499c;
        ptrB08d2499c = strB08d2499c;
        tab08d2499c.v0 = 16;
        tab08d2499c.v1 = 1;
        tab08d2499c.v2 = 3;
        tab08d2499c.v3 = 1;
        tab08d2499c.p = strA08d2499c;
        tab08d2499c.q = strB08d2499c;
        tab08d2499c.v4 = 0;
        tab08d2499c.z = 0;
        flag08d2499c = 1;
    }
    return &tab08d2499c;
}

extern int flag08d25e74 __asm__("d_09a5afac");
extern Tab tab08d25e74 __asm__("d_09d0d0f0");
extern const char *ptrA08d25e74 __asm__("d_09a5afb0");
extern const char *ptrB08d25e74 __asm__("d_09a5afb4");
extern const char strA08d25e74[] __asm__("d_09832e54");
extern const char strB08d25e74[] __asm__("d_09832e58");

Tab *get08d25e74() __asm__("FUN_08d25e74");

Tab *get08d25e74()
{
    if (flag08d25e74 == 0) {
        ptrA08d25e74 = strA08d25e74;
        ptrB08d25e74 = strB08d25e74;
        tab08d25e74.v0 = 12;
        tab08d25e74.v1 = 1;
        tab08d25e74.v2 = 2;
        tab08d25e74.v3 = 1;
        tab08d25e74.p = strA08d25e74;
        tab08d25e74.q = strB08d25e74;
        tab08d25e74.v4 = 0;
        tab08d25e74.z = 0;
        flag08d25e74 = 1;
    }
    return &tab08d25e74;
}

extern int flag08d27020 __asm__("d_09a5afb8");
extern Tab tab08d27020 __asm__("d_09d0d13c");
extern const char *ptrA08d27020 __asm__("d_09a5afbc");
extern const char *ptrB08d27020 __asm__("d_09a5afc0");
extern const char strA08d27020[] __asm__("d_09832fbc");
extern const char strB08d27020[] __asm__("d_09832fd8");

Tab *get08d27020() __asm__("FUN_08d27020");

Tab *get08d27020()
{
    if (flag08d27020 == 0) {
        ptrA08d27020 = strA08d27020;
        ptrB08d27020 = strB08d27020;
        tab08d27020.v0 = 13;
        tab08d27020.v1 = 4;
        tab08d27020.v2 = 3;
        tab08d27020.v3 = 7;
        tab08d27020.p = strA08d27020;
        tab08d27020.q = strB08d27020;
        tab08d27020.v4 = 4;
        tab08d27020.z = 0;
        flag08d27020 = 1;
    }
    return &tab08d27020;
}

extern int flag08d2c014 __asm__("d_09a5afc4");
extern Tab tab08d2c014 __asm__("d_09d0d18c");
extern const char *ptrA08d2c014 __asm__("d_09a5afc8");
extern const char *ptrB08d2c014 __asm__("d_09a5afcc");
extern const char strA08d2c014[] __asm__("d_0983331c");
extern const char strB08d2c014[] __asm__("d_09833350");

Tab *get08d2c014() __asm__("FUN_08d2c014");

Tab *get08d2c014()
{
    if (flag08d2c014 == 0) {
        ptrA08d2c014 = strA08d2c014;
        ptrB08d2c014 = strB08d2c014;
        tab08d2c014.v0 = 74;
        tab08d2c014.v1 = 13;
        tab08d2c014.v2 = 14;
        tab08d2c014.v3 = 13;
        tab08d2c014.p = strA08d2c014;
        tab08d2c014.q = strB08d2c014;
        tab08d2c014.v4 = 8;
        tab08d2c014.z = 0;
        flag08d2c014 = 1;
    }
    return &tab08d2c014;
}

extern int flag08d5f258 __asm__("d_09a5b028");
extern Tab tab08d5f258 __asm__("d_09d0f480");
extern const char *ptrA08d5f258 __asm__("d_09a5b02c");
extern const char *ptrB08d5f258 __asm__("d_09a5b030");
extern const char strA08d5f258[] __asm__("d_0983bbf0");
extern const char strB08d5f258[] __asm__("d_0983bbf8");

Tab *get08d5f258() __asm__("FUN_08d5f258");

Tab *get08d5f258()
{
    if (flag08d5f258 == 0) {
        ptrA08d5f258 = strA08d5f258;
        ptrB08d5f258 = strB08d5f258;
        tab08d5f258.v0 = 6;
        tab08d5f258.v1 = 2;
        tab08d5f258.v2 = 8;
        tab08d5f258.v3 = 2;
        tab08d5f258.p = strA08d5f258;
        tab08d5f258.q = strB08d5f258;
        tab08d5f258.v4 = 2;
        tab08d5f258.z = 0;
        flag08d5f258 = 1;
    }
    return &tab08d5f258;
}

extern int flag08da49c0 __asm__("d_09a5b038");
extern Tab tab08da49c0 __asm__("d_09d0f910");
extern const char *ptrA08da49c0 __asm__("d_09a5b03c");
extern const char *ptrB08da49c0 __asm__("d_09a5b040");
extern const char strA08da49c0[] __asm__("d_0984d7d8");
extern const char strB08da49c0[] __asm__("d_0984d7e0");

Tab *get08da49c0() __asm__("FUN_08da49c0");

Tab *get08da49c0()
{
    if (flag08da49c0 == 0) {
        ptrA08da49c0 = strA08da49c0;
        ptrB08da49c0 = strB08da49c0;
        tab08da49c0.v0 = 3;
        tab08da49c0.v1 = 2;
        tab08da49c0.v2 = 6;
        tab08da49c0.v3 = 2;
        tab08da49c0.p = strA08da49c0;
        tab08da49c0.q = strB08da49c0;
        tab08da49c0.v4 = 2;
        tab08da49c0.z = 0;
        flag08da49c0 = 1;
    }
    return &tab08da49c0;
}

extern int flag08dcb22c __asm__("d_09a5b05c");
extern Tab tab08dcb22c __asm__("d_09d0fa80");
extern const char *ptrA08dcb22c __asm__("d_09a5b060");
extern const char *ptrB08dcb22c __asm__("d_09a5b064");
extern const char strA08dcb22c[] __asm__("d_09851974");
extern const char strB08dcb22c[] __asm__("d_098519a0");

Tab *get08dcb22c() __asm__("FUN_08dcb22c");

Tab *get08dcb22c()
{
    if (flag08dcb22c == 0) {
        ptrA08dcb22c = strA08dcb22c;
        ptrB08dcb22c = strB08dcb22c;
        tab08dcb22c.v0 = 67;
        tab08dcb22c.v1 = 5;
        tab08dcb22c.v2 = 36;
        tab08dcb22c.v3 = 11;
        tab08dcb22c.p = strA08dcb22c;
        tab08dcb22c.q = strB08dcb22c;
        tab08dcb22c.v4 = 7;
        tab08dcb22c.z = 0;
        flag08dcb22c = 1;
    }
    return &tab08dcb22c;
}

extern int flag08dcc960 __asm__("d_09a5b068");
extern Tab tab08dcc960 __asm__("d_09d0faac");
extern const char *ptrA08dcc960 __asm__("d_09a5b06c");
extern const char *ptrB08dcc960 __asm__("d_09a5b070");
extern const char strA08dcc960[] __asm__("d_09851b6c");
extern const char strB08dcc960[] __asm__("d_09851bfc");

Tab *get08dcc960() __asm__("FUN_08dcc960");

Tab *get08dcc960()
{
    if (flag08dcc960 == 0) {
        ptrA08dcc960 = strA08dcc960;
        ptrB08dcc960 = strB08dcc960;
        tab08dcc960.v0 = 20;
        tab08dcc960.v1 = 7;
        tab08dcc960.v2 = 5;
        tab08dcc960.v3 = 36;
        tab08dcc960.p = strA08dcc960;
        tab08dcc960.q = strB08dcc960;
        tab08dcc960.v4 = 15;
        tab08dcc960.z = 0;
        flag08dcc960 = 1;
    }
    return &tab08dcc960;
}

extern int flag08dd0040 __asm__("d_09a5b074");
extern Tab tab08dd0040 __asm__("d_09d0fb04");
extern const char *ptrA08dd0040 __asm__("d_09a5b078");
extern const char *ptrB08dd0040 __asm__("d_09a5b07c");
extern const char strA08dd0040[] __asm__("d_09851ef0");
extern const char strB08dd0040[] __asm__("d_09851f74");

Tab *get08dd0040() __asm__("FUN_08dd0040");

Tab *get08dd0040()
{
    if (flag08dd0040 == 0) {
        ptrA08dd0040 = strA08dd0040;
        ptrB08dd0040 = strB08dd0040;
        tab08dd0040.v0 = 27;
        tab08dd0040.v1 = 12;
        tab08dd0040.v2 = 6;
        tab08dd0040.v3 = 33;
        tab08dd0040.p = strA08dd0040;
        tab08dd0040.q = strB08dd0040;
        tab08dd0040.v4 = 17;
        tab08dd0040.z = 0;
        flag08dd0040 = 1;
    }
    return &tab08dd0040;
}

extern int flag08dd2b44 __asm__("d_09a5b080");
extern Tab tab08dd2b44 __asm__("d_09d0fb50");
extern const char *ptrA08dd2b44 __asm__("d_09a5b084");
extern const char *ptrB08dd2b44 __asm__("d_09a5b088");
extern const char strA08dd2b44[] __asm__("d_09852214");
extern const char strB08dd2b44[] __asm__("d_09852244");

Tab *get08dd2b44() __asm__("FUN_08dd2b44");

Tab *get08dd2b44()
{
    if (flag08dd2b44 == 0) {
        ptrA08dd2b44 = strA08dd2b44;
        ptrB08dd2b44 = strB08dd2b44;
        tab08dd2b44.v0 = 12;
        tab08dd2b44.v1 = 3;
        tab08dd2b44.v2 = 10;
        tab08dd2b44.v3 = 12;
        tab08dd2b44.p = strA08dd2b44;
        tab08dd2b44.q = strB08dd2b44;
        tab08dd2b44.v4 = 8;
        tab08dd2b44.z = 0;
        flag08dd2b44 = 1;
    }
    return &tab08dd2b44;
}

extern int flag08dd3c80 __asm__("d_09a5b08c");
extern Tab tab08dd3c80 __asm__("d_09d0fb80");
extern const char *ptrP08dd3c80 __asm__("d_09a5b090");
extern const char *ptrQ08dd3c80 __asm__("d_09a5b094");

Tab *get08dd3c80() __asm__("FUN_08dd3c80");

Tab *get08dd3c80()
{
    if (flag08dd3c80 == 0) {
        tab08dd3c80.v0 = 0;
        tab08dd3c80.v1 = 0;
        tab08dd3c80.v2 = 1;
        tab08dd3c80.v3 = 0;
        tab08dd3c80.p = ptrP08dd3c80;
        tab08dd3c80.q = ptrQ08dd3c80;
        tab08dd3c80.v4 = 0;
        tab08dd3c80.z = 0;
        flag08dd3c80 = 1;
    }
    return &tab08dd3c80;
}

extern int flag08de7dfc __asm__("d_09a5b120");
extern Tab tab08de7dfc __asm__("d_09d1003c");
extern const char *ptrA08de7dfc __asm__("d_09a5b124");
extern const char *ptrB08de7dfc __asm__("d_09a5b128");
extern const char strA08de7dfc[] __asm__("d_09858e70");
extern const char strB08de7dfc[] __asm__("d_09858eb4");

Tab *get08de7dfc() __asm__("FUN_08de7dfc");

Tab *get08de7dfc()
{
    if (flag08de7dfc == 0) {
        ptrA08de7dfc = strA08de7dfc;
        ptrB08de7dfc = strB08de7dfc;
        tab08de7dfc.v0 = 4;
        tab08de7dfc.v1 = 4;
        tab08de7dfc.v2 = 2;
        tab08de7dfc.v3 = 17;
        tab08de7dfc.p = strA08de7dfc;
        tab08de7dfc.q = strB08de7dfc;
        tab08de7dfc.v4 = 8;
        tab08de7dfc.z = 0;
        flag08de7dfc = 1;
    }
    return &tab08de7dfc;
}

extern int flag08dea340 __asm__("d_09a5b12c");
extern Tab tab08dea340 __asm__("d_09d1008c");
extern const char *ptrA08dea340 __asm__("d_09a5b130");
extern const char *ptrB08dea340 __asm__("d_09a5b134");
extern const char strA08dea340[] __asm__("d_09859128");
extern const char strB08dea340[] __asm__("d_09859144");

Tab *get08dea340() __asm__("FUN_08dea340");

Tab *get08dea340()
{
    if (flag08dea340 == 0) {
        ptrA08dea340 = strA08dea340;
        ptrB08dea340 = strB08dea340;
        tab08dea340.v0 = 3;
        tab08dea340.v1 = 1;
        tab08dea340.v2 = 5;
        tab08dea340.v3 = 7;
        tab08dea340.p = strA08dea340;
        tab08dea340.q = strB08dea340;
        tab08dea340.v4 = 5;
        tab08dea340.z = 0;
        flag08dea340 = 1;
    }
    return &tab08dea340;
}

extern int flag08dec944 __asm__("d_09a5b138");
extern Tab tab08dec944 __asm__("d_09d100dc");
extern const char *ptrA08dec944 __asm__("d_09a5b13c");
extern const char *ptrB08dec944 __asm__("d_09a5b140");
extern const char strA08dec944[] __asm__("d_0985935c");
extern const char strB08dec944[] __asm__("d_09859360");

Tab *get08dec944() __asm__("FUN_08dec944");

Tab *get08dec944()
{
    if (flag08dec944 == 0) {
        ptrA08dec944 = strA08dec944;
        ptrB08dec944 = strB08dec944;
        tab08dec944.v0 = 5;
        tab08dec944.v1 = 1;
        tab08dec944.v2 = 10;
        tab08dec944.v3 = 1;
        tab08dec944.p = strA08dec944;
        tab08dec944.q = strB08dec944;
        tab08dec944.v4 = 1;
        tab08dec944.z = 0;
        flag08dec944 = 1;
    }
    return &tab08dec944;
}

extern int flag08deed68 __asm__("d_09a5b144");
extern Tab tab08deed68 __asm__("d_09d10150");
extern const char *ptrA08deed68 __asm__("d_09a5b148");
extern const char *ptrB08deed68 __asm__("d_09a5b14c");
extern const char strA08deed68[] __asm__("d_09859654");
extern const char strB08deed68[] __asm__("d_09859658");

Tab *get08deed68() __asm__("FUN_08deed68");

Tab *get08deed68()
{
    if (flag08deed68 == 0) {
        ptrA08deed68 = strA08deed68;
        ptrB08deed68 = strB08deed68;
        tab08deed68.v0 = 1;
        tab08deed68.v1 = 1;
        tab08deed68.v2 = 0;
        tab08deed68.v3 = 1;
        tab08deed68.p = strA08deed68;
        tab08deed68.q = strB08deed68;
        tab08deed68.v4 = 1;
        tab08deed68.z = 0;
        flag08deed68 = 1;
    }
    return &tab08deed68;
}

extern int flag08e45288 __asm__("d_09a5b154");
extern Tab tab08e45288 __asm__("d_09d111d8");
extern const char *ptrA08e45288 __asm__("d_09a5b15c");
extern const char *ptrP08e45288 __asm__("d_09a5b158");
extern const char strA08e45288[] __asm__("d_0986bcd0");

Tab *get08e45288() __asm__("FUN_08e45288");

Tab *get08e45288()
{
    if (flag08e45288 == 0) {
        ptrA08e45288 = strA08e45288;
        tab08e45288.v0 = 3;
        tab08e45288.v1 = 0;
        tab08e45288.v2 = 1;
        tab08e45288.v3 = 0;
        tab08e45288.p = ptrP08e45288;
        tab08e45288.q = strA08e45288;
        tab08e45288.v4 = 0;
        tab08e45288.z = 0;
        flag08e45288 = 1;
    }
    return &tab08e45288;
}

extern int flag08e4a768 __asm__("d_09a5b1c8");
extern Tab tab08e4a768 __asm__("d_09d11288");
extern const char *ptrA08e4a768 __asm__("d_09a5b1d0");
extern const char *ptrP08e4a768 __asm__("d_09a5b1cc");
extern const char strA08e4a768[] __asm__("d_0986c794");

Tab *get08e4a768() __asm__("FUN_08e4a768");

Tab *get08e4a768()
{
    if (flag08e4a768 == 0) {
        ptrA08e4a768 = strA08e4a768;
        tab08e4a768.v0 = 5;
        tab08e4a768.v1 = 0;
        tab08e4a768.v2 = 6;
        tab08e4a768.v3 = 0;
        tab08e4a768.p = ptrP08e4a768;
        tab08e4a768.q = strA08e4a768;
        tab08e4a768.v4 = 0;
        tab08e4a768.z = 0;
        flag08e4a768 = 1;
    }
    return &tab08e4a768;
}

extern int flag08e4bd00 __asm__("d_09a5b1d4");
extern Tab tab08e4bd00 __asm__("d_09d112b8");
extern const char *ptrA08e4bd00 __asm__("d_09a5b1d8");
extern const char *ptrB08e4bd00 __asm__("d_09a5b1dc");
extern const char strA08e4bd00[] __asm__("d_0986c8c8");
extern const char strB08e4bd00[] __asm__("d_0986c8e8");

Tab *get08e4bd00() __asm__("FUN_08e4bd00");

Tab *get08e4bd00()
{
    if (flag08e4bd00 == 0) {
        ptrA08e4bd00 = strA08e4bd00;
        ptrB08e4bd00 = strB08e4bd00;
        tab08e4bd00.v0 = 5;
        tab08e4bd00.v1 = 5;
        tab08e4bd00.v2 = 3;
        tab08e4bd00.v3 = 8;
        tab08e4bd00.p = strA08e4bd00;
        tab08e4bd00.q = strB08e4bd00;
        tab08e4bd00.v4 = 4;
        tab08e4bd00.z = 0;
        flag08e4bd00 = 1;
    }
    return &tab08e4bd00;
}

extern int flag08e4d708 __asm__("d_09a5b1e0");
extern Tab tab08e4d708 __asm__("d_09d11308");
extern const char *ptrA08e4d708 __asm__("d_09a5b1e4");
extern const char *ptrB08e4d708 __asm__("d_09a5b1e8");
extern const char strA08e4d708[] __asm__("d_0986cad0");
extern const char strB08e4d708[] __asm__("d_0986cad4");

Tab *get08e4d708() __asm__("FUN_08e4d708");

Tab *get08e4d708()
{
    if (flag08e4d708 == 0) {
        ptrA08e4d708 = strA08e4d708;
        ptrB08e4d708 = strB08e4d708;
        tab08e4d708.v0 = 5;
        tab08e4d708.v1 = 1;
        tab08e4d708.v2 = 2;
        tab08e4d708.v3 = 1;
        tab08e4d708.p = strA08e4d708;
        tab08e4d708.q = strB08e4d708;
        tab08e4d708.v4 = 0;
        tab08e4d708.z = 0;
        flag08e4d708 = 1;
    }
    return &tab08e4d708;
}

extern int flag08f5a670 __asm__("d_09a5c47c");
extern Tab tab08f5a670 __asm__("d_09d76908");
extern const char *ptrA08f5a670 __asm__("d_09a5c480");
extern const char *ptrB08f5a670 __asm__("d_09a5c484");
extern const char strA08f5a670[] __asm__("d_0992ffb8");
extern const char strB08f5a670[] __asm__("d_09930008");

Tab *get08f5a670() __asm__("FUN_08f5a670");

Tab *get08f5a670()
{
    if (flag08f5a670 == 0) {
        ptrA08f5a670 = strA08f5a670;
        ptrB08f5a670 = strB08f5a670;
        tab08f5a670.v0 = 15;
        tab08f5a670.v1 = 10;
        tab08f5a670.v2 = 1;
        tab08f5a670.v3 = 20;
        tab08f5a670.p = strA08f5a670;
        tab08f5a670.q = strB08f5a670;
        tab08f5a670.v4 = 5;
        tab08f5a670.z = 0;
        flag08f5a670 = 1;
    }
    return &tab08f5a670;
}

extern int flag08f5fa58 __asm__("d_09a5c488");
extern Tab tab08f5fa58 __asm__("d_09d76938");
extern const char *ptrA08f5fa58 __asm__("d_09a5c48c");
extern const char *ptrB08f5fa58 __asm__("d_09a5c490");
extern const char strA08f5fa58[] __asm__("d_099305e8");
extern const char strB08f5fa58[] __asm__("d_09930628");

Tab *get08f5fa58() __asm__("FUN_08f5fa58");

Tab *get08f5fa58()
{
    if (flag08f5fa58 == 0) {
        ptrA08f5fa58 = strA08f5fa58;
        ptrB08f5fa58 = strB08f5fa58;
        tab08f5fa58.v0 = 20;
        tab08f5fa58.v1 = 4;
        tab08f5fa58.v2 = 1;
        tab08f5fa58.v3 = 16;
        tab08f5fa58.p = strA08f5fa58;
        tab08f5fa58.q = strB08f5fa58;
        tab08f5fa58.v4 = 5;
        tab08f5fa58.z = 0;
        flag08f5fa58 = 1;
    }
    return &tab08f5fa58;
}

extern int flag08f6a7fc __asm__("d_09a5c4a0");
extern Tab tab08f6a7fc __asm__("d_09d769cc");
extern const char *ptrA08f6a7fc __asm__("d_09a5c4a4");
extern const char *ptrB08f6a7fc __asm__("d_09a5c4a8");
extern const char strA08f6a7fc[] __asm__("d_09930fa0");
extern const char strB08f6a7fc[] __asm__("d_09930fec");

Tab *get08f6a7fc() __asm__("FUN_08f6a7fc");

Tab *get08f6a7fc()
{
    if (flag08f6a7fc == 0) {
        ptrA08f6a7fc = strA08f6a7fc;
        ptrB08f6a7fc = strB08f6a7fc;
        tab08f6a7fc.v0 = 41;
        tab08f6a7fc.v1 = 15;
        tab08f6a7fc.v2 = 2;
        tab08f6a7fc.v3 = 19;
        tab08f6a7fc.p = strA08f6a7fc;
        tab08f6a7fc.q = strB08f6a7fc;
        tab08f6a7fc.v4 = 14;
        tab08f6a7fc.z = 0;
        flag08f6a7fc = 1;
    }
    return &tab08f6a7fc;
}

extern int flag08fad1f8 __asm__("d_09a5c910");
extern Tab tab08fad1f8 __asm__("d_09d7813c");
extern const char *ptrA08fad1f8 __asm__("d_09a5c914");
extern const char *ptrB08fad1f8 __asm__("d_09a5c918");
extern const char strA08fad1f8[] __asm__("d_099518f4");
extern const char strB08fad1f8[] __asm__("d_099518f8");

Tab *get08fad1f8() __asm__("FUN_08fad1f8");

Tab *get08fad1f8()
{
    if (flag08fad1f8 == 0) {
        ptrA08fad1f8 = strA08fad1f8;
        ptrB08fad1f8 = strB08fad1f8;
        tab08fad1f8.v0 = 3;
        tab08fad1f8.v1 = 1;
        tab08fad1f8.v2 = 1;
        tab08fad1f8.v3 = 1;
        tab08fad1f8.p = strA08fad1f8;
        tab08fad1f8.q = strB08fad1f8;
        tab08fad1f8.v4 = 1;
        tab08fad1f8.z = 0;
        flag08fad1f8 = 1;
    }
    return &tab08fad1f8;
}

extern int flag08fae5ac __asm__("d_09a5c928");
extern Tab tab08fae5ac __asm__("d_09d78194");
extern const char *ptrA08fae5ac __asm__("d_09a5c92c");
extern const char *ptrB08fae5ac __asm__("d_09a5c930");
extern const char strA08fae5ac[] __asm__("d_09951aa0");
extern const char strB08fae5ac[] __asm__("d_09951b00");

Tab *get08fae5ac() __asm__("FUN_08fae5ac");

Tab *get08fae5ac()
{
    if (flag08fae5ac == 0) {
        ptrA08fae5ac = strA08fae5ac;
        ptrB08fae5ac = strB08fae5ac;
        tab08fae5ac.v0 = 23;
        tab08fae5ac.v1 = 12;
        tab08fae5ac.v2 = 2;
        tab08fae5ac.v3 = 24;
        tab08fae5ac.p = strA08fae5ac;
        tab08fae5ac.q = strB08fae5ac;
        tab08fae5ac.v4 = 14;
        tab08fae5ac.z = 0;
        flag08fae5ac = 1;
    }
    return &tab08fae5ac;
}

extern int flag08fb334c __asm__("d_09a5c940");
extern Tab tab08fb334c __asm__("d_09d781f0");
extern const char *ptrA08fb334c __asm__("d_09a5c944");
extern const char *ptrB08fb334c __asm__("d_09a5c948");
extern const char strA08fb334c[] __asm__("d_09951e5c");
extern const char strB08fb334c[] __asm__("d_09951ee4");

Tab *get08fb334c() __asm__("FUN_08fb334c");

Tab *get08fb334c()
{
    if (flag08fb334c == 0) {
        ptrA08fb334c = strA08fb334c;
        ptrB08fb334c = strB08fb334c;
        tab08fb334c.v0 = 26;
        tab08fb334c.v1 = 18;
        tab08fb334c.v2 = 13;
        tab08fb334c.v3 = 34;
        tab08fb334c.p = strA08fb334c;
        tab08fb334c.q = strB08fb334c;
        tab08fb334c.v4 = 22;
        tab08fb334c.z = 0;
        flag08fb334c = 1;
    }
    return &tab08fb334c;
}

extern int flag08fb6008 __asm__("d_09a5c94c");
extern Tab tab08fb6008 __asm__("d_09d78240");
extern const char *ptrA08fb6008 __asm__("d_09a5c954");
extern const char *ptrP08fb6008 __asm__("d_09a5c950");
extern const char strA08fb6008[] __asm__("d_09952120");

Tab *get08fb6008() __asm__("FUN_08fb6008");

Tab *get08fb6008()
{
    if (flag08fb6008 == 0) {
        ptrA08fb6008 = strA08fb6008;
        tab08fb6008.v0 = 3;
        tab08fb6008.v1 = 0;
        tab08fb6008.v2 = 5;
        tab08fb6008.v3 = 0;
        tab08fb6008.p = ptrP08fb6008;
        tab08fb6008.q = strA08fb6008;
        tab08fb6008.v4 = 0;
        tab08fb6008.z = 0;
        flag08fb6008 = 1;
    }
    return &tab08fb6008;
}

extern int flag08fb77d4 __asm__("d_09a5c958");
extern Tab tab08fb77d4 __asm__("d_09d7828c");
extern const char *ptrP08fb77d4 __asm__("d_09a5c95c");
extern const char *ptrQ08fb77d4 __asm__("d_09a5c960");

Tab *get08fb77d4() __asm__("FUN_08fb77d4");

Tab *get08fb77d4()
{
    if (flag08fb77d4 == 0) {
        tab08fb77d4.v0 = 0;
        tab08fb77d4.v1 = 0;
        tab08fb77d4.v2 = 4;
        tab08fb77d4.v3 = 0;
        tab08fb77d4.p = ptrP08fb77d4;
        tab08fb77d4.q = ptrQ08fb77d4;
        tab08fb77d4.v4 = 0;
        tab08fb77d4.z = 0;
        flag08fb77d4 = 1;
    }
    return &tab08fb77d4;
}

extern int flag08fb9fdc __asm__("d_09a5c964");
extern Tab tab08fb9fdc __asm__("d_09d782bc");
extern const char *ptrA08fb9fdc __asm__("d_09a5c968");
extern const char *ptrB08fb9fdc __asm__("d_09a5c96c");
extern const char strA08fb9fdc[] __asm__("d_0995268c");
extern const char strB08fb9fdc[] __asm__("d_09952690");

Tab *get08fb9fdc() __asm__("FUN_08fb9fdc");

Tab *get08fb9fdc()
{
    if (flag08fb9fdc == 0) {
        ptrA08fb9fdc = strA08fb9fdc;
        ptrB08fb9fdc = strB08fb9fdc;
        tab08fb9fdc.v0 = 1;
        tab08fb9fdc.v1 = 1;
        tab08fb9fdc.v2 = 0;
        tab08fb9fdc.v3 = 1;
        tab08fb9fdc.p = strA08fb9fdc;
        tab08fb9fdc.q = strB08fb9fdc;
        tab08fb9fdc.v4 = 1;
        tab08fb9fdc.z = 0;
        flag08fb9fdc = 1;
    }
    return &tab08fb9fdc;
}

extern int flag08fd2a84 __asm__("d_09a5cb64");
extern Tab tab08fd2a84 __asm__("d_09d78e64");
extern const char *ptrA08fd2a84 __asm__("d_09a5cb68");
extern const char *ptrB08fd2a84 __asm__("d_09a5cb6c");
extern const char strA08fd2a84[] __asm__("d_0996efc8");
extern const char strB08fd2a84[] __asm__("d_0996f008");

Tab *get08fd2a84() __asm__("FUN_08fd2a84");

Tab *get08fd2a84()
{
    if (flag08fd2a84 == 0) {
        ptrA08fd2a84 = strA08fd2a84;
        ptrB08fd2a84 = strB08fd2a84;
        tab08fd2a84.v0 = 10;
        tab08fd2a84.v1 = 10;
        tab08fd2a84.v2 = 2;
        tab08fd2a84.v3 = 16;
        tab08fd2a84.p = strA08fd2a84;
        tab08fd2a84.q = strB08fd2a84;
        tab08fd2a84.v4 = 12;
        tab08fd2a84.z = 0;
        flag08fd2a84 = 1;
    }
    return &tab08fd2a84;
}

extern int flag08fdd33c __asm__("d_09a5cbd0");
extern Tab tab08fdd33c __asm__("d_09d7cc00");
extern const char *ptrA08fdd33c __asm__("d_09a5cbd4");
extern const char *ptrB08fdd33c __asm__("d_09a5cbd8");
extern const char strA08fdd33c[] __asm__("d_0996ff84");
extern const char strB08fdd33c[] __asm__("d_0996ffa4");

Tab *get08fdd33c() __asm__("FUN_08fdd33c");

Tab *get08fdd33c()
{
    if (flag08fdd33c == 0) {
        ptrA08fdd33c = strA08fdd33c;
        ptrB08fdd33c = strB08fdd33c;
        tab08fdd33c.v0 = 4;
        tab08fdd33c.v1 = 5;
        tab08fdd33c.v2 = 1;
        tab08fdd33c.v3 = 8;
        tab08fdd33c.p = strA08fdd33c;
        tab08fdd33c.q = strB08fdd33c;
        tab08fdd33c.v4 = 2;
        tab08fdd33c.z = 0;
        flag08fdd33c = 1;
    }
    return &tab08fdd33c;
}

extern int flag08fde19c __asm__("d_09a5cbdc");
extern Tab tab08fde19c __asm__("d_09d7cc2c");
extern const char *ptrA08fde19c __asm__("d_09a5cbe0");
extern const char *ptrB08fde19c __asm__("d_09a5cbe4");
extern const char strA08fde19c[] __asm__("d_099700f0");
extern const char strB08fde19c[] __asm__("d_09970124");

Tab *get08fde19c() __asm__("FUN_08fde19c");

Tab *get08fde19c()
{
    if (flag08fde19c == 0) {
        ptrA08fde19c = strA08fde19c;
        ptrB08fde19c = strB08fde19c;
        tab08fde19c.v0 = 3;
        tab08fde19c.v1 = 6;
        tab08fde19c.v2 = 0;
        tab08fde19c.v3 = 13;
        tab08fde19c.p = strA08fde19c;
        tab08fde19c.q = strB08fde19c;
        tab08fde19c.v4 = 8;
        tab08fde19c.z = 0;
        flag08fde19c = 1;
    }
    return &tab08fde19c;
}

extern int flag08fe0058 __asm__("d_09a5cbe8");
extern Tab tab08fe0058 __asm__("d_09d7cc58");
extern const char *ptrA08fe0058 __asm__("d_09a5cbec");
extern const char *ptrB08fe0058 __asm__("d_09a5cbf0");
extern const char strA08fe0058[] __asm__("d_09970390");
extern const char strB08fe0058[] __asm__("d_0997044c");

Tab *get08fe0058() __asm__("FUN_08fe0058");

Tab *get08fe0058()
{
    if (flag08fe0058 == 0) {
        ptrA08fe0058 = strA08fe0058;
        ptrB08fe0058 = strB08fe0058;
        tab08fe0058.v0 = 13;
        tab08fe0058.v1 = 14;
        tab08fe0058.v2 = 5;
        tab08fe0058.v3 = 47;
        tab08fe0058.p = strA08fe0058;
        tab08fe0058.q = strB08fe0058;
        tab08fe0058.v4 = 18;
        tab08fe0058.z = 0;
        flag08fe0058 = 1;
    }
    return &tab08fe0058;
}

extern int flag08fe305c __asm__("d_09a5cbf4");
extern Tab tab08fe305c __asm__("d_09d7cc84");
extern const char *ptrA08fe305c __asm__("d_09a5cbf8");
extern const char *ptrB08fe305c __asm__("d_09a5cbfc");
extern const char strA08fe305c[] __asm__("d_09970800");
extern const char strB08fe305c[] __asm__("d_0997081c");

Tab *get08fe305c() __asm__("FUN_08fe305c");

Tab *get08fe305c()
{
    if (flag08fe305c == 0) {
        ptrA08fe305c = strA08fe305c;
        ptrB08fe305c = strB08fe305c;
        tab08fe305c.v0 = 4;
        tab08fe305c.v1 = 4;
        tab08fe305c.v2 = 1;
        tab08fe305c.v3 = 7;
        tab08fe305c.p = strA08fe305c;
        tab08fe305c.q = strB08fe305c;
        tab08fe305c.v4 = 2;
        tab08fe305c.z = 0;
        flag08fe305c = 1;
    }
    return &tab08fe305c;
}

extern int flag0902a5a8 __asm__("d_09a5cc14");
extern Tab tab0902a5a8 __asm__("d_09d7d6f4");
extern const char *ptrA0902a5a8 __asm__("d_09a5cc1c");
extern const char *ptrP0902a5a8 __asm__("d_09a5cc18");
extern const char strA0902a5a8[] __asm__("d_0997c718");

Tab *get0902a5a8() __asm__("FUN_0902a5a8");

Tab *get0902a5a8()
{
    if (flag0902a5a8 == 0) {
        ptrA0902a5a8 = strA0902a5a8;
        tab0902a5a8.v0 = 4;
        tab0902a5a8.v1 = 0;
        tab0902a5a8.v2 = 1;
        tab0902a5a8.v3 = 0;
        tab0902a5a8.p = ptrP0902a5a8;
        tab0902a5a8.q = strA0902a5a8;
        tab0902a5a8.v4 = 0;
        tab0902a5a8.z = 1;
        flag0902a5a8 = 1;
    }
    return &tab0902a5a8;
}

extern int flag0902c784 __asm__("d_09a5cc20");
extern Tab tab0902c784 __asm__("d_09d7d744");
extern const char *ptrA0902c784 __asm__("d_09a5cc24");
extern const char *ptrB0902c784 __asm__("d_09a5cc28");
extern const char strA0902c784[] __asm__("d_0997c9e8");
extern const char strB0902c784[] __asm__("d_0997ca14");

Tab *get0902c784() __asm__("FUN_0902c784");

Tab *get0902c784()
{
    if (flag0902c784 == 0) {
        ptrA0902c784 = strA0902c784;
        ptrB0902c784 = strB0902c784;
        tab0902c784.v0 = 10;
        tab0902c784.v1 = 8;
        tab0902c784.v2 = 0;
        tab0902c784.v3 = 11;
        tab0902c784.p = strA0902c784;
        tab0902c784.q = strB0902c784;
        tab0902c784.v4 = 2;
        tab0902c784.z = 1;
        flag0902c784 = 1;
    }
    return &tab0902c784;
}

extern int flag0902df2c __asm__("d_09a5cc2c");
extern Tab tab0902df2c __asm__("d_09d7d794");
extern const char *ptrA0902df2c __asm__("d_09a5cc34");
extern const char *ptrP0902df2c __asm__("d_09a5cc30");
extern const char strA0902df2c[] __asm__("d_0997cc30");

Tab *get0902df2c() __asm__("FUN_0902df2c");

Tab *get0902df2c()
{
    if (flag0902df2c == 0) {
        ptrA0902df2c = strA0902df2c;
        tab0902df2c.v0 = 1;
        tab0902df2c.v1 = 0;
        tab0902df2c.v2 = 0;
        tab0902df2c.v3 = 0;
        tab0902df2c.p = ptrP0902df2c;
        tab0902df2c.q = strA0902df2c;
        tab0902df2c.v4 = 0;
        tab0902df2c.z = 1;
        flag0902df2c = 1;
    }
    return &tab0902df2c;
}

extern int flag0902f070 __asm__("d_09a5cc38");
extern Tab tab0902f070 __asm__("d_09d7d7e4");
extern const char *ptrA0902f070 __asm__("d_09a5cc40");
extern const char *ptrP0902f070 __asm__("d_09a5cc3c");
extern const char strA0902f070[] __asm__("d_0997ce34");

Tab *get0902f070() __asm__("FUN_0902f070");

Tab *get0902f070()
{
    if (flag0902f070 == 0) {
        ptrA0902f070 = strA0902f070;
        tab0902f070.v0 = 1;
        tab0902f070.v1 = 0;
        tab0902f070.v2 = 0;
        tab0902f070.v3 = 0;
        tab0902f070.p = ptrP0902f070;
        tab0902f070.q = strA0902f070;
        tab0902f070.v4 = 0;
        tab0902f070.z = 1;
        flag0902f070 = 1;
    }
    return &tab0902f070;
}

extern int flag090306fc __asm__("d_09a5cc44");
extern Tab tab090306fc __asm__("d_09d7d830");
extern const char *ptrA090306fc __asm__("d_09a5cc48");
extern const char *ptrB090306fc __asm__("d_09a5cc4c");
extern const char strA090306fc[] __asm__("d_0997d068");
extern const char strB090306fc[] __asm__("d_0997d0e0");

Tab *get090306fc() __asm__("FUN_090306fc");

Tab *get090306fc()
{
    if (flag090306fc == 0) {
        ptrA090306fc = strA090306fc;
        ptrB090306fc = strB090306fc;
        tab090306fc.v0 = 10;
        tab090306fc.v1 = 10;
        tab090306fc.v2 = 3;
        tab090306fc.v3 = 30;
        tab090306fc.p = strA090306fc;
        tab090306fc.q = strB090306fc;
        tab090306fc.v4 = 8;
        tab090306fc.z = 0;
        flag090306fc = 1;
    }
    return &tab090306fc;
}

extern int flag09031774 __asm__("d_09a5cc50");
extern Tab tab09031774 __asm__("d_09d7d860");
extern const char *ptrA09031774 __asm__("d_09a5cc54");
extern const char *ptrB09031774 __asm__("d_09a5cc58");
extern const char strA09031774[] __asm__("d_0997d274");
extern const char strB09031774[] __asm__("d_0997d278");

Tab *get09031774() __asm__("FUN_09031774");

Tab *get09031774()
{
    if (flag09031774 == 0) {
        ptrA09031774 = strA09031774;
        ptrB09031774 = strB09031774;
        tab09031774.v0 = 1;
        tab09031774.v1 = 1;
        tab09031774.v2 = 0;
        tab09031774.v3 = 1;
        tab09031774.p = strA09031774;
        tab09031774.q = strB09031774;
        tab09031774.v4 = 1;
        tab09031774.z = 0;
        flag09031774 = 1;
    }
    return &tab09031774;
}

extern int flag090504f0 __asm__("d_09a5cc68");
extern Tab tab090504f0 __asm__("d_09d7dd18");
extern const char *ptrA090504f0 __asm__("d_09a5cc70");
extern const char *ptrP090504f0 __asm__("d_09a5cc6c");
extern const char strA090504f0[] __asm__("d_09985c90");

Tab *get090504f0() __asm__("FUN_090504f0");

Tab *get090504f0()
{
    if (flag090504f0 == 0) {
        ptrA090504f0 = strA090504f0;
        tab090504f0.v0 = 9;
        tab090504f0.v1 = 0;
        tab090504f0.v2 = 12;
        tab090504f0.v3 = 0;
        tab090504f0.p = ptrP090504f0;
        tab090504f0.q = strA090504f0;
        tab090504f0.v4 = 0;
        tab090504f0.z = 0;
        flag090504f0 = 1;
    }
    return &tab090504f0;
}

extern int flag0905ef64 __asm__("d_09a5cc74");
extern Tab tab0905ef64 __asm__("d_09d7dfc8");
extern const char *ptrA0905ef64 __asm__("d_09a5cc78");
extern const char *ptrB0905ef64 __asm__("d_09a5cc7c");
extern const char strA0905ef64[] __asm__("d_0998b230");
extern const char strB0905ef64[] __asm__("d_0998b248");

Tab *get0905ef64() __asm__("FUN_0905ef64");

Tab *get0905ef64()
{
    if (flag0905ef64 == 0) {
        ptrA0905ef64 = strA0905ef64;
        ptrB0905ef64 = strB0905ef64;
        tab0905ef64.v0 = 3;
        tab0905ef64.v1 = 3;
        tab0905ef64.v2 = 0;
        tab0905ef64.v3 = 6;
        tab0905ef64.p = strA0905ef64;
        tab0905ef64.q = strB0905ef64;
        tab0905ef64.v4 = 2;
        tab0905ef64.z = 0;
        flag0905ef64 = 1;
    }
    return &tab0905ef64;
}

extern int flag09131f90 __asm__("d_09a5ce34");
extern Tab tab09131f90 __asm__("d_09d80378");
extern const char *ptrA09131f90 __asm__("d_09a5ce38");
extern const char *ptrB09131f90 __asm__("d_09a5ce3c");
extern const char strA09131f90[] __asm__("d_099d26bc");
extern const char strB09131f90[] __asm__("d_099d26fc");

Tab *get09131f90() __asm__("FUN_09131f90");

Tab *get09131f90()
{
    if (flag09131f90 == 0) {
        ptrA09131f90 = strA09131f90;
        ptrB09131f90 = strB09131f90;
        tab09131f90.v0 = 6;
        tab09131f90.v1 = 7;
        tab09131f90.v2 = 1;
        tab09131f90.v3 = 16;
        tab09131f90.p = strA09131f90;
        tab09131f90.q = strB09131f90;
        tab09131f90.v4 = 3;
        tab09131f90.z = 0;
        flag09131f90 = 1;
    }
    return &tab09131f90;
}

extern int flag0914082c __asm__("d_09a5ce70");
extern Tab tab0914082c __asm__("d_09d80508");
extern const char *ptrA0914082c __asm__("d_09a5ce74");
extern const char *ptrB0914082c __asm__("d_09a5ce78");
extern const char strA0914082c[] __asm__("d_099d359c");
extern const char strB0914082c[] __asm__("d_099d35a0");

Tab *get0914082c() __asm__("FUN_0914082c");

Tab *get0914082c()
{
    if (flag0914082c == 0) {
        ptrA0914082c = strA0914082c;
        ptrB0914082c = strB0914082c;
        tab0914082c.v0 = 2;
        tab0914082c.v1 = 1;
        tab0914082c.v2 = 4;
        tab0914082c.v3 = 1;
        tab0914082c.p = strA0914082c;
        tab0914082c.q = strB0914082c;
        tab0914082c.v4 = 1;
        tab0914082c.z = 0;
        flag0914082c = 1;
    }
    return &tab0914082c;
}

extern int flag09162424 __asm__("d_09a5ced0");
extern Tab tab09162424 __asm__("d_09d80788");
extern const char *ptrA09162424 __asm__("d_09a5ced8");
extern const char *ptrP09162424 __asm__("d_09a5ced4");
extern const char strA09162424[] __asm__("d_099d4bf8");

Tab *get09162424() __asm__("FUN_09162424");

Tab *get09162424()
{
    if (flag09162424 == 0) {
        ptrA09162424 = strA09162424;
        tab09162424.v0 = 1;
        tab09162424.v1 = 0;
        tab09162424.v2 = 25;
        tab09162424.v3 = 0;
        tab09162424.p = ptrP09162424;
        tab09162424.q = strA09162424;
        tab09162424.v4 = 0;
        tab09162424.z = 0;
        flag09162424 = 1;
    }
    return &tab09162424;
}

extern int flag091675fc __asm__("d_09a5cee8");
extern Tab tab091675fc __asm__("d_09d80828");
extern const char *ptrA091675fc __asm__("d_09a5ceec");
extern const char *ptrB091675fc __asm__("d_09a5cef0");
extern const char strA091675fc[] __asm__("d_099d50c4");
extern const char strB091675fc[] __asm__("d_099d50c8");

Tab *get091675fc() __asm__("FUN_091675fc");

Tab *get091675fc()
{
    if (flag091675fc == 0) {
        ptrA091675fc = strA091675fc;
        ptrB091675fc = strB091675fc;
        tab091675fc.v0 = 1;
        tab091675fc.v1 = 1;
        tab091675fc.v2 = 0;
        tab091675fc.v3 = 1;
        tab091675fc.p = strA091675fc;
        tab091675fc.q = strB091675fc;
        tab091675fc.v4 = 0;
        tab091675fc.z = 0;
        flag091675fc = 1;
    }
    return &tab091675fc;
}

extern int flag09177f0c __asm__("d_09a5cf30");
extern Tab tab09177f0c __asm__("d_09d80a08");
extern const char *ptrA09177f0c __asm__("d_09a5cf34");
extern const char *ptrB09177f0c __asm__("d_09a5cf38");
extern const char strA09177f0c[] __asm__("d_099d5ea8");
extern const char strB09177f0c[] __asm__("d_099d5efc");

Tab *get09177f0c() __asm__("FUN_09177f0c");

Tab *get09177f0c()
{
    if (flag09177f0c == 0) {
        ptrA09177f0c = strA09177f0c;
        ptrB09177f0c = strB09177f0c;
        tab09177f0c.v0 = 21;
        tab09177f0c.v1 = 9;
        tab09177f0c.v2 = 0;
        tab09177f0c.v3 = 21;
        tab09177f0c.p = strA09177f0c;
        tab09177f0c.q = strB09177f0c;
        tab09177f0c.v4 = 6;
        tab09177f0c.z = 0;
        flag09177f0c = 1;
    }
    return &tab09177f0c;
}

extern int flag0917fe70 __asm__("d_09a5cf60");
extern Tab tab0917fe70 __asm__("d_09d80b70");
extern const char *ptrA0917fe70 __asm__("d_09a5cf68");
extern const char *ptrP0917fe70 __asm__("d_09a5cf64");
extern const char strA0917fe70[] __asm__("d_099d6a90");

Tab *get0917fe70() __asm__("FUN_0917fe70");

Tab *get0917fe70()
{
    if (flag0917fe70 == 0) {
        ptrA0917fe70 = strA0917fe70;
        tab0917fe70.v0 = 1;
        tab0917fe70.v1 = 0;
        tab0917fe70.v2 = 0;
        tab0917fe70.v3 = 0;
        tab0917fe70.p = ptrP0917fe70;
        tab0917fe70.q = strA0917fe70;
        tab0917fe70.v4 = 0;
        tab0917fe70.z = 0;
        flag0917fe70 = 1;
    }
    return &tab0917fe70;
}

extern int flag091814b0 __asm__("d_09a5cf6c");
extern Tab tab091814b0 __asm__("d_09d80bc0");
extern const char *ptrA091814b0 __asm__("d_09a5cf70");
extern const char *ptrB091814b0 __asm__("d_09a5cf74");
extern const char strA091814b0[] __asm__("d_099d6ce0");
extern const char strB091814b0[] __asm__("d_099d6cfc");

Tab *get091814b0() __asm__("FUN_091814b0");

Tab *get091814b0()
{
    if (flag091814b0 == 0) {
        ptrA091814b0 = strA091814b0;
        ptrB091814b0 = strB091814b0;
        tab091814b0.v0 = 1;
        tab091814b0.v1 = 1;
        tab091814b0.v2 = 1;
        tab091814b0.v3 = 7;
        tab091814b0.p = strA091814b0;
        tab091814b0.q = strB091814b0;
        tab091814b0.v4 = 5;
        tab091814b0.z = 0;
        flag091814b0 = 1;
    }
    return &tab091814b0;
}

extern int flag0918a25c __asm__("d_09a5cf90");
extern Tab tab0918a25c __asm__("d_09d80cb0");
extern const char *ptrA0918a25c __asm__("d_09a5cf94");
extern const char *ptrB0918a25c __asm__("d_09a5cf98");
extern const char strA0918a25c[] __asm__("d_099d7448");
extern const char strB0918a25c[] __asm__("d_099d744c");

Tab *get0918a25c() __asm__("FUN_0918a25c");

Tab *get0918a25c()
{
    if (flag0918a25c == 0) {
        ptrA0918a25c = strA0918a25c;
        ptrB0918a25c = strB0918a25c;
        tab0918a25c.v0 = 1;
        tab0918a25c.v1 = 1;
        tab0918a25c.v2 = 0;
        tab0918a25c.v3 = 1;
        tab0918a25c.p = strA0918a25c;
        tab0918a25c.q = strB0918a25c;
        tab0918a25c.v4 = 1;
        tab0918a25c.z = 0;
        flag0918a25c = 1;
    }
    return &tab0918a25c;
}

extern int flag09193808 __asm__("d_09a5cfc0");
extern Tab tab09193808 __asm__("d_09d80df0");
extern const char *ptrA09193808 __asm__("d_09a5cfc8");
extern const char *ptrP09193808 __asm__("d_09a5cfc4");
extern const char strA09193808[] __asm__("d_099d7cec");

Tab *get09193808() __asm__("FUN_09193808");

Tab *get09193808()
{
    if (flag09193808 == 0) {
        ptrA09193808 = strA09193808;
        tab09193808.v0 = 1;
        tab09193808.v1 = 0;
        tab09193808.v2 = 3;
        tab09193808.v3 = 0;
        tab09193808.p = ptrP09193808;
        tab09193808.q = strA09193808;
        tab09193808.v4 = 0;
        tab09193808.z = 0;
        flag09193808 = 1;
    }
    return &tab09193808;
}

extern int flag091951c0 __asm__("d_09a5cfcc");
extern Tab tab091951c0 __asm__("d_09d80e40");
extern const char *ptrA091951c0 __asm__("d_09a5cfd0");
extern const char *ptrB091951c0 __asm__("d_09a5cfd4");
extern const char strA091951c0[] __asm__("d_099d7ed8");
extern const char strB091951c0[] __asm__("d_099d7f20");

Tab *get091951c0() __asm__("FUN_091951c0");

Tab *get091951c0()
{
    if (flag091951c0 == 0) {
        ptrA091951c0 = strA091951c0;
        ptrB091951c0 = strB091951c0;
        tab091951c0.v0 = 3;
        tab091951c0.v1 = 3;
        tab091951c0.v2 = 3;
        tab091951c0.v3 = 18;
        tab091951c0.p = strA091951c0;
        tab091951c0.q = strB091951c0;
        tab091951c0.v4 = 7;
        tab091951c0.z = 0;
        flag091951c0 = 1;
    }
    return &tab091951c0;
}

extern int flag091972e0 __asm__("d_09a5cfd8");
extern Tab tab091972e0 __asm__("d_09d80eb8");
extern const char *ptrA091972e0 __asm__("d_09a5cfdc");
extern const char *ptrB091972e0 __asm__("d_09a5cfe0");
extern const char strA091972e0[] __asm__("d_099d8228");
extern const char strB091972e0[] __asm__("d_099d8240");

Tab *get091972e0() __asm__("FUN_091972e0");

Tab *get091972e0()
{
    if (flag091972e0 == 0) {
        ptrA091972e0 = strA091972e0;
        ptrB091972e0 = strB091972e0;
        tab091972e0.v0 = 1;
        tab091972e0.v1 = 2;
        tab091972e0.v2 = 0;
        tab091972e0.v3 = 6;
        tab091972e0.p = strA091972e0;
        tab091972e0.q = strB091972e0;
        tab091972e0.v4 = 4;
        tab091972e0.z = 0;
        flag091972e0 = 1;
    }
    return &tab091972e0;
}

extern int flag09198800 __asm__("d_09a5cfe4");
extern Tab tab09198800 __asm__("d_09d80f08");
extern const char *ptrA09198800 __asm__("d_09a5cfe8");
extern const char *ptrB09198800 __asm__("d_09a5cfec");
extern const char strA09198800[] __asm__("d_099d8408");
extern const char strB09198800[] __asm__("d_099d8420");

Tab *get09198800() __asm__("FUN_09198800");

Tab *get09198800()
{
    if (flag09198800 == 0) {
        ptrA09198800 = strA09198800;
        ptrB09198800 = strB09198800;
        tab09198800.v0 = 1;
        tab09198800.v1 = 1;
        tab09198800.v2 = 0;
        tab09198800.v3 = 6;
        tab09198800.p = strA09198800;
        tab09198800.q = strB09198800;
        tab09198800.v4 = 4;
        tab09198800.z = 0;
        flag09198800 = 1;
    }
    return &tab09198800;
}

extern int flag0919d44c __asm__("d_09a5cffc");
extern Tab tab0919d44c __asm__("d_09d80fb0");
extern const char *ptrA0919d44c __asm__("d_09a5d004");
extern const char *ptrP0919d44c __asm__("d_09a5d000");
extern const char strA0919d44c[] __asm__("d_099d89b4");

Tab *get0919d44c() __asm__("FUN_0919d44c");

Tab *get0919d44c()
{
    if (flag0919d44c == 0) {
        ptrA0919d44c = strA0919d44c;
        tab0919d44c.v0 = 3;
        tab0919d44c.v1 = 0;
        tab0919d44c.v2 = 1;
        tab0919d44c.v3 = 0;
        tab0919d44c.p = ptrP0919d44c;
        tab0919d44c.q = strA0919d44c;
        tab0919d44c.v4 = 0;
        tab0919d44c.z = 0;
        flag0919d44c = 1;
    }
    return &tab0919d44c;
}

extern int flag091a8614 __asm__("d_09a5d02c");
extern Tab tab091a8614 __asm__("d_09d810f8");
extern const char *ptrA091a8614 __asm__("d_09a5d030");
extern const char *ptrB091a8614 __asm__("d_09a5d034");
extern const char strA091a8614[] __asm__("d_099d957c");
extern const char strB091a8614[] __asm__("d_099d95c0");

Tab *get091a8614() __asm__("FUN_091a8614");

Tab *get091a8614()
{
    if (flag091a8614 == 0) {
        ptrA091a8614 = strA091a8614;
        ptrB091a8614 = strB091a8614;
        tab091a8614.v0 = 11;
        tab091a8614.v1 = 11;
        tab091a8614.v2 = 7;
        tab091a8614.v3 = 17;
        tab091a8614.p = strA091a8614;
        tab091a8614.q = strB091a8614;
        tab091a8614.v4 = 3;
        tab091a8614.z = 0;
        flag091a8614 = 1;
    }
    return &tab091a8614;
}

extern int flag091b8f60 __asm__("d_09a5d068");
extern Tab tab091b8f60 __asm__("d_09d81294");
extern const char *ptrA091b8f60 __asm__("d_09a5d06c");
extern const char *ptrB091b8f60 __asm__("d_09a5d070");
extern const char strA091b8f60[] __asm__("d_099da308");
extern const char strB091b8f60[] __asm__("d_099da30c");

Tab *get091b8f60() __asm__("FUN_091b8f60");

Tab *get091b8f60()
{
    if (flag091b8f60 == 0) {
        ptrA091b8f60 = strA091b8f60;
        ptrB091b8f60 = strB091b8f60;
        tab091b8f60.v0 = 3;
        tab091b8f60.v1 = 1;
        tab091b8f60.v2 = 6;
        tab091b8f60.v3 = 1;
        tab091b8f60.p = strA091b8f60;
        tab091b8f60.q = strB091b8f60;
        tab091b8f60.v4 = 1;
        tab091b8f60.z = 0;
        flag091b8f60 = 1;
    }
    return &tab091b8f60;
}

extern int flag091c4ad4 __asm__("d_09a5d098");
extern Tab tab091c4ad4 __asm__("d_09d813dc");
extern const char *ptrA091c4ad4 __asm__("d_09a5d09c");
extern const char *ptrB091c4ad4 __asm__("d_09a5d0a0");
extern const char strA091c4ad4[] __asm__("d_099dace4");
extern const char strB091c4ad4[] __asm__("d_099dad4c");

Tab *get091c4ad4() __asm__("FUN_091c4ad4");

Tab *get091c4ad4()
{
    if (flag091c4ad4 == 0) {
        ptrA091c4ad4 = strA091c4ad4;
        ptrB091c4ad4 = strB091c4ad4;
        tab091c4ad4.v0 = 10;
        tab091c4ad4.v1 = 6;
        tab091c4ad4.v2 = 8;
        tab091c4ad4.v3 = 26;
        tab091c4ad4.p = strA091c4ad4;
        tab091c4ad4.q = strB091c4ad4;
        tab091c4ad4.v4 = 10;
        tab091c4ad4.z = 0;
        flag091c4ad4 = 1;
    }
    return &tab091c4ad4;
}

extern int flag091c69d4 __asm__("d_09a5d0a4");
extern Tab tab091c69d4 __asm__("d_09d8142c");
extern const char *ptrA091c69d4 __asm__("d_09a5d0a8");
extern const char *ptrB091c69d4 __asm__("d_09a5d0ac");
extern const char strA091c69d4[] __asm__("d_099daf7c");
extern const char strB091c69d4[] __asm__("d_099daf84");

Tab *get091c69d4() __asm__("FUN_091c69d4");

Tab *get091c69d4()
{
    if (flag091c69d4 == 0) {
        ptrA091c69d4 = strA091c69d4;
        ptrB091c69d4 = strB091c69d4;
        tab091c69d4.v0 = 3;
        tab091c69d4.v1 = 2;
        tab091c69d4.v2 = 2;
        tab091c69d4.v3 = 2;
        tab091c69d4.p = strA091c69d4;
        tab091c69d4.q = strB091c69d4;
        tab091c69d4.v4 = 2;
        tab091c69d4.z = 0;
        flag091c69d4 = 1;
    }
    return &tab091c69d4;
}

extern int flag091c8374 __asm__("d_09a5d0b0");
extern Tab tab091c8374 __asm__("d_09d8147c");
extern const char *ptrA091c8374 __asm__("d_09a5d0b4");
extern const char *ptrB091c8374 __asm__("d_09a5d0b8");
extern const char strA091c8374[] __asm__("d_099db17c");
extern const char strB091c8374[] __asm__("d_099db190");

Tab *get091c8374() __asm__("FUN_091c8374");

Tab *get091c8374()
{
    if (flag091c8374 == 0) {
        ptrA091c8374 = strA091c8374;
        ptrB091c8374 = strB091c8374;
        tab091c8374.v0 = 1;
        tab091c8374.v1 = 2;
        tab091c8374.v2 = 0;
        tab091c8374.v3 = 5;
        tab091c8374.p = strA091c8374;
        tab091c8374.q = strB091c8374;
        tab091c8374.v4 = 2;
        tab091c8374.z = 0;
        flag091c8374 = 1;
    }
    return &tab091c8374;
}

extern int flag091c98f8 __asm__("d_09a5d0bc");
extern Tab tab091c98f8 __asm__("d_09d814cc");
extern const char *ptrA091c98f8 __asm__("d_09a5d0c0");
extern const char *ptrB091c98f8 __asm__("d_09a5d0c4");
extern const char strA091c98f8[] __asm__("d_099db354");
extern const char strB091c98f8[] __asm__("d_099db358");

Tab *get091c98f8() __asm__("FUN_091c98f8");

Tab *get091c98f8()
{
    if (flag091c98f8 == 0) {
        ptrA091c98f8 = strA091c98f8;
        ptrB091c98f8 = strB091c98f8;
        tab091c98f8.v0 = 2;
        tab091c98f8.v1 = 1;
        tab091c98f8.v2 = 1;
        tab091c98f8.v3 = 1;
        tab091c98f8.p = strA091c98f8;
        tab091c98f8.q = strB091c98f8;
        tab091c98f8.v4 = 1;
        tab091c98f8.z = 0;
        flag091c98f8 = 1;
    }
    return &tab091c98f8;
}

extern int flag091cb794 __asm__("d_09a5d0c8");
extern Tab tab091cb794 __asm__("d_09d8151c");
extern const char *ptrA091cb794 __asm__("d_09a5d0cc");
extern const char *ptrB091cb794 __asm__("d_09a5d0d0");
extern const char strA091cb794[] __asm__("d_099db5f4");
extern const char strB091cb794[] __asm__("d_099db620");

Tab *get091cb794() __asm__("FUN_091cb794");

Tab *get091cb794()
{
    if (flag091cb794 == 0) {
        ptrA091cb794 = strA091cb794;
        ptrB091cb794 = strB091cb794;
        tab091cb794.v0 = 4;
        tab091cb794.v1 = 5;
        tab091cb794.v2 = 2;
        tab091cb794.v3 = 11;
        tab091cb794.p = strA091cb794;
        tab091cb794.q = strB091cb794;
        tab091cb794.v4 = 4;
        tab091cb794.z = 0;
        flag091cb794 = 1;
    }
    return &tab091cb794;
}

extern int flag091cd858 __asm__("d_09a5d0d4");
extern Tab tab091cd858 __asm__("d_09d8156c");
extern const char *ptrA091cd858 __asm__("d_09a5d0d8");
extern const char *ptrB091cd858 __asm__("d_09a5d0dc");
extern const char strA091cd858[] __asm__("d_099db8b8");
extern const char strB091cd858[] __asm__("d_099db8f0");

Tab *get091cd858() __asm__("FUN_091cd858");

Tab *get091cd858()
{
    if (flag091cd858 == 0) {
        ptrA091cd858 = strA091cd858;
        ptrB091cd858 = strB091cd858;
        tab091cd858.v0 = 5;
        tab091cd858.v1 = 5;
        tab091cd858.v2 = 1;
        tab091cd858.v3 = 14;
        tab091cd858.p = strA091cd858;
        tab091cd858.q = strB091cd858;
        tab091cd858.v4 = 6;
        tab091cd858.z = 0;
        flag091cd858 = 1;
    }
    return &tab091cd858;
}

extern int flag091d1868 __asm__("d_09a5d0ec");
extern Tab tab091d1868 __asm__("d_09d8160c");
extern const char *ptrA091d1868 __asm__("d_09a5d0f0");
extern const char *ptrB091d1868 __asm__("d_09a5d0f4");
extern const char strA091d1868[] __asm__("d_099dbde0");
extern const char strB091d1868[] __asm__("d_099dbdf0");

Tab *get091d1868() __asm__("FUN_091d1868");

Tab *get091d1868()
{
    if (flag091d1868 == 0) {
        ptrA091d1868 = strA091d1868;
        ptrB091d1868 = strB091d1868;
        tab091d1868.v0 = 1;
        tab091d1868.v1 = 1;
        tab091d1868.v2 = 0;
        tab091d1868.v3 = 4;
        tab091d1868.p = strA091d1868;
        tab091d1868.q = strB091d1868;
        tab091d1868.v4 = 2;
        tab091d1868.z = 0;
        flag091d1868 = 1;
    }
    return &tab091d1868;
}

extern int flag091d2d58 __asm__("d_09a5d0f8");
extern Tab tab091d2d58 __asm__("d_09d8165c");
extern const char *ptrA091d2d58 __asm__("d_09a5d100");
extern const char *ptrP091d2d58 __asm__("d_09a5d0fc");
extern const char strA091d2d58[] __asm__("d_099dbfd4");

Tab *get091d2d58() __asm__("FUN_091d2d58");

Tab *get091d2d58()
{
    if (flag091d2d58 == 0) {
        ptrA091d2d58 = strA091d2d58;
        tab091d2d58.v0 = 1;
        tab091d2d58.v1 = 0;
        tab091d2d58.v2 = 1;
        tab091d2d58.v3 = 0;
        tab091d2d58.p = ptrP091d2d58;
        tab091d2d58.q = strA091d2d58;
        tab091d2d58.v4 = 0;
        tab091d2d58.z = 0;
        flag091d2d58 = 1;
    }
    return &tab091d2d58;
}

extern int flag0922d784 __asm__("d_09a5d184");
extern Tab tab0922d784 __asm__("d_09d83548");
extern const char *ptrA0922d784 __asm__("d_09a5d188");
extern const char *ptrB0922d784 __asm__("d_09a5d18c");
extern const char strA0922d784[] __asm__("d_099e93d4");
extern const char strB0922d784[] __asm__("d_099e940c");

Tab *get0922d784() __asm__("FUN_0922d784");

Tab *get0922d784()
{
    if (flag0922d784 == 0) {
        ptrA0922d784 = strA0922d784;
        ptrB0922d784 = strB0922d784;
        tab0922d784.v0 = 3;
        tab0922d784.v1 = 3;
        tab0922d784.v2 = 1;
        tab0922d784.v3 = 14;
        tab0922d784.p = strA0922d784;
        tab0922d784.q = strB0922d784;
        tab0922d784.v4 = 4;
        tab0922d784.z = 0;
        flag0922d784 = 1;
    }
    return &tab0922d784;
}

extern int flag09373db0 __asm__("d_09a5f9cc");
extern Tab tab09373db0 __asm__("d_09d8ea48");
extern const char *ptrA09373db0 __asm__("d_09a5f9d0");
extern const char *ptrB09373db0 __asm__("d_09a5f9d4");
extern const char strA09373db0[] __asm__("d_09a1a640");
extern const char strB09373db0[] __asm__("d_09a1a644");

Tab *get09373db0() __asm__("FUN_09373db0");

Tab *get09373db0()
{
    if (flag09373db0 == 0) {
        ptrA09373db0 = strA09373db0;
        ptrB09373db0 = strB09373db0;
        tab09373db0.v0 = 2;
        tab09373db0.v1 = 1;
        tab09373db0.v2 = 6;
        tab09373db0.v3 = 1;
        tab09373db0.p = strA09373db0;
        tab09373db0.q = strB09373db0;
        tab09373db0.v4 = 1;
        tab09373db0.z = 0;
        flag09373db0 = 1;
    }
    return &tab09373db0;
}

extern int flag093bca90 __asm__("d_09a60634");
extern Tab tab093bca90 __asm__("d_09da9c2c");
extern const char *ptrP093bca90 __asm__("d_09a60638");
extern const char *ptrQ093bca90 __asm__("d_09a6063c");

Tab *get093bca90() __asm__("FUN_093bca90");

Tab *get093bca90()
{
    if (flag093bca90 == 0) {
        tab093bca90.v0 = 0;
        tab093bca90.v1 = 0;
        tab093bca90.v2 = 0;
        tab093bca90.v3 = 0;
        tab093bca90.p = ptrP093bca90;
        tab093bca90.q = ptrQ093bca90;
        tab093bca90.v4 = 0;
        tab093bca90.z = 0;
        flag093bca90 = 1;
    }
    return &tab093bca90;
}
