/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_9930f50[] __asm__("s_09930f50");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d76a0c[] __asm__("d_09d76a0c");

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
static inline void *as_9d76a0c(CMsg *m) { return m ? castTo(m, type_9d76a0c) : 0; }

class CSGBrowserImpl {
public:
    void dispatch_08f6a03c(CMsg *msg) __asm__("FUN_08f6a03c");
    void handle_8f68ae0(void *m) __asm__("FUN_08f68ae0");
    void handle_8f69e18(void *m) __asm__("FUN_08f69e18");

private:
    char m_0[52];
    CKey m_key;
};

void CSGBrowserImpl::dispatch_08f6a03c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(539, file_9930f50);
        return;
    }
    void *a = as_9d76a0c(msg);
    if (a) {
        handle_8f68ae0(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(549, file_9930f50);
        return;
    }
    handle_8f69e18(b);
}
