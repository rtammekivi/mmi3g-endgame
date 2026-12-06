/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99da9f0[] __asm__("s_099da9f0");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d813cc[] __asm__("d_09d813cc");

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
static inline void *as_9d813cc(CMsg *m) { return m ? castTo(m, type_9d813cc) : 0; }

class CTVTunerPresCtrl {
public:
    void dispatch_091c0d84(CMsg *msg) __asm__("FUN_091c0d84");
    void handle_91beb60(void *m) __asm__("FUN_091beb60");
    void handle_91c06d4(void *m) __asm__("FUN_091c06d4");

private:
    char m_0[52];
    CKey m_key;
};

void CTVTunerPresCtrl::dispatch_091c0d84(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(1012, file_99da9f0);
        return;
    }
    void *a = as_9d813cc(msg);
    if (a) {
        handle_91beb60(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(1022, file_99da9f0);
        return;
    }
    handle_91c06d4(b);
}
