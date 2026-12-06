/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951c424[] __asm__("s_0951c424");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cdc594[] __asm__("d_09cdc594");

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
static inline void *as_9cdc594(CMsg *m) { return m ? castTo(m, type_9cdc594) : 0; }

class CSGMmeDBProxy {
public:
    void dispatch_084564d8(CMsg *msg) __asm__("FUN_084564d8");
    void handle_8456378(void *m) __asm__("FUN_08456378");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSGMmeDBProxy::dispatch_084564d8(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(375, file_951c424);
        return;
    }
    void *a = as_9cdc594(msg);
    if (a) {
        handle_8456378(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(385, file_951c424);
        return;
    }
    handle_8093fbc(b);
}
