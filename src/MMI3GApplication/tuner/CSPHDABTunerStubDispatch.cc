/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d528c[] __asm__("s_099d528c");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d808b8[] __asm__("d_09d808b8");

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
static inline void *as_9d808b8(CMsg *m) { return m ? castTo(m, type_9d808b8) : 0; }

class CSPHDABTunerStub {
public:
    void dispatch_0916a2a8(CMsg *msg) __asm__("FUN_0916a2a8");
    void handle_91681e8(void *m) __asm__("FUN_091681e8");
    void handle_9169c5c(void *m) __asm__("FUN_09169c5c");

private:
    char m_0[52];
    CKey m_key;
};

void CSPHDABTunerStub::dispatch_0916a2a8(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(834, file_99d528c);
        return;
    }
    void *a = as_9d808b8(msg);
    if (a) {
        handle_91681e8(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(844, file_99d528c);
        return;
    }
    handle_9169c5c(b);
}
