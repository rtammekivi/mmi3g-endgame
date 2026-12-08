/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_94e7938[] __asm__("s_094e7938");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cd9770[] __asm__("d_09cd9770");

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
static inline void *as_9cd9770(CMsg *m) { return m ? castTo(m, type_9cd9770) : 0; }

class CSPAudioManagementProxy {
public:
    void dispatch_08396574(CMsg *msg) __asm__("FUN_08396574");
    void handle_839604c(void *m) __asm__("FUN_0839604c");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSPAudioManagementProxy::dispatch_08396574(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(708, file_94e7938);
        return;
    }
    void *a = as_9cd9770(msg);
    if (a) {
        handle_839604c(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(718, file_94e7938);
        return;
    }
    handle_8093fbc(b);
}
