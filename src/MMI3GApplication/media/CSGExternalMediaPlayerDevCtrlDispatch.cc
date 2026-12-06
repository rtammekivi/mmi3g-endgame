/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_951b680[] __asm__("s_0951b680");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cdc3c4[] __asm__("d_09cdc3c4");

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
static inline void *as_9cdc3c4(CMsg *m) { return m ? castTo(m, type_9cdc3c4) : 0; }

class CSGExternalMediaPlayerDevCtrl {
public:
    void dispatch_08449f34(CMsg *msg) __asm__("FUN_08449f34");
    void handle_8449854(void *m) __asm__("FUN_08449854");
    void handle_8449d98(void *m) __asm__("FUN_08449d98");

private:
    char m_0[52];
    CKey m_key;
};

void CSGExternalMediaPlayerDevCtrl::dispatch_08449f34(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(243, file_951b680);
        return;
    }
    void *a = as_9cdc3c4(msg);
    if (a) {
        handle_8449854(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(253, file_951b680);
        return;
    }
    handle_8449d98(b);
}
