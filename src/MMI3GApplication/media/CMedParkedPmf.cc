/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"

struct SubjPmf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
};
struct OwnerPmf {};
typedef void (OwnerPmf::*PmfFn)(void *, void *);

extern const CHBTraceInfo ti_d17d8 __asm__("d_09cfa4bc");
extern const char s_d17d8[] __asm__("s_09627c8c");
struct ListD17 {
    int m_count;
    int find(void *const &subj) __asm__("FUN_087d1704");
    PmfFn *at(int i) __asm__("FUN_087cffe4");
    SubjPmf **at2(int i) __asm__("FUN_087cffd0");
    void removeRange(int a, int b) __asm__("FUN_087d1760");
    inline int count() const { return m_count; }
};
struct ExecD17 {
    int pad0; OwnerPmf *m_owner; ListD17 m_list;
    void onDone(void *key, void *subj) __asm__("FUN_087d17d8");
};
void ExecD17::onDone(void *key, void *subj)
{
    CHBTrace trace(&ti_d17d8);
    if (subj) {
        int idx = m_list.find(subj);
        if (idx >= 0 && idx < m_list.count()) {
            PmfFn pmf = *m_list.at(idx);
            if (pmf)
                (m_owner->*pmf)(key, subj);
            idx = m_list.find(subj);
            if (idx >= 0 && idx < m_list.count()) {
                (*m_list.at2(idx))->v4();
                m_list.removeRange(idx, idx);
            }
        }
    } else {
        trace.error(s_d17d8);
    }
}

extern const CHBTraceInfo ti_73ea8 __asm__("d_09cf7954");
extern const char s_73ea8[] __asm__("s_095e8478");
struct List73e {
    int m_count;
    int find(void *const &subj) __asm__("FUN_08773dd4");
    PmfFn *at(int i) __asm__("FUN_0876f9c0");
    SubjPmf **at2(int i) __asm__("FUN_0876f9d8");
    void removeRange(int a, int b) __asm__("FUN_08773e30");
    inline int count() const { return m_count; }
};
struct Exec73e {
    int pad0; OwnerPmf *m_owner; List73e m_list;
    void onDone(void *key, void *subj) __asm__("FUN_08773ea8");
};
void Exec73e::onDone(void *key, void *subj)
{
    CHBTrace trace(&ti_73ea8);
    if (subj) {
        int idx = m_list.find(subj);
        if (idx >= 0 && idx < m_list.count()) {
            PmfFn pmf = *m_list.at(idx);
            if (pmf)
                (m_owner->*pmf)(key, subj);
            idx = m_list.find(subj);
            if (idx >= 0 && idx < m_list.count()) {
                (*m_list.at2(idx))->v4();
                m_list.removeRange(idx, idx);
            }
        }
    } else {
        trace.error(s_73ea8);
    }
}

extern const CHBTraceInfo ti_b58b8 __asm__("d_09cf9d20");
extern const char s_b58b8[] __asm__("s_0960d6bc");
struct ListB58 {
    int m_count;
    int find(void *const &subj) __asm__("FUN_087b57e4");
    PmfFn *at(int i) __asm__("FUN_087b43a4");
    SubjPmf **at2(int i) __asm__("FUN_087b4390");
    void removeRange(int a, int b) __asm__("FUN_087b5840");
    inline int count() const { return m_count; }
};
struct ExecB58 {
    int pad0; OwnerPmf *m_owner; ListB58 m_list;
    void onDone(void *key, void *subj) __asm__("FUN_087b58b8");
};
void ExecB58::onDone(void *key, void *subj)
{
    CHBTrace trace(&ti_b58b8);
    if (subj) {
        int idx = m_list.find(subj);
        if (idx >= 0 && idx < m_list.count()) {
            PmfFn pmf = *m_list.at(idx);
            if (pmf)
                (m_owner->*pmf)(key, subj);
            idx = m_list.find(subj);
            if (idx >= 0 && idx < m_list.count()) {
                (*m_list.at2(idx))->v4();
                m_list.removeRange(idx, idx);
            }
        }
    } else {
        trace.error(s_b58b8);
    }
}

extern const CHBTraceInfo ti_c2a68 __asm__("d_09cfa1d4");
extern const char s_c2a68[] __asm__("s_09613820");
struct ListC2a {
    int m_count;
    int find(void *const &subj) __asm__("FUN_087bf308");
    PmfFn *at(int i) __asm__("FUN_087bd004");
    SubjPmf **at2(int i) __asm__("FUN_087bcff0");
    void removeAt(int a) __asm__("FUN_087bf3dc");
    inline int count() const { return m_count; }
};
struct ExecC2a {
    int pad0; OwnerPmf *m_owner; ListC2a m_list;
    void onDone(void *key, void *subj) __asm__("FUN_087c2a68");
};
void ExecC2a::onDone(void *key, void *subj)
{
    CHBTrace trace(&ti_c2a68);
    if (subj) {
        int idx = m_list.find(subj);
        if (idx >= 0 && idx < m_list.count()) {
            PmfFn pmf = *m_list.at(idx);
            if (pmf)
                (m_owner->*pmf)(key, subj);
            idx = m_list.find(subj);
            if (idx >= 0 && idx < m_list.count()) {
                (*m_list.at2(idx))->v4();
                m_list.removeAt(idx);
            }
        }
    } else {
        trace.error(s_c2a68);
    }
}

extern const CHBTraceInfo ti_d8de0 __asm__("d_09cfa7e4");
extern const char s_d8de0[] __asm__("s_0962b1c0");
struct ListD8d {
    int m_count;
    int find(void *const &subj) __asm__("FUN_087d8038");
    PmfFn *at(int i) __asm__("FUN_087d7d78");
    SubjPmf **at2(int i) __asm__("FUN_087d7d64");
    void removeAt(int a) __asm__("FUN_087d810c");
    inline int count() const { return m_count; }
};
struct ExecD8d {
    int pad0; OwnerPmf *m_owner; ListD8d m_list;
    void onDone(void *key, void *subj) __asm__("FUN_087d8de0");
};
void ExecD8d::onDone(void *key, void *subj)
{
    CHBTrace trace(&ti_d8de0);
    if (subj) {
        int idx = m_list.find(subj);
        if (idx >= 0 && idx < m_list.count()) {
            PmfFn pmf = *m_list.at(idx);
            if (pmf)
                (m_owner->*pmf)(key, subj);
            idx = m_list.find(subj);
            if (idx >= 0 && idx < m_list.count()) {
                (*m_list.at2(idx))->v4();
                m_list.removeAt(idx);
            }
        }
    } else {
        trace.error(s_d8de0);
    }
}

extern const CHBTraceInfo ti_da700 __asm__("d_09cfa8b0");
extern const char s_da700[] __asm__("s_0962b984");
struct ListDa7 {
    int m_count;
    int find(void *const &subj) __asm__("FUN_087da62c");
    PmfFn *at(int i) __asm__("FUN_087d934c");
    SubjPmf **at2(int i) __asm__("FUN_087d9364");
    void removeRange(int a, int b) __asm__("FUN_087da688");
    inline int count() const { return m_count; }
};
struct ExecDa7 {
    int pad0; OwnerPmf *m_owner; ListDa7 m_list;
    void onDone(void *key, void *subj) __asm__("FUN_087da700");
};
void ExecDa7::onDone(void *key, void *subj)
{
    CHBTrace trace(&ti_da700);
    if (subj) {
        int idx = m_list.find(subj);
        if (idx >= 0 && idx < m_list.count()) {
            PmfFn pmf = *m_list.at(idx);
            if (pmf)
                (m_owner->*pmf)(key, subj);
            idx = m_list.find(subj);
            if (idx >= 0 && idx < m_list.count()) {
                (*m_list.at2(idx))->v4();
                m_list.removeRange(idx, idx);
            }
        }
    } else {
        trace.error(s_da700);
    }
}
