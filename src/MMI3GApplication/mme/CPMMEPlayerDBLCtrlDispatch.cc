/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d73e4[] __asm__("s_099d73e4");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d80cf0[] __asm__("d_09d80cf0");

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
static inline void *as_9d80cf0(CMsg *m) { return m ? castTo(m, type_9d80cf0) : 0; }

class CPMMEPlayerDBLCtrl {
public:
    void dispatch_09189fec(CMsg *msg) __asm__("FUN_09189fec");
    void handle_9189d00(void *m) __asm__("FUN_09189d00");
    void handle_9189e54(void *m) __asm__("FUN_09189e54");

private:
    char m_0[52];
    CKey m_key;
};

void CPMMEPlayerDBLCtrl::dispatch_09189fec(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(144, file_99d73e4);
        return;
    }
    void *a = as_9d80cf0(msg);
    if (a) {
        handle_9189d00(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(154, file_99d73e4);
        return;
    }
    handle_9189e54(b);
}
