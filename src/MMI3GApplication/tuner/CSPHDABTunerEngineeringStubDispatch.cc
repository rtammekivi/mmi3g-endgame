/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d5504[] __asm__("s_099d5504");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d80908[] __asm__("d_09d80908");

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
static inline void *as_9d80908(CMsg *m) { return m ? castTo(m, type_9d80908) : 0; }

class CSPHDABTunerEngineeringStub {
public:
    void dispatch_0916ea38(CMsg *msg) __asm__("FUN_0916ea38");
    void handle_916cc18(void *m) __asm__("FUN_0916cc18");
    void handle_916e384(void *m) __asm__("FUN_0916e384");

private:
    char m_0[52];
    CKey m_key;
};

void CSPHDABTunerEngineeringStub::dispatch_0916ea38(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(873, file_99d5504);
        return;
    }
    void *a = as_9d80908(msg);
    if (a) {
        handle_916cc18(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(883, file_99d5504);
        return;
    }
    handle_916e384(b);
}
