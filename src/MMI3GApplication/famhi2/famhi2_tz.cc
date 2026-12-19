/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:            _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti0889ae8c __asm__("d_09cfff28");
extern const char m10889ae8c[] __asm__("s_0968e2a0");
extern const char m20889ae8c[] __asm__("s_0968e2b8");
struct O0889ae8c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889ae8c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void set(int);
};
void f0889ae8c(char *self, O0889ae8c **pp) __asm__("FUN_0889ae8c");
void f0889ae8c(char *self, O0889ae8c **pp)
{
    CHBTrace t(&ti0889ae8c);
    O0889ae8c *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889ae8c);
        O0889ae8c *o = *(O0889ae8c **)(self + 12);
        if (o) {
            o->rel();
            *(O0889ae8c **)(self + 12) = 0;
        }
        (*(P0889ae8c **)(self + 8))->set(1);
    } else {
        t.info(m20889ae8c);
        (*(P0889ae8c **)(self + 8))->set(0);
        if (*(O0889ae8c **)(self + 12)) {
            (*(O0889ae8c **)(self + 12))->stop();
            (*(O0889ae8c **)(self + 12))->rel();
            *(O0889ae8c **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889b0a8 __asm__("d_09cfff40");
extern const char m10889b0a8[] __asm__("s_0968e3c4");
extern const char m20889b0a8[] __asm__("s_0968e3dc");
struct O0889b0a8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889b0a8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void set(int);
};
void f0889b0a8(char *self, O0889b0a8 **pp) __asm__("FUN_0889b0a8");
void f0889b0a8(char *self, O0889b0a8 **pp)
{
    CHBTrace t(&ti0889b0a8);
    O0889b0a8 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889b0a8);
        O0889b0a8 *o = *(O0889b0a8 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889b0a8 **)(self + 12) = 0;
        }
        (*(P0889b0a8 **)(self + 8))->set(1);
    } else {
        t.info(m20889b0a8);
        (*(P0889b0a8 **)(self + 8))->set(0);
        if (*(O0889b0a8 **)(self + 12)) {
            (*(O0889b0a8 **)(self + 12))->stop();
            (*(O0889b0a8 **)(self + 12))->rel();
            *(O0889b0a8 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889bb20 __asm__("d_09cfff64");
extern const char m10889bb20[] __asm__("s_0968e728");
extern const char m20889bb20[] __asm__("s_0968e740");
struct O0889bb20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889bb20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void set(int);
};
void f0889bb20(char *self, O0889bb20 **pp) __asm__("FUN_0889bb20");
void f0889bb20(char *self, O0889bb20 **pp)
{
    CHBTrace t(&ti0889bb20);
    O0889bb20 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889bb20);
        O0889bb20 *o = *(O0889bb20 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889bb20 **)(self + 12) = 0;
        }
        (*(P0889bb20 **)(self + 8))->set(1);
    } else {
        t.info(m20889bb20);
        (*(P0889bb20 **)(self + 8))->set(0);
        if (*(O0889bb20 **)(self + 12)) {
            (*(O0889bb20 **)(self + 12))->stop();
            (*(O0889bb20 **)(self + 12))->rel();
            *(O0889bb20 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889be90 __asm__("d_09cfff7c");
extern const char m10889be90[] __asm__("s_0968e8f0");
extern const char m20889be90[] __asm__("s_0968e908");
struct O0889be90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889be90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void set(int);
};
void f0889be90(char *self, O0889be90 **pp) __asm__("FUN_0889be90");
void f0889be90(char *self, O0889be90 **pp)
{
    CHBTrace t(&ti0889be90);
    O0889be90 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889be90);
        O0889be90 *o = *(O0889be90 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889be90 **)(self + 12) = 0;
        }
        (*(P0889be90 **)(self + 8))->set(1);
    } else {
        t.info(m20889be90);
        (*(P0889be90 **)(self + 8))->set(0);
        if (*(O0889be90 **)(self + 12)) {
            (*(O0889be90 **)(self + 12))->stop();
            (*(O0889be90 **)(self + 12))->rel();
            *(O0889be90 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889d320 __asm__("d_09cfffc4");
extern const char m10889d320[] __asm__("s_0968efc4");
extern const char m20889d320[] __asm__("s_0968efdc");
struct O0889d320 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889d320 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void set(int);
};
void f0889d320(char *self, O0889d320 **pp) __asm__("FUN_0889d320");
void f0889d320(char *self, O0889d320 **pp)
{
    CHBTrace t(&ti0889d320);
    O0889d320 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889d320);
        O0889d320 *o = *(O0889d320 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889d320 **)(self + 12) = 0;
        }
        (*(P0889d320 **)(self + 8))->set(1);
    } else {
        t.info(m20889d320);
        (*(P0889d320 **)(self + 8))->set(0);
        if (*(O0889d320 **)(self + 12)) {
            (*(O0889d320 **)(self + 12))->stop();
            (*(O0889d320 **)(self + 12))->rel();
            *(O0889d320 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889d70c __asm__("d_09cfffe8");
extern const char m10889d70c[] __asm__("s_0968f118");
extern const char m20889d70c[] __asm__("s_0968f130");
struct O0889d70c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889d70c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void set(int);
};
void f0889d70c(char *self, O0889d70c **pp) __asm__("FUN_0889d70c");
void f0889d70c(char *self, O0889d70c **pp)
{
    CHBTrace t(&ti0889d70c);
    O0889d70c *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889d70c);
        O0889d70c *o = *(O0889d70c **)(self + 12);
        if (o) {
            o->rel();
            *(O0889d70c **)(self + 12) = 0;
        }
        (*(P0889d70c **)(self + 8))->set(1);
    } else {
        t.info(m20889d70c);
        (*(P0889d70c **)(self + 8))->set(0);
        if (*(O0889d70c **)(self + 12)) {
            (*(O0889d70c **)(self + 12))->stop();
            (*(O0889d70c **)(self + 12))->rel();
            *(O0889d70c **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889db5c __asm__("d_09d00018");
extern const char m10889db5c[] __asm__("s_0968f284");
extern const char m20889db5c[] __asm__("s_0968f29c");
struct O0889db5c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889db5c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void set(int);
};
void f0889db5c(char *self, O0889db5c **pp) __asm__("FUN_0889db5c");
void f0889db5c(char *self, O0889db5c **pp)
{
    CHBTrace t(&ti0889db5c);
    O0889db5c *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889db5c);
        O0889db5c *o = *(O0889db5c **)(self + 12);
        if (o) {
            o->rel();
            *(O0889db5c **)(self + 12) = 0;
        }
        (*(P0889db5c **)(self + 8))->set(1);
    } else {
        t.info(m20889db5c);
        (*(P0889db5c **)(self + 8))->set(0);
        if (*(O0889db5c **)(self + 12)) {
            (*(O0889db5c **)(self + 12))->stop();
            (*(O0889db5c **)(self + 12))->rel();
            *(O0889db5c **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889e560 __asm__("d_09d00078");
extern const char m10889e560[] __asm__("s_0968f664");
extern const char m20889e560[] __asm__("s_0968f67c");
struct O0889e560 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889e560 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void set(int);
};
void f0889e560(char *self, O0889e560 **pp) __asm__("FUN_0889e560");
void f0889e560(char *self, O0889e560 **pp)
{
    CHBTrace t(&ti0889e560);
    O0889e560 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889e560);
        O0889e560 *o = *(O0889e560 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889e560 **)(self + 12) = 0;
        }
        (*(P0889e560 **)(self + 8))->set(1);
    } else {
        t.info(m20889e560);
        (*(P0889e560 **)(self + 8))->set(0);
        if (*(O0889e560 **)(self + 12)) {
            (*(O0889e560 **)(self + 12))->stop();
            (*(O0889e560 **)(self + 12))->rel();
            *(O0889e560 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889ecc8 __asm__("d_09d00090");
extern const char m10889ecc8[] __asm__("s_0968f8ac");
extern const char m20889ecc8[] __asm__("s_0968f8c4");
struct O0889ecc8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889ecc8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void set(int);
};
void f0889ecc8(char *self, O0889ecc8 **pp) __asm__("FUN_0889ecc8");
void f0889ecc8(char *self, O0889ecc8 **pp)
{
    CHBTrace t(&ti0889ecc8);
    O0889ecc8 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889ecc8);
        O0889ecc8 *o = *(O0889ecc8 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889ecc8 **)(self + 12) = 0;
        }
        (*(P0889ecc8 **)(self + 8))->set(1);
    } else {
        t.info(m20889ecc8);
        (*(P0889ecc8 **)(self + 8))->set(0);
        if (*(O0889ecc8 **)(self + 12)) {
            (*(O0889ecc8 **)(self + 12))->stop();
            (*(O0889ecc8 **)(self + 12))->rel();
            *(O0889ecc8 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889f144 __asm__("d_09d000a8");
extern const char m10889f144[] __asm__("s_0968faac");
extern const char m20889f144[] __asm__("s_0968fac4");
struct O0889f144 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889f144 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void set(int);
};
void f0889f144(char *self, O0889f144 **pp) __asm__("FUN_0889f144");
void f0889f144(char *self, O0889f144 **pp)
{
    CHBTrace t(&ti0889f144);
    O0889f144 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889f144);
        O0889f144 *o = *(O0889f144 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889f144 **)(self + 12) = 0;
        }
        (*(P0889f144 **)(self + 8))->set(1);
    } else {
        t.info(m20889f144);
        (*(P0889f144 **)(self + 8))->set(0);
        if (*(O0889f144 **)(self + 12)) {
            (*(O0889f144 **)(self + 12))->stop();
            (*(O0889f144 **)(self + 12))->rel();
            *(O0889f144 **)(self + 12) = 0;
        }
    }
}

extern const CHBTraceInfo ti0889f694 __asm__("d_09d000c0");
extern const char m10889f694[] __asm__("s_0968fccc");
extern const char m20889f694[] __asm__("s_0968fce4");
struct O0889f694 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void rel();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void stop();
};
struct P0889f694 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void set(int);
};
void f0889f694(char *self, O0889f694 **pp) __asm__("FUN_0889f694");
void f0889f694(char *self, O0889f694 **pp)
{
    CHBTrace t(&ti0889f694);
    O0889f694 *v = *pp;
    int e = v == 0;
    if (e) {
        t.info(m10889f694);
        O0889f694 *o = *(O0889f694 **)(self + 12);
        if (o) {
            o->rel();
            *(O0889f694 **)(self + 12) = 0;
        }
        (*(P0889f694 **)(self + 8))->set(1);
    } else {
        t.info(m20889f694);
        (*(P0889f694 **)(self + 8))->set(0);
        if (*(O0889f694 **)(self + 12)) {
            (*(O0889f694 **)(self + 12))->stop();
            (*(O0889f694 **)(self + 12))->rel();
            *(O0889f694 **)(self + 12) = 0;
        }
    }
}
