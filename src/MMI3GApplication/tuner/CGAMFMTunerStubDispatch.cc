/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951b498[] __asm__("s_0951b498");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc374[] __asm__("d_09cdc374");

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
static inline void *as_9cdc374(CMsg *m) { return m ? castTo(m, type_9cdc374) : 0; }

class CGAMFMTunerStub {
public:
    void dispatch_08447d48(CMsg *msg) __asm__("FUN_08447d48");
    void handle_8446374(void *m) __asm__("FUN_08446374");
    void handle_8447730(void *m) __asm__("FUN_08447730");

private:
    char m_0[52];
    CKey m_key;
};

void CGAMFMTunerStub::dispatch_08447d48(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(751, file_951b498);
        return;
    }
    void *a = as_9cdc374(msg);
    if (a) {
        handle_8446374(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(761, file_951b498);
        return;
    }
    handle_8447730(b);
}
