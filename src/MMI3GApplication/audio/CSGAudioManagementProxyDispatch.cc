/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_94e757c[] __asm__("s_094e757c");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cd9720[] __asm__("d_09cd9720");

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
static inline void *as_9cd9720(CMsg *m) { return m ? castTo(m, type_9cd9720) : 0; }

class CSGAudioManagementProxy {
public:
    void dispatch_08391824(CMsg *msg) __asm__("FUN_08391824");
    void handle_839152c(void *m) __asm__("FUN_0839152c");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSGAudioManagementProxy::dispatch_08391824(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(808, file_94e757c);
        return;
    }
    void *a = as_9cd9720(msg);
    if (a) {
        handle_839152c(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(818, file_94e757c);
        return;
    }
    handle_8093fbc(b);
}
