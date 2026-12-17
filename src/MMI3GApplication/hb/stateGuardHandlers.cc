/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void fire08dd362c(void *o, unsigned id, int v) __asm__("FUN_08dd362c");
void fire08769cf8(void *o, unsigned id, int v) __asm__("FUN_08769cf8");
void sync086cf4c0(void *o) __asm__("FUN_086cf4c0");
void set09124d54(void *o, int v) __asm__("FUN_09124d54");
void fire08fb71d8(void *o, unsigned id, int v) __asm__("FUN_08fb71d8");
void fire091c7a8c(void *o, unsigned id, int v) __asm__("FUN_091c7a8c");
void go08883070(void *o) __asm__("FUN_08883070");
void go08634ea0(void *o) __asm__("FUN_08634ea0");

static inline void vcall(void *p, int slot) { ((void (**)(void *))*(char **)p)[slot](p); }

struct S086a4db0 {
    char m_pad[48];
    char m_obj[56];
    void *m_104;
    char m_pad2[8];
    int m_116;
    int m_120;
    void h(const int &a, const int &st) __asm__("FUN_086a4db0");
};

void S086a4db0::h(const int &a, const int &st)
{
    if (st == 2) {
        m_120 = a;
        fire08769cf8(m_obj, 0xc0000008, 0);
        if (!m_116) {
            m_116 = 1;
            void *p = m_104;
            ((void (**)(void *))(*(char **)p + 64))[5](p);
        }
    }
}

struct S086b1c2c {
    char m_pad[32];
    char m_obj[168];
    int m_200;
    char m_pad2[24];
    int m_228;
    void h(const int &a, const int &st) __asm__("FUN_086b1c2c");
};

void S086b1c2c::h(const int &a, const int &st)
{
    if (st == 2) {
        m_228 = a;
        fire08769cf8(m_obj, 0xc0000008, 0);
        if (!m_200)
            vcall(this, 2);
    }
}

struct S086cf480 {
    char m_pad[64];
    char m_obj[52];
    int m_x;
    void h(const int &a, const int &st) __asm__("FUN_086cf480");
};

void S086cf480::h(const int &a, const int &st)
{
    if (st == 2) {
        int c = a == 1 || a == 3;
        if (c) {
            m_x = 0;
            fire08dd362c(m_obj, 0xc0000000, 0);
        }
    }
}

struct S086cf5a8 {
    char m_pad[36];
    char m_obj[64];
    void *m_100;
    char m_pad2[4];
    int m_108;
    int m_112;
    void h(const int &a, const int &st) __asm__("FUN_086cf5a8");
};

void S086cf5a8::h(const int &a, const int &st)
{
    if (st == 2) {
        m_112 = a;
        fire08769cf8(m_obj, 0xc0000008, 0);
        if (!m_108) {
            m_108 = 1;
            sync086cf4c0(this);
            vcall(m_100, 2);
        }
    }
}

struct S0887c8bc {
    char m_pad[20];
    char m_obj[4];
    void h(const int &a, const int &st) __asm__("FUN_0887c8bc");
};

void S0887c8bc::h(const int &a, const int &st)
{
    if (st == 2)
        set09124d54(m_obj, a);
}

struct S088a0b0c {
    char m_pad[0x134];
    char m_a[0x54];
    char m_b[0x400];
    char m_c[4];
    void h(const int &a, const int &st) __asm__("FUN_088a0b0c");
};

void S088a0b0c::h(const int &a, const int &st)
{
    if (st == 2 && a == 1) {
        fire08fb71d8(m_b, 0xc0000001, 1);
        fire091c7a8c(m_a, 0x80000000, 1);
        go08883070(m_c);
    }
}

struct S0869a560 {
    char m_pad[64];
    char m_obj[48];
    int m_x;
    void h(const int &a, const int &st) __asm__("FUN_0869a560");
};

void S0869a560::h(const int &a, const int &st)
{
    if (st == 2) {
        int c = a == 1 || a == 3;
        if (c) {
            m_x = 0;
            fire08dd362c(m_obj, 0xc0000000, 0);
        }
    }
}

struct S086a4e04 {
    char m_pad[76];
    char m_obj[48];
    int m_x;
    void h(const int &a, const int &st) __asm__("FUN_086a4e04");
};

void S086a4e04::h(const int &a, const int &st)
{
    if (st == 2) {
        int c = a == 1 || a == 3;
        if (c) {
            m_x = 0;
            fire08dd362c(m_obj, 0xc0000000, 0);
        }
    }
}

struct S0869a504 {
    char m_pad[36];
    char m_obj[64];
    void *m_100;
    int m_104;
    int m_108;
    void h(const int &a, const int &st) __asm__("FUN_0869a504");
};

void S0869a504::h(const int &a, const int &st)
{
    if (st == 2) {
        m_108 = a;
        fire08769cf8(m_obj, 0xc0000008, 0);
        if (!m_104) {
            m_104 = 1;
            go08634ea0(m_100);
        }
    }
}

void g092112c4(void *o, int v) __asm__("FUN_09211200");

struct S092112c4 {
    void h(const int &a, const int &st) __asm__("FUN_092112c4");
};

void S092112c4::h(const int &a, const int &st)
{
    if (st == 2) {
        switch (a) {
        case 0:
            g092112c4(this, 0);
            break;
        case 1:
            g092112c4(this, 1);
            break;
        case 2:
            g092112c4(this, 2);
            break;
        case 3:
            g092112c4(this, 3);
            break;
        case 4:
            g092112c4(this, 4);
            break;
        case 5:
            g092112c4(this, 5);
            break;
        case 6:
            g092112c4(this, 6);
            break;
        case 7:
            g092112c4(this, 7);
            break;
        case 8:
            g092112c4(this, 8);
            break;
        case 9:
            g092112c4(this, 9);
            break;
        case 10:
            g092112c4(this, 10);
            break;
        }
    }
}

void g09211430(void *o, int v) __asm__("FUN_0921136c");

struct S09211430 {
    void h(const int &a, const int &st) __asm__("FUN_09211430");
};

void S09211430::h(const int &a, const int &st)
{
    if (st == 2) {
        switch (a) {
        case 0:
            g09211430(this, 0);
            break;
        case 1:
            g09211430(this, 1);
            break;
        case 2:
            g09211430(this, 2);
            break;
        case 3:
            g09211430(this, 3);
            break;
        }
    }
}

void g09211538(void *o, int v) __asm__("FUN_09211488");

struct S09211538 {
    void h(const int &a, const int &st) __asm__("FUN_09211538");
};

void S09211538::h(const int &a, const int &st)
{
    if (st == 2) {
        switch (a) {
        case 0:
            g09211538(this, 0);
            break;
        case 1:
            g09211538(this, 1);
            break;
        case 2:
            g09211538(this, 2);
            break;
        case 3:
            g09211538(this, 3);
            break;
        case 4:
            g09211538(this, 4);
            break;
        }
    }
}
