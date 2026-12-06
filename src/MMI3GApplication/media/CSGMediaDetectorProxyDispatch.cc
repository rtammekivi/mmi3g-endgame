/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951d394[] __asm__("s_0951d394");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9cdc784[] __asm__("d_09cdc784");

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
static inline void *as_9cdc784(CMsg *m) { return m ? castTo(m, type_9cdc784) : 0; }

class CSGMediaDetectorProxy {
public:
    void dispatch_08468c28(CMsg *msg) __asm__("FUN_08468c28");
    void handle_8468ae4(void *m) __asm__("FUN_08468ae4");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSGMediaDetectorProxy::dispatch_08468c28(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(284, file_951d394);
        return;
    }
    void *a = as_9cdc784(msg);
    if (a) {
        handle_8468ae4(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(294, file_951d394);
        return;
    }
    handle_8093fbc(b);
}
