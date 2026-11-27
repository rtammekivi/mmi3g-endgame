/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strcpy=0x08044fb8 */
extern "C" char *strcpy(char *d, const char *s);

struct gl_Msg {
    int id;
    union {
        char name[28];
        int w[7];
    };
    int b;
    int c;
};

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int v8();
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
    virtual int send(gl_Msg *m);
};

struct gl_Src {
    virtual void d1();
    virtual void d0();
    virtual gl_Sink *get();
};

struct gl_Base {
    virtual void d1();
};

struct gl_Cmd : gl_Base, gl_Src {
    int v;
};

struct gl_Raw {
    void *vt;
    void *vt2;
    int v;
};

int gl_busy(int v) __asm__("FUN_082092c0");

__asm__(".set gl_vt_b9d4, 0x082bb9d4");
extern char gl_vt_b9d4[];

void gl_cmd_ctor2(gl_Raw *p, int v) __asm__("FUN_08206aa0");

void gl_cmd_ctor(gl_Raw *p, int v) __asm__("FUN_08206ac0");

int gl_cmd_open(gl_Cmd *p, const char *name, int b, int c) __asm__("FUN_08206ae0");

int gl_cmd_1(gl_Cmd *p) __asm__("FUN_08206b80");
int gl_cmd_1(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 1;
    return p->get()->send(&m);
}

int gl_cmd_2(gl_Cmd *p) __asm__("FUN_08206bc0");
int gl_cmd_2(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 2;
    return p->get()->send(&m);
}

int gl_cmd_3(gl_Cmd *p) __asm__("FUN_08206c00");
int gl_cmd_3(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 3;
    return p->get()->send(&m);
}

int gl_cmd_4(gl_Cmd *p) __asm__("FUN_08206c40");
int gl_cmd_4(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 4;
    return p->get()->send(&m);
}

int gl_cmd_5(gl_Cmd *p) __asm__("FUN_08206c80");
int gl_cmd_5(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 5;
    return p->get()->send(&m);
}

int gl_cmd_6(gl_Cmd *p) __asm__("FUN_08206cc0");
int gl_cmd_6(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 6;
    return p->get()->send(&m);
}

int gl_cmd_7(gl_Cmd *p, int a) __asm__("FUN_08206d00");
int gl_cmd_7(gl_Cmd *p, int a)
{
    gl_Msg m;
    m.id = 7;
    m.w[0] = a;
    return p->get()->send(&m);
}

int gl_cmd_8(gl_Cmd *p, int a, int b) __asm__("FUN_08206d40");
int gl_cmd_8(gl_Cmd *p, int a, int b)
{
    gl_Msg m;
    m.id = 8;
    m.w[0] = a;
    m.w[1] = b;
    return p->get()->send(&m);
}

int gl_cmd_9(gl_Cmd *p) __asm__("FUN_08206d80");
int gl_cmd_9(gl_Cmd *p)
{
    gl_Msg m;
    m.id = 9;
    return p->get()->send(&m);
}
