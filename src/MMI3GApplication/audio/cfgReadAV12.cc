/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9S08425208C1Ev=0x0807dd08 _ZN9S08425208D1Ev=0x0807d524 _ZN9S08425464C1Ev=0x08424b64 */
#include "CHBTrace.h"

void getv(const char *a, const char *b, int *out) __asm__("FUN_0807c07c");

extern const CHBTraceInfo ti08424e94 __asm__("d_09cdb918");
extern char oa08424e94[] __asm__("d_09cdb8fc");
extern char ob08424e94[] __asm__("d_09cdb8ec");
extern const char str08424e94[] __asm__("s_0950f4f4");
char *look08424e94(const char *s) __asm__("FUN_08477f60");
void set08424e94(char *o, int x) __asm__("FUN_08478068");
void fin08424e94(char *o) __asm__("FUN_08477fa4");
char *f08424e94(char *self) __asm__("FUN_08424e94");

char *f08424e94(char *self)
{
    CHBTrace trace(&ti08424e94);
    int v = -1;
    getv(oa08424e94, ob08424e94, &v);
    char *o = look08424e94(str08424e94);
    if (o) {
        set08424e94(o, v > 0);
        fin08424e94(o);
    }
    return self;
}

extern const CHBTraceInfo ti08425098 __asm__("d_09cdb918");
extern char oa08425098[] __asm__("d_09cdb848");
extern char ob08425098[] __asm__("d_09cdb838");
extern const char str08425098[] __asm__("s_0950f4f4");
char *look08425098(const char *s) __asm__("FUN_08477f60");
void set08425098(char *o, int x) __asm__("FUN_084780dc");
void fin08425098(char *o) __asm__("FUN_08477fa4");
char *f08425098(char *self) __asm__("FUN_08425098");

char *f08425098(char *self)
{
    CHBTrace trace(&ti08425098);
    int v = -1;
    getv(oa08425098, ob08425098, &v);
    char *o = look08425098(str08425098);
    if (o) {
        set08425098(o, v > 0);
        fin08425098(o);
    }
    return self;
}

extern const CHBTraceInfo ti084252a0 __asm__("d_09cdb918");
extern char oa084252a0[] __asm__("d_09cdb7a8");
extern char ob084252a0[] __asm__("d_09cdb798");
extern const char str084252a0[] __asm__("s_0950f4f4");
char *look084252a0(const char *s) __asm__("FUN_08477f60");
void set084252a0(char *o, int x) __asm__("FUN_08478220");
void fin084252a0(char *o) __asm__("FUN_08477fa4");
char *f084252a0(char *self) __asm__("FUN_084252a0");

char *f084252a0(char *self)
{
    CHBTrace trace(&ti084252a0);
    int v = -1;
    getv(oa084252a0, ob084252a0, &v);
    char *o = look084252a0(str084252a0);
    if (o) {
        set084252a0(o, (unsigned char)v);
        fin084252a0(o);
    }
    return self;
}

extern const CHBTraceInfo ti08425324 __asm__("d_09cdb918");
extern char oa08425324[] __asm__("d_09cdb77c");
extern char ob08425324[] __asm__("d_09cdb76c");
extern const char str08425324[] __asm__("s_0950f4f4");
char *look08425324(const char *s) __asm__("FUN_08477f60");
void set08425324(char *o, int x) __asm__("FUN_08478258");
void fin08425324(char *o) __asm__("FUN_08477fa4");
char *f08425324(char *self) __asm__("FUN_08425324");

char *f08425324(char *self)
{
    CHBTrace trace(&ti08425324);
    int v = -1;
    getv(oa08425324, ob08425324, &v);
    char *o = look08425324(str08425324);
    if (o) {
        set08425324(o, (unsigned char)v);
        fin08425324(o);
    }
    return self;
}

extern const CHBTraceInfo ti084255e4 __asm__("d_09cdb918");
extern char oa084255e4[] __asm__("d_09cdb6e8");
extern char ob084255e4[] __asm__("d_09cdb6d8");
extern const char str084255e4[] __asm__("s_0950f4f4");
char *look084255e4(const char *s) __asm__("FUN_08477f60");
void set084255e4(char *o, int x) __asm__("FUN_0847833c");
void fin084255e4(char *o) __asm__("FUN_08477fa4");
char *f084255e4(char *self) __asm__("FUN_084255e4");

char *f084255e4(char *self)
{
    CHBTrace trace(&ti084255e4);
    int v = -1;
    getv(oa084255e4, ob084255e4, &v);
    char *o = look084255e4(str084255e4);
    if (o) {
        set084255e4(o, v > 0);
        fin084255e4(o);
    }
    return self;
}

extern const CHBTraceInfo ti0842511c __asm__("d_09cdb918");
extern const char str0842511c[] __asm__("s_0950f4f4");
char *look0842511c(const char *s) __asm__("FUN_08477f60");
void op0842511c(char *o) __asm__("FUN_08478114");
void fin0842511c(char *o) __asm__("FUN_08477fa4");
char *f0842511c(char *self) __asm__("FUN_0842511c");

char *f0842511c(char *self)
{
    CHBTrace trace(&ti0842511c);
    char *o = look0842511c(str0842511c);
    if (o) {
        op0842511c(o);
        fin0842511c(o);
    }
    return self;
}

extern const CHBTraceInfo ti08425180 __asm__("d_09cdb918");
extern char oa08425180[] __asm__("d_09cdb800");
extern char ob08425180[] __asm__("d_09cdb7f0");
extern const char str08425180[] __asm__("s_0950f4f4");
char *look08425180(const char *s) __asm__("FUN_08477f60");
void set08425180(char *o, const unsigned char &x) __asm__("FUN_084781e8");
void fin08425180(char *o) __asm__("FUN_08477fa4");
char *f08425180(char *self) __asm__("FUN_08425180");

char *f08425180(char *self)
{
    CHBTrace trace(&ti08425180);
    int v = -1;
    getv(oa08425180, ob08425180, &v);
    char *o = look08425180(str08425180);
    if (o) {
        set08425180(o, (unsigned char)v);
        fin08425180(o);
    }
    return self;
}

class S08425208 {
public:
    S08425208();
    ~S08425208();
    char m[24];
};
void gets08425208(const char *a, const char *b, S08425208 *out) __asm__("FUN_0807c0dc");
extern const CHBTraceInfo ti08425208 __asm__("d_09cdb918");
extern char oa08425208[] __asm__("d_09cdb7d4");
extern char ob08425208[] __asm__("d_09cdb7c4");
extern const char str08425208[] __asm__("s_0950f4f4");
char *look08425208(const char *s) __asm__("FUN_08477f60");
void set08425208(char *o, const S08425208 &x) __asm__("FUN_084781a4");
void fin08425208(char *o) __asm__("FUN_08477fa4");
char *f08425208(char *self) __asm__("FUN_08425208");

char *f08425208(char *self)
{
    CHBTrace trace(&ti08425208);
    S08425208 s;
    gets08425208(oa08425208, ob08425208, &s);
    char *o = look08425208(str08425208);
    if (o) {
        set08425208(o, s);
        fin08425208(o);
    }
    return self;
}

extern const CHBTraceInfo ti08425554 __asm__("d_09cdb918");
extern char oa08425554[] __asm__("d_09cdb6bc");
extern char ob08425554[] __asm__("d_09cdb6ac");
extern const char str08425554[] __asm__("s_0950f4f4");
char *look08425554(const char *s) __asm__("FUN_08477f60");
void set08425554(char *o, const int &x) __asm__("FUN_08478304");
void fin08425554(char *o) __asm__("FUN_08477fa4");
char *f08425554(char *self) __asm__("FUN_08425554");

char *f08425554(char *self)
{
    CHBTrace trace(&ti08425554);
    int v = -1;
    getv(oa08425554, ob08425554, &v);
    char *o = look08425554(str08425554);
    if (o) {
        int b = v != 0;
        set08425554(o, b);
        fin08425554(o);
    }
    return self;
}

extern const CHBTraceInfo ti08424f18 __asm__("d_09cdb918");
extern char oa08424f18[] __asm__("d_09cdb8d0");
extern char ob08424f18[] __asm__("d_09cdb8b0");
extern char oc08424f18[] __asm__("d_09cdb8c0");
extern const char str08424f18[] __asm__("s_0950f4f4");
char *look08424f18(const char *s) __asm__("FUN_08477f60");
int conv08424f18(const unsigned char &c) __asm__("FUN_08473c84");
void set08424f18(char *o, int a, const int &b) __asm__("FUN_08478164");
void fin08424f18(char *o) __asm__("FUN_08477fa4");
char *f08424f18(char *self) __asm__("FUN_08424f18");

char *f08424f18(char *self)
{
    CHBTrace trace(&ti08424f18);
    int a = -1;
    int b = -1;
    getv(oa08424f18, ob08424f18, &a);
    getv(oa08424f18, oc08424f18, &b);
    char *o = look08424f18(str08424f18);
    if (o) {
        set08424f18(o, b, conv08424f18((unsigned char)a));
        fin08424f18(o);
    }
    return self;
}

extern const CHBTraceInfo ti08424fc4 __asm__("d_09cdb918");
extern char oa08424fc4[] __asm__("d_09cdb894");
extern char ob08424fc4[] __asm__("d_09cdb884");
extern char oc08424fc4[] __asm__("d_09cdb874");
extern char od08424fc4[] __asm__("d_09cdb864");
extern const char str08424fc4[] __asm__("s_0950f4f4");
enum E08424fc4 { E08424fc4_0, E08424fc4_1, E08424fc4_2 };
char *look08424fc4(const char *s) __asm__("FUN_08477f60");
void set08424fc4(char *o, bool on, const E08424fc4 &e) __asm__("FUN_0847809c");
void fin08424fc4(char *o) __asm__("FUN_08477fa4");
char *f08424fc4(char *self) __asm__("FUN_08424fc4");

char *f08424fc4(char *self)
{
    CHBTrace trace(&ti08424fc4);
    char *ret = self;
    int a = -1;
    int b = -1;
    int c = -1;
    getv(oa08424fc4, ob08424fc4, &a);
    getv(oa08424fc4, oc08424fc4, &b);
    getv(oa08424fc4, od08424fc4, &c);
    char *o = look08424fc4(str08424fc4);
    if (o) {
        if (b == 1)
            set08424fc4(o, a > 0, E08424fc4_1);
        else if (b == 2)
            set08424fc4(o, a > 0, E08424fc4_2);
        else
            ret = (char *)-1;
        fin08424fc4(o);
    }
    return ret;
}

extern const CHBTraceInfo ti084253a8 __asm__("d_09cdb918");
extern char oa084253a8[] __asm__("d_09cdb750");
extern char ob084253a8[] __asm__("d_09cdb740");
extern const char str084253a8[] __asm__("s_0950f4f4");
enum E084253a8 { E084253a8_0, E084253a8_1, E084253a8_2 };
char *look084253a8(const char *s) __asm__("FUN_08477f60");
void set084253a8(char *o, const E084253a8 &e) __asm__("FUN_08478290");
void fin084253a8(char *o) __asm__("FUN_08477fa4");
char *f084253a8(char *self) __asm__("FUN_084253a8");

char *f084253a8(char *self)
{
    CHBTrace trace(&ti084253a8);
    char *ret = self;
    int a = -1;
    getv(oa084253a8, ob084253a8, &a);
    char *o = look084253a8(str084253a8);
    if (o) {
        if (a == 1)
            set084253a8(o, E084253a8_1);
        else if (a == 0)
            set084253a8(o, E084253a8_0);
        else if (a == 2)
            set084253a8(o, E084253a8_2);
        else
            ret = (char *)-1;
        fin084253a8(o);
    }
    return ret;
}

extern const CHBTraceInfo ti08425464 __asm__("d_09cdb918");
extern char oa08425464[] __asm__("d_09cdb724");
extern char ob08425464[] __asm__("d_09cdb714");
extern char oc08425464[] __asm__("d_09cdb704");
extern const char str08425464[] __asm__("s_0950f4f4");
struct S08425464 {
    S08425464();
    int m_0, m_4;
};
char *look08425464(const char *s) __asm__("FUN_08477f60");
void set08425464(char *o, const S08425464 &s) __asm__("FUN_084782c8");
void fin08425464(char *o) __asm__("FUN_08477fa4");
char *f08425464(char *self) __asm__("FUN_08425464");

char *f08425464(char *self)
{
    CHBTrace trace(&ti08425464);
    char *ret = self;
    int a = -1;
    int b = -1;
    getv(oa08425464, ob08425464, &a);
    getv(oa08425464, oc08425464, &b);
    S08425464 s;
    s.m_4 = 255;
    s.m_0 = 255;
    if (b == 0)
        s.m_4 = 0;
    else if (b == 1)
        s.m_4 = 0;
    else
        ret = (char *)-1;
    if (ret != (char *)-1) {
        if (a == 0)
            s.m_0 = 0;
        else if (a == 1)
            s.m_0 = 1;
        else if (a == 2)
            s.m_0 = 2;
        else
            ret = (char *)-1;
    }
    if (ret != (char *)-1) {
        char *o = look08425464(str08425464);
        if (o) {
            set08425464(o, s);
            fin08425464(o);
        }
    }
    return ret;
}
