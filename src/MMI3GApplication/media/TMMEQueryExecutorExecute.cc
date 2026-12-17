/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo t087d04e4 __asm__("d_09cfa4c8");
extern const char a087d04e4[] __asm__("s_09627354");
extern const char b087d04e4[] __asm__("s_09627378");
extern const char c087d04e4[] __asm__("s_096273ac");
extern const char d087d04e4[] __asm__("s_09627404");

struct Query087d04e4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
};

struct Callback087d04e4 {
    int m_fn;
    int m_obj;
};

struct Pending087d04e4 {
    Callback087d04e4 m_cb;
    int m_id;
    int m_12;
};

struct PendingMap087d04e4 {
    int m_count;
    Pending087d04e4 *at(int i) __asm__("FUN_087cffe4");
    int insert(const int &handle, const Pending087d04e4 &p) __asm__("FUN_087d04a8");
};

class TMMEQueryExecutor087d04e4;

struct Facade087d04e4 {
    virtual void v0();
    virtual void v1();
    virtual int execute(TMMEQueryExecutor087d04e4 *owner, const CHBString &sql, int q0, int q1, int q2, int q3, int q4, int q5);
};

class TMMEQueryExecutor087d04e4 {
public:
    int execute(Callback087d04e4 cb, int id, int d, const CHBString &sql, Query087d04e4 q) __asm__("FUN_087d04e4");
    void prepare() __asm__("FUN_087cfecc");

private:
    int m_0;
    int m_4;
    PendingMap087d04e4 m_8;
    char m_12[36];
    Facade087d04e4 *m_48;
    int m_52;
};

int TMMEQueryExecutor087d04e4::execute(Callback087d04e4 cb, int id, int d, const CHBString &sql, Query087d04e4 q)
{
    CHBTrace trace(&t087d04e4);
    if (!m_52) {
        trace.error(a087d04e4);
        return 0;
    }
    int handle = 0;
    if (id >= 0) {
        for (int i = 0; i < m_8.m_count; i++) {
            if (m_8.at(i)->m_id == id) {
                trace.error(c087d04e4, sql.c_str(), id);
                return handle;
            }
        }
    }
    prepare();
    if (m_48) {
        handle = m_48->execute(this, sql, q.m_0, q.m_4, q.m_8, q.m_12, q.m_16, q.m_20);
        if (handle) {
            Pending087d04e4 p;
            p.m_cb = cb;
            p.m_id = id;
            p.m_12 = d;
            m_8.insert(handle, p);
        } else {
            trace.error(b087d04e4, sql.c_str());
        }
    } else {
        trace.error(d087d04e4);
    }
    return handle;
}
