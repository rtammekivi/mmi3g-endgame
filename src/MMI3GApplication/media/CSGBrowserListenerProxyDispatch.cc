/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_9930ab8[] __asm__("s_09930ab8");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9d769ac[] __asm__("d_09d769ac");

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
static inline void *as_9d769ac(CMsg *m) { return m ? castTo(m, type_9d769ac) : 0; }

class CSGBrowserListenerProxy {
public:
    void dispatch_08f64d44(CMsg *msg) __asm__("FUN_08f64d44");
    void handle_8f64bc0(void *m) __asm__("FUN_08f64bc0");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSGBrowserListenerProxy::dispatch_08f64d44(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(730, file_9930ab8);
        return;
    }
    void *a = as_9d769ac(msg);
    if (a) {
        handle_8f64bc0(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(740, file_9930ab8);
        return;
    }
    handle_8093fbc(b);
}
