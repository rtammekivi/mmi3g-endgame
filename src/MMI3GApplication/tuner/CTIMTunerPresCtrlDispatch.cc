/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99da2b0[] __asm__("s_099da2b0");
extern const char file_99da488[] __asm__("s_099da488");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d812d4[] __asm__("d_09d812d4");
extern const char type_9d81324[] __asm__("d_09d81324");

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
static inline void *as_9d812d4(CMsg *m) { return m ? castTo(m, type_9d812d4) : 0; }
static inline void *as_9d81324(CMsg *m) { return m ? castTo(m, type_9d81324) : 0; }

class CTIMTunerPresCtrl {
public:
    void dispatch_091b8bdc(CMsg *msg) __asm__("FUN_091b8bdc");
    void handle_91b8004(void *m) __asm__("FUN_091b8004");
    void handle_91b890c(void *m) __asm__("FUN_091b890c");
    void dispatch_091baa40(CMsg *msg) __asm__("FUN_091baa40");
    void handle_91ba42c(void *m) __asm__("FUN_091ba42c");
    void handle_91ba83c(void *m) __asm__("FUN_091ba83c");

private:
    char m_0[52];
    CKey m_key;
};

void CTIMTunerPresCtrl::dispatch_091b8bdc(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(321, file_99da2b0);
        return;
    }
    void *a = as_9d812d4(msg);
    if (a) {
        handle_91b8004(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(331, file_99da2b0);
        return;
    }
    handle_91b890c(b);
}

void CTIMTunerPresCtrl::dispatch_091baa40(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(189, file_99da488);
        return;
    }
    void *a = as_9d81324(msg);
    if (a) {
        handle_91ba42c(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(199, file_99da488);
        return;
    }
    handle_91ba83c(b);
}
