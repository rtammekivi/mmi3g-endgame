/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_94e7530[] __asm__("s_094e7530");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9cd9730[] __asm__("d_09cd9730");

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
static inline void *as_9cd9730(CMsg *m) { return m ? castTo(m, type_9cd9730) : 0; }

class CGAudioManagementDevCtrl {
public:
    void dispatch_083905f4(CMsg *msg) __asm__("FUN_083905f4");
    void handle_838ef34(void *m) __asm__("FUN_0838ef34");
    void handle_839024c(void *m) __asm__("FUN_0839024c");

private:
    char m_0[52];
    CKey m_key;
};

void CGAudioManagementDevCtrl::dispatch_083905f4(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(531, file_94e7530);
        return;
    }
    void *a = as_9cd9730(msg);
    if (a) {
        handle_838ef34(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(541, file_94e7530);
        return;
    }
    handle_839024c(b);
}
