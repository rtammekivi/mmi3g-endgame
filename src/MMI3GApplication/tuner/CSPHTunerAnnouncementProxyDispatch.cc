/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99da7b0[] __asm__("s_099da7b0");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9d8136c[] __asm__("d_09d8136c");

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
static inline void *as_9d8136c(CMsg *m) { return m ? castTo(m, type_9d8136c) : 0; }

class CSPHTunerAnnouncementProxy {
public:
    void dispatch_091bdf84(CMsg *msg) __asm__("FUN_091bdf84");
    void handle_91bde80(void *m) __asm__("FUN_091bde80");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSPHTunerAnnouncementProxy::dispatch_091bdf84(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(304, file_99da7b0);
        return;
    }
    void *a = as_9d8136c(msg);
    if (a) {
        handle_91bde80(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(314, file_99da7b0);
        return;
    }
    handle_8093fbc(b);
}
