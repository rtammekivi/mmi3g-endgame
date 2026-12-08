/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951cadc[] __asm__("s_0951cadc");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc694[] __asm__("d_09cdc694");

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
static inline void *as_9cdc694(CMsg *m) { return m ? castTo(m, type_9cdc694) : 0; }

class CSGMmeBrowseStub {
public:
    void dispatch_0845e9c8(CMsg *msg) __asm__("FUN_0845e9c8");
    void handle_845e218(void *m) __asm__("FUN_0845e218");
    void handle_845e7a0(void *m) __asm__("FUN_0845e7a0");

private:
    char m_0[52];
    CKey m_key;
};

void CSGMmeBrowseStub::dispatch_0845e9c8(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(269, file_951cadc);
        return;
    }
    void *a = as_9cdc694(msg);
    if (a) {
        handle_845e218(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(279, file_951cadc);
        return;
    }
    handle_845e7a0(b);
}
