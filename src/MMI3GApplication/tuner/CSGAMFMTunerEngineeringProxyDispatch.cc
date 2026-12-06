/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_9951a64[] __asm__("s_09951a64");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cdc33c[] __asm__("d_09cdc33c");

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
static inline void *as_9cdc33c(CMsg *m) { return m ? castTo(m, type_9cdc33c) : 0; }

class CSGAMFMTunerEngineeringProxy {
public:
    void dispatch_08faea4c(CMsg *msg) __asm__("FUN_08faea4c");
    void handle_8fae804(void *m) __asm__("FUN_08fae804");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSGAMFMTunerEngineeringProxy::dispatch_08faea4c(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(655, file_9951a64);
        return;
    }
    void *a = as_9cdc33c(msg);
    if (a) {
        handle_8fae804(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(665, file_9951a64);
        return;
    }
    handle_8093fbc(b);
}
