/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_99d9034[] __asm__("s_099d9034");
extern const char type_9a6b1c8[] __asm__("d_09a6b1c8");
extern const char type_9d81088[] __asm__("d_09d81088");

struct CMsg {
    char m_0[20];
    int m_key[4];
};

struct CKey {
    int m_0;
};

bool matches(void *a, void *b) __asm__("FUN_08072604");
void *castTo(CMsg *msg, const void *type) __asm__("FUN_080604b4");

static inline void *as_9a6b1c8(CMsg *m) { return m ? castTo(m, type_9a6b1c8) : 0; }
static inline void *as_9d81088(CMsg *m) { return m ? castTo(m, type_9d81088) : 0; }

class CSPHSDARSTunerEngineeringProxy {
public:
    void dispatch_091a39c4(CMsg *msg) __asm__("FUN_091a39c4");
    void handle_91a38b4(void *m) __asm__("FUN_091a38b4");
    void handle_8093fbc(void *m) __asm__("FUN_08093fbc");

private:
    char m_0[20];
    CKey m_key;
};

void CSPHSDARSTunerEngineeringProxy::dispatch_091a39c4(CMsg *msg)
{
    if (!matches(&msg->m_key, &m_key)) {
        hbAssertFailed(322, file_99d9034);
        return;
    }
    void *a = as_9d81088(msg);
    if (a) {
        handle_91a38b4(a);
        return;
    }
    void *b = as_9a6b1c8(msg);
    if (!b) {
        hbAssertFailed(332, file_99d9034);
        return;
    }
    handle_8093fbc(b);
}
