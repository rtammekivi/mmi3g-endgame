/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_959a120[] __asm__("s_0959a120");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9ce27fc[] __asm__("d_09ce27fc");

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
static inline void *as_9ce27fc(CMsg *m) { return m ? castTo(m, type_9ce27fc) : 0; }

class CSPDiagDVDTest {
public:
    void dispatch_085f1e48(CMsg *msg) __asm__("FUN_085f1e48");
    void handle_85f1504(void *m) __asm__("FUN_085f1504");
    void handle_85f1b44(void *m) __asm__("FUN_085f1b44");

private:
    char m_0[52];
    CKey m_key;
};

void CSPDiagDVDTest::dispatch_085f1e48(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(425, file_959a120);
        return;
    }
    void *a = as_9ce27fc(msg);
    if (a) {
        handle_85f1504(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(435, file_959a120);
        return;
    }
    handle_85f1b44(b);
}
