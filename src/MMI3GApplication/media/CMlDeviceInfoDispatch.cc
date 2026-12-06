/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file_959a840[] __asm__("s_0959a840");
extern const char type_9a6b1d8[] __asm__("d_09a6b1d8");
extern const char type_9ce28ec[] __asm__("d_09ce28ec");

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
static inline void *as_9ce28ec(CMsg *m) { return m ? castTo(m, type_9ce28ec) : 0; }

class CMlDeviceInfo {
public:
    void dispatch_085f8a10(CMsg *msg) __asm__("FUN_085f8a10");
    void handle_85f7c20(void *m) __asm__("FUN_085f7c20");
    void handle_85f8804(void *m) __asm__("FUN_085f8804");

private:
    char m_0[52];
    CKey m_key;
};

void CMlDeviceInfo::dispatch_085f8a10(CMsg *msg)
{
    if (!matches(&msg->m_28, &m_key)) {
        hbAssertFailed(295, file_959a840);
        return;
    }
    void *a = as_9ce28ec(msg);
    if (a) {
        handle_85f7c20(a);
        return;
    }
    void *b = as_9a6b1d8(msg);
    if (!b) {
        hbAssertFailed(305, file_959a840);
        return;
    }
    handle_85f8804(b);
}
