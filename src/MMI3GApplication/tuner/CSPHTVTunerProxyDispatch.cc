/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99daa2c[] __asm__("s_099daa2c");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9d813bc[] __asm__("d_09d813bc");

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
static inline void *as_9d813bc(CMsg *m) { return m ? castTo(m, type_9d813bc) : 0; }

class CSPHTVTunerProxy {
public:
    void dispatch_091c1b48(CMsg *msg) __asm__("FUN_091c1b48");
    void handle_91c1768(void *m) __asm__("FUN_091c1768");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSPHTVTunerProxy::dispatch_091c1b48(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(525, file_99daa2c);
        return;
    }
    void *a = as_9d813bc(msg);
    if (a) {
        handle_91c1768(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(535, file_99daa2c);
        return;
    }
    handle_8093fbc(b);
}
