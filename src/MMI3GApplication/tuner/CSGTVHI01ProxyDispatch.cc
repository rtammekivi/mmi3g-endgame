/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951dde4[] __asm__("s_0951dde4");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cdc8c0[] __asm__("d_09cdc8c0");

struct CMsg {
    char m_0[20];
    int m_key[4];
};

struct CKey {
    int m_0;
};

bool matches(void *a, void *b) __asm__("FUN_08072604");
void *castTo(CMsg *msg, const void *type) __asm__("FUN_080604b4");

static inline void *as_9a6b1c8(CMsg *m) { return m ? castTo(m, type_9a6b1c8) : 0; }
static inline void *as_9cdc8c0(CMsg *m) { return m ? castTo(m, type_9cdc8c0) : 0; }

class CSGTVHI01Proxy {
public:
    void dispatch_08478c98(CMsg *msg) __asm__("FUN_08478c98");
    void handle_84787e4(void *m) __asm__("FUN_084787e4");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSGTVHI01Proxy::dispatch_08478c98(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(574, file_951dde4);
        return;
    }
    void *a = as_9cdc8c0(msg);
    if (a) {
        handle_84787e4(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(584, file_951dde4);
        return;
    }
    handle_8093fbc(b);
}
