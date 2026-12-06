/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class Singleton {
public:
    virtual ~Singleton();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void call08f8d5fc(int a, int b, int c, int d, int e0, int e1);
    virtual void slot7();
    virtual void slot8();
    virtual void call08f8d6ac(int a, int b, int c, int d);
    virtual void call08f8d6ec(int a, int b, int c, int d, int e0, int e1, int e2, int e3);
    virtual void call08f8d73c(int a, int b, int c, int d, int e0, int e1, int e2);
    virtual int call08f8d788(int a, int b, int c, int d);
    virtual void slot13();
    virtual void slot14();
    virtual int call08f8d82c(int a, int b, int c, int d);
    virtual void call08f8d870(int a, int b, int c, int d, int e0, int e1, int e2, int e3);
    virtual void call08f8d8c4(int a, int b, int c, int d, int e0, int e1, int e2, int e3, int e4, int e5);
    virtual void call08f8d920(int a, int b, int c, int d, int e0);
    virtual void call08f8d968(int a, int b, int c, int d, int e0, int e1, int e2);
    virtual void call08f8d9b8(int a, int b, int c, int d, int e0, int e1, int e2, int e3);
    virtual void call08f8da0c(int a, int b, int c, int d, int e0, int e1, int e2);
    virtual void call08f8da5c(int a, int b, int c, int d, int e0, int e1);
    virtual void call08f8daa8(int a, int b, int c, int d, int e0, int e1);
    virtual void slot24();
    virtual void slot25();
    virtual int call08f8db58(int a, int b, int c, int d, int e0, int e1, int e2);
};

class Singleton2 {
public:
    virtual int call08f8dce4(int a, int b, int c, int d, int e0, int e1, int e2);
};

Singleton *getSingleton() __asm__("FUN_083a7e54");

void f08f8d5fc(int a, int b, int c, int d, int e0, int e1) __asm__("FUN_08f8d5fc");

void f08f8d5fc(int a, int b, int c, int d, int e0, int e1)
{
    getSingleton()->call08f8d5fc(a, b, c, d, e0, e1);
}

void f08f8d6ac(int a, int b, int c, int d) __asm__("FUN_08f8d6ac");

void f08f8d6ac(int a, int b, int c, int d)
{
    getSingleton()->call08f8d6ac(a, b, c, d);
}

void f08f8d6ec(int a, int b, int c, int d, int e0, int e1, int e2, int e3) __asm__("FUN_08f8d6ec");

void f08f8d6ec(int a, int b, int c, int d, int e0, int e1, int e2, int e3)
{
    getSingleton()->call08f8d6ec(a, b, c, d, e0, e1, e2, e3);
}

void f08f8d73c(int a, int b, int c, int d, int e0, int e1, int e2) __asm__("FUN_08f8d73c");

void f08f8d73c(int a, int b, int c, int d, int e0, int e1, int e2)
{
    getSingleton()->call08f8d73c(a, b, c, d, e0, e1, e2);
}

int f08f8d788(int a, int b, int c, int d) __asm__("FUN_08f8d788");

int f08f8d788(int a, int b, int c, int d)
{
    return getSingleton()->call08f8d788(a, b, c, d);
}

int f08f8d82c(int a, int b, int c, int d) __asm__("FUN_08f8d82c");

int f08f8d82c(int a, int b, int c, int d)
{
    return getSingleton()->call08f8d82c(a, b, c, d);
}

void f08f8d870(int a, int b, int c, int d, int e0, int e1, int e2, int e3) __asm__("FUN_08f8d870");

void f08f8d870(int a, int b, int c, int d, int e0, int e1, int e2, int e3)
{
    getSingleton()->call08f8d870(a, b, c, d, e0, e1, e2, e3);
}

void f08f8d8c4(int a, int b, int c, int d, int e0, int e1, int e2, int e3, int e4, int e5) __asm__("FUN_08f8d8c4");

void f08f8d8c4(int a, int b, int c, int d, int e0, int e1, int e2, int e3, int e4, int e5)
{
    getSingleton()->call08f8d8c4(a, b, c, d, e0, e1, e2, e3, e4, e5);
}

void f08f8d920(int a, int b, int c, int d, int e0) __asm__("FUN_08f8d920");

void f08f8d920(int a, int b, int c, int d, int e0)
{
    getSingleton()->call08f8d920(a, b, c, d, e0);
}

void f08f8d968(int a, int b, int c, int d, int e0, int e1, int e2) __asm__("FUN_08f8d968");

void f08f8d968(int a, int b, int c, int d, int e0, int e1, int e2)
{
    getSingleton()->call08f8d968(a, b, c, d, e0, e1, e2);
}

void f08f8d9b8(int a, int b, int c, int d, int e0, int e1, int e2, int e3) __asm__("FUN_08f8d9b8");

void f08f8d9b8(int a, int b, int c, int d, int e0, int e1, int e2, int e3)
{
    getSingleton()->call08f8d9b8(a, b, c, d, e0, e1, e2, e3);
}

void f08f8da0c(int a, int b, int c, int d, int e0, int e1, int e2) __asm__("FUN_08f8da0c");

void f08f8da0c(int a, int b, int c, int d, int e0, int e1, int e2)
{
    getSingleton()->call08f8da0c(a, b, c, d, e0, e1, e2);
}

void f08f8da5c(int a, int b, int c, int d, int e0, int e1) __asm__("FUN_08f8da5c");

void f08f8da5c(int a, int b, int c, int d, int e0, int e1)
{
    getSingleton()->call08f8da5c(a, b, c, d, e0, e1);
}

void f08f8daa8(int a, int b, int c, int d, int e0, int e1) __asm__("FUN_08f8daa8");

void f08f8daa8(int a, int b, int c, int d, int e0, int e1)
{
    getSingleton()->call08f8daa8(a, b, c, d, e0, e1);
}

int f08f8db58(int a, int b, int c, int d, int e0, int e1, int e2) __asm__("FUN_08f8db58");

int f08f8db58(int a, int b, int c, int d, int e0, int e1, int e2)
{
    return getSingleton()->call08f8db58(a, b, c, d, e0, e1, e2);
}

Singleton2 *getSingleton2() __asm__("FUN_083a7e34");
int f08f8dce4(int a, int b, int c, int d, int e0, int e1, int e2) __asm__("FUN_08f8dce4");

int f08f8dce4(int a, int b, int c, int d, int e0, int e1, int e2)
{
    return getSingleton2()->call08f8dce4(a, b, c, d, e0, e1, e2);
}
