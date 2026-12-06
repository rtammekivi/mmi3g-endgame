/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d8f68[] __asm__("s_099d8f68");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cf64a4[] __asm__("d_09cf64a4");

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
static inline void *as_9cf64a4(CMsg *m) { return m ? castTo(m, type_9cf64a4) : 0; }

class CSPHSDARSTunerStub {
public:
    void dispatch_091a2a84(CMsg *msg) __asm__("FUN_091a2a84");
    void handle_91a1b14(void *m) __asm__("FUN_091a1b14");
    void handle_91a2668(void *m) __asm__("FUN_091a2668");

private:
    char m_0[52];
    CKey m_key;
};

void CSPHSDARSTunerStub::dispatch_091a2a84(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(501, file_99d8f68);
        return;
    }
    void *a = as_9cf64a4(msg);
    if (a) {
        handle_91a1b14(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(511, file_99d8f68);
        return;
    }
    handle_91a2668(b);
}
