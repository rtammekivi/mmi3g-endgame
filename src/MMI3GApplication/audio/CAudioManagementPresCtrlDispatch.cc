/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d1f28[] __asm__("s_099d1f28");
extern const char file_99d2650[] __asm__("s_099d2650");
extern const char file_99d9840[] __asm__("s_099d9840");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d802c8[] __asm__("d_09d802c8");
extern const char type_9d803b8[] __asm__("d_09d803b8");
extern const char type_9d81188[] __asm__("d_09d81188");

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
static inline void *as_9d802c8(CMsg *m) { return m ? castTo(m, type_9d802c8) : 0; }
static inline void *as_9d803b8(CMsg *m) { return m ? castTo(m, type_9d803b8) : 0; }
static inline void *as_9d81188(CMsg *m) { return m ? castTo(m, type_9d81188) : 0; }

class CAudioManagementPresCtrl {
public:
    void dispatch_09131bb8(CMsg *msg) __asm__("FUN_09131bb8");
    void handle_9131440(void *m) __asm__("FUN_09131440");
    void handle_91319f0(void *m) __asm__("FUN_091319f0");
    void dispatch_091accb4(CMsg *msg) __asm__("FUN_091accb4");
    void handle_91ab0f4(void *m) __asm__("FUN_091ab0f4");
    void handle_91ac5b0(void *m) __asm__("FUN_091ac5b0");
    void dispatch_091291f4(CMsg *msg) __asm__("FUN_091291f4");
    void handle_912891c(void *m) __asm__("FUN_0912891c");
    void handle_9128ec0(void *m) __asm__("FUN_09128ec0");

private:
    char m_0[52];
    CKey m_key;
};

void CAudioManagementPresCtrl::dispatch_09131bb8(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(300, file_99d2650);
        return;
    }
    void *a = as_9d803b8(msg);
    if (a) {
        handle_9131440(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(310, file_99d2650);
        return;
    }
    handle_91319f0(b);
}

void CAudioManagementPresCtrl::dispatch_091accb4(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(882, file_99d9840);
        return;
    }
    void *a = as_9d81188(msg);
    if (a) {
        handle_91ab0f4(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(892, file_99d9840);
        return;
    }
    handle_91ac5b0(b);
}

void CAudioManagementPresCtrl::dispatch_091291f4(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(403, file_99d1f28);
        return;
    }
    void *a = as_9d802c8(msg);
    if (a) {
        handle_912891c(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(413, file_99d1f28);
        return;
    }
    handle_9128ec0(b);
}
