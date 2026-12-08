/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
struct CMsg;
void *castTo(CMsg *msg, const void *type) __asm__("FUN_080604b4");

extern const char file_095c68c0[] __asm__("s_095c68c0");
extern const char file_095c6974[] __asm__("s_095c6974");
extern const char file_095c69b8[] __asm__("s_095c69b8");
extern const char file_095c6cc4[] __asm__("s_095c6cc4");
extern const char file_095c6d08[] __asm__("s_095c6d08");

struct M086bf394 { char m_pad[28]; int m_key[4]; };
struct D086bf394 {
    void dispatch(M086bf394 *msg) __asm__("FUN_086bf394");
    void h1(void *m) __asm__("FUN_086becf8");
    void h2(void *m) __asm__("FUN_086bf154");
    char m_pad[52];
    int m_key;
};
bool match086bf394(void *a, void *b) __asm__("FUN_08073cb0");
extern const char ta086bf394[] __asm__("d_09ce3104");
extern const char tb086bf394[] __asm__("d_09a6b1d8");
void D086bf394::dispatch(M086bf394 *msg)
{
    if (!match086bf394(&msg->m_key, &m_key)) {
        hbAssertFailed(255, file_095c68c0);
        return;
    }
    void *a = msg ? castTo((CMsg *)msg, ta086bf394) : 0;
    if (a) {
        h1(a);
        return;
    }
    void *b = msg ? castTo((CMsg *)msg, tb086bf394) : 0;
    if (!b) {
        hbAssertFailed(265, file_095c68c0);
        return;
    }
    h2(b);
}

struct M086bfa28 { char m_pad[28]; int m_key[4]; };
struct D086bfa28 {
    void dispatch(M086bfa28 *msg) __asm__("FUN_086bfa28");
    void h1(void *m) __asm__("FUN_086bf7e8");
    void h2(void *m) __asm__("FUN_086bf88c");
    char m_pad[52];
    int m_key;
};
bool match086bfa28(void *a, void *b) __asm__("FUN_08073cb0");
extern const char ta086bfa28[] __asm__("d_09ce51b0");
extern const char tb086bfa28[] __asm__("d_09a6b1d8");
void D086bfa28::dispatch(M086bfa28 *msg)
{
    if (!match086bfa28(&msg->m_key, &m_key)) {
        hbAssertFailed(100, file_095c6974);
        return;
    }
    void *a = msg ? castTo((CMsg *)msg, ta086bfa28) : 0;
    if (a) {
        h1(a);
        return;
    }
    void *b = msg ? castTo((CMsg *)msg, tb086bfa28) : 0;
    if (!b) {
        hbAssertFailed(110, file_095c6974);
        return;
    }
    h2(b);
}

struct M086bfdf0 { char m_pad[20]; int m_key[4]; };
struct D086bfdf0 {
    void dispatch(M086bfdf0 *msg) __asm__("FUN_086bfdf0");
    void h2(void *m) __asm__("FUN_08093fbc");
    char m_pad[20];
    int m_key;
};
bool match086bfdf0(void *a, void *b) __asm__("FUN_08072604");
extern const char ta086bfdf0[] __asm__("d_09ce51a0");
extern const char tb086bfdf0[] __asm__("d_09a6b1c8");
void D086bfdf0::dispatch(M086bfdf0 *msg)
{
    if (!match086bfdf0(&msg->m_key, &m_key)) {
        hbAssertFailed(280, file_095c69b8);
        return;
    }
    void *a = msg ? castTo((CMsg *)msg, ta086bfdf0) : 0;
    if (a)
        return;
    void *b = msg ? castTo((CMsg *)msg, tb086bfdf0) : 0;
    if (!b) {
        hbAssertFailed(290, file_095c69b8);
        return;
    }
    h2(b);
}

struct M086c2af0 { char m_pad[28]; int m_key[4]; };
struct D086c2af0 {
    void dispatch(M086c2af0 *msg) __asm__("FUN_086c2af0");
    void h1(void *m) __asm__("FUN_086c1458");
    void h2(void *m) __asm__("FUN_086c2730");
    char m_pad[52];
    int m_key;
};
bool match086c2af0(void *a, void *b) __asm__("FUN_08073cb0");
extern const char ta086c2af0[] __asm__("d_09ce5200");
extern const char tb086c2af0[] __asm__("d_09a6b1d8");
void D086c2af0::dispatch(M086c2af0 *msg)
{
    if (!match086c2af0(&msg->m_key, &m_key)) {
        hbAssertFailed(764, file_095c6cc4);
        return;
    }
    void *a = msg ? castTo((CMsg *)msg, ta086c2af0) : 0;
    if (a) {
        h1(a);
        return;
    }
    void *b = msg ? castTo((CMsg *)msg, tb086c2af0) : 0;
    if (!b) {
        hbAssertFailed(774, file_095c6cc4);
        return;
    }
    h2(b);
}

struct M086c3ac4 { char m_pad[20]; int m_key[4]; };
struct D086c3ac4 {
    void dispatch(M086c3ac4 *msg) __asm__("FUN_086c3ac4");
    void h1(void *m) __asm__("FUN_086c3714");
    void h2(void *m) __asm__("FUN_08093fbc");
    char m_pad[20];
    int m_key;
};
bool match086c3ac4(void *a, void *b) __asm__("FUN_08072604");
extern const char ta086c3ac4[] __asm__("d_09ce51f0");
extern const char tb086c3ac4[] __asm__("d_09a6b1c8");
void D086c3ac4::dispatch(M086c3ac4 *msg)
{
    if (!match086c3ac4(&msg->m_key, &m_key)) {
        hbAssertFailed(638, file_095c6d08);
        return;
    }
    void *a = msg ? castTo((CMsg *)msg, ta086c3ac4) : 0;
    if (a) {
        h1(a);
        return;
    }
    void *b = msg ? castTo((CMsg *)msg, tb086c3ac4) : 0;
    if (!b) {
        hbAssertFailed(648, file_095c6d08);
        return;
    }
    h2(b);
}
