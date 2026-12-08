/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951c3ec[] __asm__("s_0951c3ec");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc5a4[] __asm__("d_09cdc5a4");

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
static inline void *as_9cdc5a4(CMsg *m) { return m ? castTo(m, type_9cdc5a4) : 0; }

class CSGMmeDBStub {
public:
    void dispatch_08455e0c(CMsg *msg) __asm__("FUN_08455e0c");
    void handle_84557e0(void *m) __asm__("FUN_084557e0");
    void handle_8455c48(void *m) __asm__("FUN_08455c48");

private:
    char m_0[52];
    CKey m_key;
};

void CSGMmeDBStub::dispatch_08455e0c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(264, file_951c3ec);
        return;
    }
    void *a = as_9cdc5a4(msg);
    if (a) {
        handle_84557e0(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(274, file_951c3ec);
        return;
    }
    handle_8455c48(b);
}
