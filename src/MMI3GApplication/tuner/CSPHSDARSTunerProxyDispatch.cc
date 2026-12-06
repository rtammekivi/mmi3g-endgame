/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_95d85ac[] __asm__("s_095d85ac");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cf6494[] __asm__("d_09cf6494");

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
static inline void *as_9cf6494(CMsg *m) { return m ? castTo(m, type_9cf6494) : 0; }

class CSPHSDARSTunerProxy {
public:
    void dispatch_0871c33c(CMsg *msg) __asm__("FUN_0871c33c");
    void handle_871c0f8(void *m) __asm__("FUN_0871c0f8");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSPHSDARSTunerProxy::dispatch_0871c33c(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(309, file_95d85ac);
        return;
    }
    void *a = as_9cf6494(msg);
    if (a) {
        handle_871c0f8(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(319, file_95d85ac);
        return;
    }
    handle_8093fbc(b);
}
