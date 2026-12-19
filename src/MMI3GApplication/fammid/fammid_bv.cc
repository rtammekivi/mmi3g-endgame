/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9T08441bbcC1Ev=0x0807dd08 _ZN9T08441bbcD1Ev=0x0807d524 _ZN9U08441bbcC1Eii=0x08084d62 _ZN9U08441bbcD1Ev=0x08084da2 _ZN9T08441c50C1Ev=0x0807dd08 _ZN9T08441c50D1Ev=0x0807d524 _ZN9U08441c50C1Eii=0x08084d62 _ZN9U08441c50D1Ev=0x08084da2 _ZN9T08441ce4C1Ev=0x0807dd08 _ZN9T08441ce4D1Ev=0x0807d524 _ZN9U08441ce4C1Eii=0x08084d62 _ZN9U08441ce4D1Ev=0x08084da2 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T08441bbc {
    T08441bbc();
    ~T08441bbc();
    int v[6];
};
struct U08441bbc {
    U08441bbc(int a, int b);
    ~U08441bbc();
    int v[2];
};
int lk08441bbc(char *p) __asm__("FUN_0807d6b4");
int fill08441bbc(int *p, char *self) __asm__("FUN_08441ba0");
int g08441bbc(int h, int a, const U08441bbc &u, const T08441bbc &t, const int &x, const int &y) __asm__("FUN_08523a8c");
void f08441bbc(char *self) __asm__("FUN_08441bbc");
void f08441bbc(char *self)
{
    lk08441bbc(self + 72);
    if (*(int *)(self + 12)) {
        T08441bbc t;
        fill08441bbc(&t.v[1], self);
        g08441bbc(*(int *)(self + 12), 1, U08441bbc(1, 0), t, 1, 4);
    }
}

struct T08441c50 {
    T08441c50();
    ~T08441c50();
    int v[6];
};
struct U08441c50 {
    U08441c50(int a, int b);
    ~U08441c50();
    int v[2];
};
int lk08441c50(char *p) __asm__("FUN_0807d6b4");
int fill08441c50(int *p, char *self) __asm__("FUN_08441ba0");
int g08441c50(int h, int a, const U08441c50 &u, const T08441c50 &t, const int &x, const int &y) __asm__("FUN_08523a8c");
void f08441c50(char *self) __asm__("FUN_08441c50");
void f08441c50(char *self)
{
    lk08441c50(self + 48);
    if (*(int *)(self + 12)) {
        T08441c50 t;
        fill08441c50(&t.v[1], self);
        g08441c50(*(int *)(self + 12), 1, U08441c50(1, 0), t, 1, 4);
    }
}

struct T08441ce4 {
    T08441ce4();
    ~T08441ce4();
    int v[6];
};
struct U08441ce4 {
    U08441ce4(int a, int b);
    ~U08441ce4();
    int v[2];
};
int lk08441ce4(char *p) __asm__("FUN_0807d6b4");
int fill08441ce4(int *p, char *self) __asm__("FUN_08441ba0");
int g08441ce4(int h, int a, const U08441ce4 &u, const T08441ce4 &t, const int &x, const int &y) __asm__("FUN_08523a8c");
void f08441ce4(char *self) __asm__("FUN_08441ce4");
void f08441ce4(char *self)
{
    lk08441ce4(self + 24);
    if (*(int *)(self + 12)) {
        T08441ce4 t;
        fill08441ce4(&t.v[1], self);
        g08441ce4(*(int *)(self + 12), 1, U08441ce4(1, 0), t, 1, 4);
    }
}
