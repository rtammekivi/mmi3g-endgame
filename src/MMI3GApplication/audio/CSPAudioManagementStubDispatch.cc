/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_94e78ec[] __asm__("s_094e78ec");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cd9780[] __asm__("d_09cd9780");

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
static inline void *as_9cd9780(CMsg *m) { return m ? castTo(m, type_9cd9780) : 0; }

class CSPAudioManagementStub {
public:
    void dispatch_083951bc(CMsg *msg) __asm__("FUN_083951bc");
    void handle_8393750(void *m) __asm__("FUN_08393750");
    void handle_8394b24(void *m) __asm__("FUN_08394b24");

private:
    char m_0[52];
    CKey m_key;
};

void CSPAudioManagementStub::dispatch_083951bc(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(868, file_94e78ec);
        return;
    }
    void *a = as_9cd9780(msg);
    if (a) {
        handle_8393750(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(878, file_94e78ec);
        return;
    }
    handle_8394b24(b);
}
