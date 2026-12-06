/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_954f2e4[] __asm__("s_0954f2e4");
extern const char file_99d2158[] __asm__("s_099d2158");
extern const char file_99d23f8[] __asm__("s_099d23f8");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdf6c0[] __asm__("d_09cdf6c0");
extern const char type_9d80318[] __asm__("d_09d80318");
extern const char type_9d80368[] __asm__("d_09d80368");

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
static inline void *as_9cdf6c0(CMsg *m) { return m ? castTo(m, type_9cdf6c0) : 0; }
static inline void *as_9d80318(CMsg *m) { return m ? castTo(m, type_9d80318) : 0; }
static inline void *as_9d80368(CMsg *m) { return m ? castTo(m, type_9d80368) : 0; }

class CAMFMTunerPresCtrl {
public:
    void dispatch_0912ba8c(CMsg *msg) __asm__("FUN_0912ba8c");
    void handle_912a524(void *m) __asm__("FUN_0912a524");
    void handle_912b648(void *m) __asm__("FUN_0912b648");
    void dispatch_0912f230(CMsg *msg) __asm__("FUN_0912f230");
    void handle_912dc94(void *m) __asm__("FUN_0912dc94");
    void handle_912ebb0(void *m) __asm__("FUN_0912ebb0");
    void dispatch_0852768c(CMsg *msg) __asm__("FUN_0852768c");
    void handle_85272a0(void *m) __asm__("FUN_085272a0");
    void handle_85274f4(void *m) __asm__("FUN_085274f4");

private:
    char m_0[52];
    CKey m_key;
};

void CAMFMTunerPresCtrl::dispatch_0912ba8c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(599, file_99d2158);
        return;
    }
    void *a = as_9d80318(msg);
    if (a) {
        handle_912a524(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(609, file_99d2158);
        return;
    }
    handle_912b648(b);
}

void CAMFMTunerPresCtrl::dispatch_0912f230(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(795, file_99d23f8);
        return;
    }
    void *a = as_9d80368(msg);
    if (a) {
        handle_912dc94(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(805, file_99d23f8);
        return;
    }
    handle_912ebb0(b);
}

void CAMFMTunerPresCtrl::dispatch_0852768c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(168, file_954f2e4);
        return;
    }
    void *a = as_9cdf6c0(msg);
    if (a) {
        handle_85272a0(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(178, file_954f2e4);
        return;
    }
    handle_85274f4(b);
}
