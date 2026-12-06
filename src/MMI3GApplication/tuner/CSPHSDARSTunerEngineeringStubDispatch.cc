/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d8fd8[] __asm__("s_099d8fd8");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d81098[] __asm__("d_09d81098");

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
static inline void *as_9d81098(CMsg *m) { return m ? castTo(m, type_9d81098) : 0; }

class CSPHSDARSTunerEngineeringStub {
public:
    void dispatch_091a3404(CMsg *msg) __asm__("FUN_091a3404");
    void handle_91a2bec(void *m) __asm__("FUN_091a2bec");
    void handle_91a31ac(void *m) __asm__("FUN_091a31ac");

private:
    char m_0[52];
    CKey m_key;
};

void CSPHSDARSTunerEngineeringStub::dispatch_091a3404(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(245, file_99d8fd8);
        return;
    }
    void *a = as_9d81098(msg);
    if (a) {
        handle_91a2bec(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(255, file_99d8fd8);
        return;
    }
    handle_91a31ac(b);
}
