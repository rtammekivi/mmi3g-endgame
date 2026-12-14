/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringpLEPKc=0x08078aec */
#include "CHBTrace.h"
#include "CHBString.h"
#define S(x) ((const char *)(x))
extern "C" int freeMsg(void *msg) __asm__("FUN_0804ad68");
static inline CHBString addStr(const CHBString &a, const char *b) { CHBString r(a); r += b; return r; }
extern const CHBTraceInfo tr09235318 __asm__("d_09d835a8");
class P09235318 {
public:
    int run(void *cb) __asm__("FUN_09235318");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09235318::run(void *cb)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tr09235318);
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecd5c));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09235650 __asm__("d_09d835a8");
class P09235650 {
public:
    int run(void *cb) __asm__("FUN_09235650");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09235650::run(void *cb)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tr09235650);
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecf8c));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09235784 __asm__("d_09d835a8");
class P09235784 {
public:
    int run(void *cb) __asm__("FUN_09235784");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09235784::run(void *cb)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tr09235784);
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecf80));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09235cd0 __asm__("d_09d835a8");
class P09235cd0 {
public:
    int run(void *cb) __asm__("FUN_09235cd0");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09235cd0::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09235cd0);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecd6c));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09235e18 __asm__("d_09d835a8");
class P09235e18 {
public:
    int run(void *cb) __asm__("FUN_09235e18");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09235e18::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09235e18);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecd74));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09235fd8 __asm__("d_09d835a8");
class P09235fd8 {
public:
    int run(void *cb) __asm__("FUN_09235fd8");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09235fd8::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09235fd8);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecd88));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09236358 __asm__("d_09d835a8");
class P09236358 {
public:
    int run(void *cb) __asm__("FUN_09236358");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09236358::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09236358);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecd9c));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr0923715c __asm__("d_09d835a8");
class P0923715c {
public:
    int run(void *cb) __asm__("FUN_0923715c");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P0923715c::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr0923715c);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecdf0));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09237364 __asm__("d_09d835a8");
class P09237364 {
public:
    int run(void *cb) __asm__("FUN_09237364");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09237364::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09237364);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece00));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09237544 __asm__("d_09d835a8");
class P09237544 {
public:
    int run(void *cb) __asm__("FUN_09237544");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09237544::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09237544);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece10));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99edbdc));
            ok = 0;
        }
    } else {
        trace.error(S(0x99edc20));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr092377ac __asm__("d_09d835a8");
class P092377ac {
public:
    int run(void *cb) __asm__("FUN_092377ac");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P092377ac::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr092377ac);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecf38));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99edd3c));
            ok = 0;
        }
    } else {
        trace.error(S(0x99edd80));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr092379d8 __asm__("d_09d835a8");
class P092379d8 {
public:
    int run(void *cb) __asm__("FUN_092379d8");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P092379d8::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr092379d8);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece24));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99ede8c));
            ok = 0;
        }
    } else {
        trace.error(S(0x99edec8));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09237ae0 __asm__("d_09d835a8");
void FUN_09237ae0(void *self, void *p, int *err, int cb) __asm__("FUN_09237ae0");
void FUN_09237ae0(void *self, void *p, int *err, int cb)
{
    int ok = 1;
    CHBTrace trace(&tr09237ae0);
    if (err && *err != 4)
        ok = (*(int (**)(void *, int *))(*(char **)self + 436))(self, err);
    if (p) {
        if ((*(int (**)(void *, int, int))(*(char **)p + 64))(p, ok, cb) != 0)
            trace.error(S(0x99edefc));
    }
}

extern const CHBTraceInfo tr09237b6c __asm__("d_09d835a8");
class P09237b6c {
public:
    int run(void *cb) __asm__("FUN_09237b6c");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09237b6c::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09237b6c);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece34));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99edf40));
            ok = 0;
        }
    } else {
        trace.error(S(0x99edf7c));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09237c74 __asm__("d_09d835a8");
void FUN_09237c74(void *self, void *p, int *err, int cb) __asm__("FUN_09237c74");
void FUN_09237c74(void *self, void *p, int *err, int cb)
{
    int ok = 1;
    CHBTrace trace(&tr09237c74);
    if (err && *err != 4)
        ok = (*(int (**)(void *, int *))(*(char **)self + 436))(self, err);
    if (p) {
        if ((*(int (**)(void *, int, int))(*(char **)p + 68))(p, ok, cb) != 0)
            trace.error(S(0x99edfac));
    }
}

extern const CHBTraceInfo tr09237d00 __asm__("d_09d835a8");
class P09237d00 {
public:
    int run(void *cb) __asm__("FUN_09237d00");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09237d00::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09237d00);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece40));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99edff0));
            ok = 0;
        }
    } else {
        trace.error(S(0x99ee030));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09237e08 __asm__("d_09d835a8");
void FUN_09237e08(void *self, void *p, int *err, int cb) __asm__("FUN_09237e08");
void FUN_09237e08(void *self, void *p, int *err, int cb)
{
    int ok = 1;
    CHBTrace trace(&tr09237e08);
    if (err && *err != 4)
        ok = (*(int (**)(void *, int *))(*(char **)self + 436))(self, err);
    if (p) {
        if ((*(int (**)(void *, int, int))(*(char **)p + 144))(p, ok, cb) != 0)
            trace.error(S(0x99ee068));
    }
}

extern const CHBTraceInfo tr09237e94 __asm__("d_09d835a8");
class P09237e94 {
public:
    int run(void *cb) __asm__("FUN_09237e94");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09237e94::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr09237e94);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece7c));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99ee0b0));
            ok = 0;
        }
    } else {
        trace.error(S(0x99ee0e8));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09237f9c __asm__("d_09d835a8");
void FUN_09237f9c(void *self, void *p, int *err, int cb) __asm__("FUN_09237f9c");
void FUN_09237f9c(void *self, void *p, int *err, int cb)
{
    int ok = 1;
    CHBTrace trace(&tr09237f9c);
    if (err && *err != 4)
        ok = (*(int (**)(void *, int *))(*(char **)self + 436))(self, err);
    if (p) {
        if ((*(int (**)(void *, int, int))(*(char **)p + 84))(p, ok, cb) != 0)
            trace.error(S(0x99ee118));
    }
}

extern const CHBTraceInfo tr09238130 __asm__("d_09d835a8");
void FUN_09238130(void *self, void *p, int *err, int cb) __asm__("FUN_09238130");
void FUN_09238130(void *self, void *p, int *err, int cb)
{
    int ok = 1;
    CHBTrace trace(&tr09238130);
    if (err && *err != 4)
        ok = (*(int (**)(void *, int *))(*(char **)self + 436))(self, err);
    if (p) {
        if ((*(int (**)(void *, int, int))(*(char **)p + 140))(p, ok, cb) != 0)
            trace.error(S(0x99ee158));
    }
}

extern const CHBTraceInfo tr092381bc __asm__("d_09d835a8");
class P092381bc {
public:
    int run(void *cb) __asm__("FUN_092381bc");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P092381bc::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr092381bc);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece88));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99ee198));
            ok = 0;
        }
    } else {
        trace.error(S(0x99ee1d8));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr092382c4 __asm__("d_09d835a8");
void FUN_092382c4(void *self, void *p, int *err, int cb) __asm__("FUN_092382c4");
void FUN_092382c4(void *self, void *p, int *err, int cb)
{
    int ok = 1;
    CHBTrace trace(&tr092382c4);
    if (err && *err != 4)
        ok = (*(int (**)(void *, int *))(*(char **)self + 436))(self, err);
    if (p) {
        if ((*(int (**)(void *, int, int))(*(char **)p + 88))(p, ok, cb) != 0)
            trace.error(S(0x99ee20c));
    }
}

extern const CHBTraceInfo tr0923851c __asm__("d_09d835a8");
class P0923851c {
public:
    int run(void *cb) __asm__("FUN_0923851c");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P0923851c::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr0923851c);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ece74));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        if (!sendMsg(msg, cb))
            ok = 0;
        if (freeMsg(msg) != 0) {
            trace.error(S(0x99ee314));
            ok = 0;
        }
    } else {
        trace.error(S(0x99ee34c));
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr09239278 __asm__("d_09d835a8");
class P09239278 {
public:
    int run(void *cb) __asm__("FUN_09239278");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09239278::run(void *cb)
{
    int ok = 0;
    CHBTrace trace(&tr09239278);
    if (!m_conn)
        return 0;
    CHBString cmd(CHBString(*m_conn) += S(0x99ecef4));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok = sendMsg(msg, cb);
        freeMsg(msg);
    }
    return ok;
}

extern const CHBTraceInfo tr0923933c __asm__("d_09d835a8");
class P0923933c {
public:
    int run(void *cb) __asm__("FUN_0923933c");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P0923933c::run(void *cb)
{
    int ok = 0;
    CHBTrace trace(&tr0923933c);
    if (!m_conn)
        return 0;
    CHBString cmd(CHBString(*m_conn) += S(0x99ecf00));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok = sendMsg(msg, cb);
        freeMsg(msg);
    }
    return ok;
}

extern const CHBTraceInfo tr09239400 __asm__("d_09d835a8");
class P09239400 {
public:
    int run(void *cb) __asm__("FUN_09239400");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P09239400::run(void *cb)
{
    int ok = 0;
    CHBTrace trace(&tr09239400);
    if (!m_conn)
        return 0;
    CHBString cmd(CHBString(*m_conn) += S(0x99ecee8));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok = sendMsg(msg, cb);
        freeMsg(msg);
    }
    return ok;
}

extern const CHBTraceInfo tr0923975c __asm__("d_09d835a8");
class P0923975c {
public:
    int run(void *cb) __asm__("FUN_0923975c");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P0923975c::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr0923975c);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecf0c));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

extern const CHBTraceInfo tr0923992c __asm__("d_09d835a8");
class P0923992c {
public:
    int run(void *cb) __asm__("FUN_0923992c");
    void *createMsg(const char *s) __asm__("FUN_089eb664");
    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");
    char m_0[140];
    CHBString *m_conn;
};
int P0923992c::run(void *cb)
{
    CHBString cmd;
    CHBTrace trace(&tr0923992c);
    int ok = 1;
    if (!m_conn)
        return 0;
    cmd = (CHBString(*m_conn) += S(0x99ecf20));
    void *msg = createMsg(cmd.c_str());
    if (msg) {
        ok &= sendMsg(msg, cb) != 0;
        if (freeMsg(msg) != 0)
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}
