/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99da75c[] __asm__("s_099da75c");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d8137c[] __asm__("d_09d8137c");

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
static inline void *as_9d8137c(CMsg *m) { return m ? castTo(m, type_9d8137c) : 0; }

class CSPHTunerAnnouncementStub {
public:
    void dispatch_091bd97c(CMsg *msg) __asm__("FUN_091bd97c");
    void handle_91bd3fc(void *m) __asm__("FUN_091bd3fc");
    void handle_91bd730(void *m) __asm__("FUN_091bd730");

private:
    char m_0[52];
    CKey m_key;
};

void CSPHTunerAnnouncementStub::dispatch_091bd97c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(253, file_99da75c);
        return;
    }
    void *a = as_9d8137c(msg);
    if (a) {
        handle_91bd3fc(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(263, file_99da75c);
        return;
    }
    handle_91bd730(b);
}
