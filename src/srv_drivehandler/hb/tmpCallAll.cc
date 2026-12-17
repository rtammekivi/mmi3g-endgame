/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9E080443c0C1Ev=0x08043ba0 _ZN9E080443c0D1Ev=0x08043bb6 _ZN9E0804d55cC1Ev=0x0804cb74 _ZN9E0804d55cD1Ev=0x08043f44 _ZN9E0804d880C1Ev=0x0804cb8a _ZN9E0804d880D1Ev=0x08043e14 _ZN9E08053facC1Ev=0x0805394c _ZN9E08053facD1Ev=0x08053962 _ZN9E0805ab68C1Ev=0x0805a794 _ZN9E0805ab68D1Ev=0x0805a7c4 _ZN9E0806b994C1Ev=0x0806a840 _ZN9E0806b994D1Ev=0x0806a72c _ZN9E0806c1b4C1Ev=0x0806a76c _ZN9E0806c1b4D1Ev=0x0806a782 */



struct E080443c0 {
    E080443c0();
    ~E080443c0();
    char m_d[8];
};

int mid080443c0(void *self, E080443c0 *) __asm__("FUN_0804434c");

int f080443c0(void *self) __asm__("FUN_080443c0");

int f080443c0(void *self)
{
    E080443c0 tmp;
    return mid080443c0(self, &tmp);
}

struct E0804d55c {
    E0804d55c();
    ~E0804d55c();
    char m_d[8];
};

int mid0804d55c(void *self, E0804d55c *) __asm__("FUN_0804d4e8");

int f0804d55c(void *self) __asm__("FUN_0804d55c");

int f0804d55c(void *self)
{
    E0804d55c tmp;
    return mid0804d55c(self, &tmp);
}

struct E0804d880 {
    E0804d880();
    ~E0804d880();
    char m_d[8];
};

int mid0804d880(void *self, E0804d880 *) __asm__("FUN_0804d80c");

int f0804d880(void *self) __asm__("FUN_0804d880");

int f0804d880(void *self)
{
    E0804d880 tmp;
    return mid0804d880(self, &tmp);
}

struct E08053fac {
    E08053fac();
    ~E08053fac();
    char m_d[8];
};

int mid08053fac(void *self, E08053fac *) __asm__("FUN_08053f38");

int f08053fac(void *self) __asm__("FUN_08053fac");

int f08053fac(void *self)
{
    E08053fac tmp;
    return mid08053fac(self, &tmp);
}

struct E0805ab68 {
    E0805ab68();
    ~E0805ab68();
    char m_d[24];
};

void mid0805ab68(void *self, int, E0805ab68 *) __asm__("FUN_0805aae8");

void f0805ab68(void *self) __asm__("FUN_0805ab68");

void f0805ab68(void *self)
{
    E0805ab68 tmp;
    mid0805ab68(self, 0, &tmp);
}

struct E0806b994 {
    E0806b994();
    ~E0806b994();
    char m_d[16];
};

void mid0806b994(void *self, int, E0806b994 *) __asm__("FUN_0806b910");

void f0806b994(void *self) __asm__("FUN_0806b994");

void f0806b994(void *self)
{
    E0806b994 tmp;
    mid0806b994(self, 0, &tmp);
}

struct E0806c1b4 {
    E0806c1b4();
    ~E0806c1b4();
    char m_d[8];
};

int mid0806c1b4(void *self, E0806c1b4 *) __asm__("FUN_0806c140");

int f0806c1b4(void *self) __asm__("FUN_0806c1b4");

int f0806c1b4(void *self)
{
    E0806c1b4 tmp;
    return mid0806c1b4(self, &tmp);
}
