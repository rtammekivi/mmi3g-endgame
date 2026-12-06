/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951c194[] __asm__("s_0951c194");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc554[] __asm__("d_09cdc554");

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
static inline void *as_9cdc554(CMsg *m) { return m ? castTo(m, type_9cdc554) : 0; }

class CSGMmeExploreStub {
public:
    void dispatch_08454024(CMsg *msg) __asm__("FUN_08454024");
    void handle_845396c(void *m) __asm__("FUN_0845396c");
    void handle_8453e8c(void *m) __asm__("FUN_08453e8c");

private:
    char m_0[52];
    CKey m_key;
};

void CSGMmeExploreStub::dispatch_08454024(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(253, file_951c194);
        return;
    }
    void *a = as_9cdc554(msg);
    if (a) {
        handle_845396c(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(263, file_951c194);
        return;
    }
    handle_8453e8c(b);
}
