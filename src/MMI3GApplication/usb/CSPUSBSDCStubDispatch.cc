/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_971c968[] __asm__("s_0971c968");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d08b18[] __asm__("d_09d08b18");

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
static inline void *as_9d08b18(CMsg *m) { return m ? castTo(m, type_9d08b18) : 0; }

class CSPUSBSDCStub {
public:
    void dispatch_089c2e00(CMsg *msg) __asm__("FUN_089c2e00");
    void handle_89c2128(void *m) __asm__("FUN_089c2128");
    void handle_89c2ba0(void *m) __asm__("FUN_089c2ba0");

private:
    char m_0[52];
    CKey m_key;
};

void CSPUSBSDCStub::dispatch_089c2e00(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(358, file_971c968);
        return;
    }
    void *a = as_9d08b18(msg);
    if (a) {
        handle_89c2128(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(368, file_971c968);
        return;
    }
    handle_89c2ba0(b);
}
