/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d6f78[] __asm__("s_099d6f78");
extern const char file_99d7218[] __asm__("s_099d7218");
extern const char file_99d75ac[] __asm__("s_099d75ac");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d80c50[] __asm__("d_09d80c50");
extern const char type_9d80ca0[] __asm__("d_09d80ca0");
extern const char type_9d80d40[] __asm__("d_09d80d40");

struct CMsg {
    int m_0[7];
    int m_28[4];
};

struct CKey {
    int m_0;
};

bool matches(void *a, void *b) __asm__("FUN_08073cb0");
void *castTo(CMsg *msg, const void *type) __asm__("FUN_080604b4");

static inline void *as_9a6b1d8(CMsg *m) { return m ? castTo(m, type_9a6b1d8) : 0; }
static inline void *as_9d80c50(CMsg *m) { return m ? castTo(m, type_9d80c50) : 0; }
static inline void *as_9d80ca0(CMsg *m) { return m ? castTo(m, type_9d80ca0) : 0; }
static inline void *as_9d80d40(CMsg *m) { return m ? castTo(m, type_9d80d40) : 0; }

class CPMMEPlayerPresCtrl {
public:
    void dispatch_091852f8(CMsg *msg) __asm__("FUN_091852f8");
    void handle_9182810(void *m) __asm__("FUN_09182810");
    void handle_9184c30(void *m) __asm__("FUN_09184c30");
    void dispatch_09188b08(CMsg *msg) __asm__("FUN_09188b08");
    void handle_9188658(void *m) __asm__("FUN_09188658");
    void handle_91888e8(void *m) __asm__("FUN_091888e8");
    void dispatch_0918b46c(CMsg *msg) __asm__("FUN_0918b46c");
    void handle_918b0e8(void *m) __asm__("FUN_0918b0e8");
    void handle_918b2d4(void *m) __asm__("FUN_0918b2d4");

private:
    char m_0[52];
    CKey m_key;
};

void CPMMEPlayerPresCtrl::dispatch_091852f8(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(1094, file_99d6f78);
        return;
    }
    void *a = as_9d80c50(msg);
    if (a) {
        handle_9182810(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(1104, file_99d6f78);
        return;
    }
    handle_9184c30(b);
}

void CPMMEPlayerPresCtrl::dispatch_09188b08(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(223, file_99d7218);
        return;
    }
    void *a = as_9d80ca0(msg);
    if (a) {
        handle_9188658(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(233, file_99d7218);
        return;
    }
    handle_91888e8(b);
}

void CPMMEPlayerPresCtrl::dispatch_0918b46c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(163, file_99d75ac);
        return;
    }
    void *a = as_9d80d40(msg);
    if (a) {
        handle_918b0e8(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(173, file_99d75ac);
        return;
    }
    handle_918b2d4(b);
}
