/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace08771e3c __asm__("d_09cf7960");
extern const char noFacade08771e3c[] __asm__("s_095e75d8");
extern const char failed08771e3c[] __asm__("s_095e75fc");
extern const char pending08771e3c[] __asm__("s_095e7630");
extern const char noDms08771e3c[] __asm__("s_095e7688");
struct Str { const char *m_data; };
struct Item { long long m_id; int m_c; int m_d; };
struct Entry { int m_0; int m_4; int m_8; };
struct Map {
    int m_count;
    Entry &operator[](int i) __asm__("FUN_0876f9c0");
    int insert(const int &key, const Item &item) __asm__("FUN_08771e00");
};
struct Dms {
    virtual void v0();
    virtual void v1();
    virtual int selectQuery(void *listener, const Str &sql, int a, int b, int c, int d, const void *key, int e);
};
struct C {
    int select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) __asm__("FUN_08771e3c");
    void prepare() __asm__("FUN_0876f844");
    char pad0[8];
    Map m_map;
    char padc[48 - 12];
    Dms *m_dms;
    void *m_facade;
};
int C::select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) {
    CHBTrace trace(&trace08771e3c);
    if (m_facade == 0) {
        trace.error(noFacade08771e3c);
        return 0;
    }
    int cookie = 0;
    if (c >= 0) {
        for (int i = 0; i < m_map.m_count; i++) {
            if (m_map[i].m_8 == c) {
                trace.error(pending08771e3c, sql.m_data + 17, c);
                return cookie;
            }
        }
    }
    prepare();
    if (m_dms) {
        cookie = m_dms->selectQuery(this, sql, p0, p1, p2, p3, key, p5);
        if (cookie) {
            Item item;
            item.m_id = id;
            item.m_c = c;
            item.m_d = d;
            m_map.insert(cookie, item);
        } else {
            trace.error(failed08771e3c, sql.m_data + 17);
        }
    } else {
        trace.error(noDms08771e3c);
    }
    return cookie;
}
