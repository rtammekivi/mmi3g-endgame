/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */
extern "C" char d_09cfa198[], s_09613888[], d_09cfa270[], s_096143c8[];

struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void error(const char *fmt, ...) asm("FUN_08079d18");
};

typedef void (*CMediaPmfHandler)(char *self, int id);

struct CMediaPmfDelegate {
    void invoke2bdc(int id) asm("FUN_087c2bdc");
    void invoke3990(int id) asm("FUN_087c3990");

    void *m_vptr;
    char *m_obj;
    int m_pfn;
    int m_delta;
    int m_id;
};

void CMediaPmfDelegate::invoke2bdc(int id)
{
    Log log(d_09cfa198);
    if (m_id && id == m_id && m_obj) {
        char *o = m_obj;
        int p = m_pfn;
        CMediaPmfHandler f;
        if (p & 1)
            f = *(CMediaPmfHandler *)(*(char **)(o + m_delta) + p - 1);
        else
            f = (CMediaPmfHandler)p;
        f(o + m_delta, id);
    } else
        log.error(s_09613888);
}

void CMediaPmfDelegate::invoke3990(int id)
{
    Log log(d_09cfa270);
    if (m_id && id == m_id && m_obj) {
        char *o = m_obj;
        int p = m_pfn;
        CMediaPmfHandler f;
        if (p & 1)
            f = *(CMediaPmfHandler *)(*(char **)(o + m_delta) + p - 1);
        else
            f = (CMediaPmfHandler)p;
        f(o + m_delta, id);
    } else
        log.error(s_096143c8);
}
