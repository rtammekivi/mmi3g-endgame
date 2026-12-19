/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
namespace n087bf720 {
extern const CHBTraceInfo trace087bf720 __asm__("d_09cfa1e0");
extern const char noFacade087bf720[] __asm__("s_096118e0");
extern const char failed087bf720[] __asm__("s_09611904");
extern const char pending087bf720[] __asm__("s_09611938");
extern const char noDms087bf720[] __asm__("s_09611990");
struct Str { const char *m_data; };
struct Item { long long m_id; int m_c; int m_d; };
struct Entry { int m_0; int m_4; int m_8; };
struct Map {
    int m_count;
    Entry &operator[](int i) __asm__("FUN_087bd004");
    int insert(const int &key, const Item &item) __asm__("FUN_087bf6e4");
};
struct Dms {
    virtual void v0();
    virtual void v1();
    virtual int selectQuery(void *listener, const Str &sql, int a, int b, int c, int d, const void *key, int e);
};
struct C {
    int select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) __asm__("FUN_087bf720");
    void prepare() __asm__("FUN_087ba850");
    char pad0[8];
    Map m_map;
    char padc[48 - 12];
    Dms *m_dms;
    void *m_facade;
};
int C::select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) {
    CHBTrace trace(&trace087bf720);
    if (m_facade == 0) {
        trace.error(noFacade087bf720);
        return 0;
    }
    int cookie = 0;
    if (c >= 0) {
        for (int i = 0; i < m_map.m_count; i++) {
            if (m_map[i].m_8 == c) {
                trace.error(pending087bf720, sql.m_data + 17, c);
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
            trace.error(failed087bf720, sql.m_data + 17);
        }
    } else {
        trace.error(noDms087bf720);
    }
    return cookie;
}


#include "CHBTrace.h"
}
namespace n087d8450 {
extern const CHBTraceInfo trace087d8450 __asm__("d_09cfa7f0");
extern const char noFacade087d8450[] __asm__("s_0962acc8");
extern const char failed087d8450[] __asm__("s_0962acec");
extern const char pending087d8450[] __asm__("s_0962ad20");
extern const char noDms087d8450[] __asm__("s_0962ad78");
struct Str { const char *m_data; };
struct Item { long long m_id; int m_c; int m_d; };
struct Entry { int m_0; int m_4; int m_8; };
struct Map {
    int m_count;
    Entry &operator[](int i) __asm__("FUN_087d7d78");
    int insert(const int &key, const Item &item) __asm__("FUN_087d8414");
};
struct Dms {
    virtual void v0();
    virtual void v1();
    virtual int selectQuery(void *listener, const Str &sql, int a, int b, int c, int d, const void *key, int e);
};
struct C {
    int select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) __asm__("FUN_087d8450");
    void prepare() __asm__("FUN_087d7b04");
    char pad0[8];
    Map m_map;
    char padc[48 - 12];
    Dms *m_dms;
    void *m_facade;
};
int C::select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) {
    CHBTrace trace(&trace087d8450);
    if (m_facade == 0) {
        trace.error(noFacade087d8450);
        return 0;
    }
    int cookie = 0;
    if (c >= 0) {
        for (int i = 0; i < m_map.m_count; i++) {
            if (m_map[i].m_8 == c) {
                trace.error(pending087d8450, sql.m_data + 17, c);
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
            trace.error(failed087d8450, sql.m_data + 17);
        }
    } else {
        trace.error(noDms087d8450);
    }
    return cookie;
}


#include "CHBTrace.h"
}
namespace n087d9860 {
extern const CHBTraceInfo trace087d9860 __asm__("d_09cfa8bc");
extern const char noFacade087d9860[] __asm__("s_0962b2d0");
extern const char failed087d9860[] __asm__("s_0962b2f4");
extern const char pending087d9860[] __asm__("s_0962b328");
extern const char noDms087d9860[] __asm__("s_0962b380");
struct Str { const char *m_data; };
struct Item { long long m_id; int m_c; int m_d; };
struct Entry { int m_0; int m_4; int m_8; };
struct Map {
    int m_count;
    Entry &operator[](int i) __asm__("FUN_087d934c");
    int insert(const int &key, const Item &item) __asm__("FUN_087d9824");
};
struct Dms {
    virtual void v0();
    virtual void v1();
    virtual int selectQuery(void *listener, const Str &sql, int a, int b, int c, int d, const void *key, int e);
};
struct C {
    int select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) __asm__("FUN_087d9860");
    void prepare() __asm__("FUN_087d905c");
    char pad0[8];
    Map m_map;
    char padc[48 - 12];
    Dms *m_dms;
    void *m_facade;
};
int C::select(long long id, int c, const int d, const Str &sql, int p0, int p1, int p2, int p3, const void *key, int p5) {
    CHBTrace trace(&trace087d9860);
    if (m_facade == 0) {
        trace.error(noFacade087d9860);
        return 0;
    }
    int cookie = 0;
    if (c >= 0) {
        for (int i = 0; i < m_map.m_count; i++) {
            if (m_map[i].m_8 == c) {
                trace.error(pending087d9860, sql.m_data + 17, c);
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
            trace.error(failed087d9860, sql.m_data + 17);
        }
    } else {
        trace.error(noDms087d9860);
    }
    return cookie;
}
}
