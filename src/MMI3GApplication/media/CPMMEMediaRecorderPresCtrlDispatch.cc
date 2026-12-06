/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d79f0[] __asm__("s_099d79f0");
extern const char file_99d7c6c[] __asm__("s_099d7c6c");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d80de0[] __asm__("d_09d80de0");
extern const char type_9d80e30[] __asm__("d_09d80e30");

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
static inline void *as_9d80de0(CMsg *m) { return m ? castTo(m, type_9d80de0) : 0; }
static inline void *as_9d80e30(CMsg *m) { return m ? castTo(m, type_9d80e30) : 0; }

class CPMMEMediaRecorderPresCtrl {
public:
    void dispatch_09190e40(CMsg *msg) __asm__("FUN_09190e40");
    void handle_918f368(void *m) __asm__("FUN_0918f368");
    void handle_91908d0(void *m) __asm__("FUN_091908d0");
    void dispatch_09193578(CMsg *msg) __asm__("FUN_09193578");
    void handle_91930f8(void *m) __asm__("FUN_091930f8");
    void handle_9193358(void *m) __asm__("FUN_09193358");

private:
    char m_0[52];
    CKey m_key;
};

void CPMMEMediaRecorderPresCtrl::dispatch_09190e40(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(724, file_99d79f0);
        return;
    }
    void *a = as_9d80de0(msg);
    if (a) {
        handle_918f368(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(734, file_99d79f0);
        return;
    }
    handle_91908d0(b);
}

void CPMMEMediaRecorderPresCtrl::dispatch_09193578(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(223, file_99d7c6c);
        return;
    }
    void *a = as_9d80e30(msg);
    if (a) {
        handle_91930f8(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(233, file_99d7c6c);
        return;
    }
    handle_9193358(b);
}
