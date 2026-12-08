/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951c630[] __asm__("s_0951c630");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc5f4[] __asm__("d_09cdc5f4");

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
static inline void *as_9cdc5f4(CMsg *m) { return m ? castTo(m, type_9cdc5f4) : 0; }

class CSGMmeDVDStub {
public:
    void dispatch_08458d5c(CMsg *msg) __asm__("FUN_08458d5c");
    void handle_8457530(void *m) __asm__("FUN_08457530");
    void handle_845890c(void *m) __asm__("FUN_0845890c");

private:
    char m_0[52];
    CKey m_key;
};

void CSGMmeDVDStub::dispatch_08458d5c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(623, file_951c630);
        return;
    }
    void *a = as_9cdc5f4(msg);
    if (a) {
        handle_8457530(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(633, file_951c630);
        return;
    }
    handle_845890c(b);
}
