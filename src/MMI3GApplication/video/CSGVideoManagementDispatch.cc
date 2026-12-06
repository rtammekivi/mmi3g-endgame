/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951e038[] __asm__("s_0951e038");
extern const char file_951e3c4[] __asm__("s_0951e3c4");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc8f8[] __asm__("d_09cdc8f8");
extern const char type_9cdc994[] __asm__("d_09cdc994");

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
static inline void *as_9cdc8f8(CMsg *m) { return m ? castTo(m, type_9cdc8f8) : 0; }
static inline void *as_9cdc994(CMsg *m) { return m ? castTo(m, type_9cdc994) : 0; }

class CSGVideoManagement {
public:
    void dispatch_0847dab8(CMsg *msg) __asm__("FUN_0847dab8");
    void handle_847cde8(void *m) __asm__("FUN_0847cde8");
    void handle_847d8a4(void *m) __asm__("FUN_0847d8a4");
    void dispatch_0847b004(CMsg *msg) __asm__("FUN_0847b004");
    void handle_847aa6c(void *m) __asm__("FUN_0847aa6c");
    void handle_847ae3c(void *m) __asm__("FUN_0847ae3c");

private:
    char m_0[52];
    CKey m_key;
};

void CSGVideoManagement::dispatch_0847dab8(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(313, file_951e3c4);
        return;
    }
    void *a = as_9cdc994(msg);
    if (a) {
        handle_847cde8(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(323, file_951e3c4);
        return;
    }
    handle_847d8a4(b);
}

void CSGVideoManagement::dispatch_0847b004(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(184, file_951e038);
        return;
    }
    void *a = as_9cdc8f8(msg);
    if (a) {
        handle_847aa6c(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(194, file_951e038);
        return;
    }
    handle_847ae3c(b);
}
