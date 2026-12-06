/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951d074[] __asm__("s_0951d074");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc734[] __asm__("d_09cdc734");

struct CMsg {
    int m_0[7];
    int m_28[4];
};

struct CKey {
    int m_0;
};

bool matches(void *a, void *b) __asm__("FUN_08073cb0");
void *castTo(CMsg *msg, const void *type) __asm__("FUN_080604b4");

static inline void *as_9a6b1d8(CMsg *m) { return m ? castTo(m, type_9a6b1d8) : 0; }
static inline void *as_9cdc734(CMsg *m) { return m ? castTo(m, type_9cdc734) : 0; }

class CSGMmeStub {
public:
    void dispatch_0846594c(CMsg *msg) __asm__("FUN_0846594c");
    void handle_8464944(void *m) __asm__("FUN_08464944");
    void handle_84656b0(void *m) __asm__("FUN_084656b0");

private:
    char m_0[52];
    CKey m_key;
};

void CSGMmeStub::dispatch_0846594c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(424, file_951d074);
        return;
    }
    void *a = as_9cdc734(msg);
    if (a) {
        handle_8464944(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(434, file_951d074);
        return;
    }
    handle_84656b0(b);
}
