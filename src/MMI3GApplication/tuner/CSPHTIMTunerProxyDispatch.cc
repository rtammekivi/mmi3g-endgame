/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99da2f0[] __asm__("s_099da2f0");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9d812c4[] __asm__("d_09d812c4");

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
static inline void *as_9d812c4(CMsg *m) { return m ? castTo(m, type_9d812c4) : 0; }

class CSPHTIMTunerProxy {
public:
    void dispatch_091b9320(CMsg *msg) __asm__("FUN_091b9320");
    void handle_91b91a0(void *m) __asm__("FUN_091b91a0");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSPHTIMTunerProxy::dispatch_091b9320(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(322, file_99da2f0);
        return;
    }
    void *a = as_9d812c4(msg);
    if (a) {
        handle_91b91a0(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(332, file_99da2f0);
        return;
    }
    handle_8093fbc(b);
}
