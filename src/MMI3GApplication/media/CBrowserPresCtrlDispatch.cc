/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_9930a6c[] __asm__("s_09930a6c");
extern const char file_99d3300[] __asm__("s_099d3300");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9d769bc[] __asm__("d_09d769bc");
extern const char type_9d804f8[] __asm__("d_09d804f8");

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
static inline void *as_9d769bc(CMsg *m) { return m ? castTo(m, type_9d769bc) : 0; }
static inline void *as_9d804f8(CMsg *m) { return m ? castTo(m, type_9d804f8) : 0; }

class CBrowserPresCtrl {
public:
    void dispatch_08f63e4c(CMsg *msg) __asm__("FUN_08f63e4c");
    void handle_8f632a8(void *m) __asm__("FUN_08f632a8");
    void handle_8f63c9c(void *m) __asm__("FUN_08f63c9c");
    void dispatch_0913de04(CMsg *msg) __asm__("FUN_0913de04");
    void handle_913cf70(void *m) __asm__("FUN_0913cf70");
    void handle_913db44(void *m) __asm__("FUN_0913db44");

private:
    char m_0[52];
    CKey m_key;
};

void CBrowserPresCtrl::dispatch_08f63e4c(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(341, file_9930a6c);
        return;
    }
    void *a = as_9d769bc(msg);
    if (a) {
        handle_8f632a8(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(351, file_9930a6c);
        return;
    }
    handle_8f63c9c(b);
}

void CBrowserPresCtrl::dispatch_0913de04(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(402, file_99d3300);
        return;
    }
    void *a = as_9d804f8(msg);
    if (a) {
        handle_913cf70(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(412, file_99d3300);
        return;
    }
    handle_913db44(b);
}
