/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CBrowserSessionRefD1Ev=0x0839eda0 _ZdlPv=0x0807e414 */
int atomicAdd(void *value, int n) __asm__("FUN_0804aac8");

class CBrowserSession {
public:
    virtual ~CBrowserSession();
};

class CBrowserSessionRef {
public:
    ~CBrowserSessionRef() __asm__("FUN_0839eda0");
    static void release(CBrowserSessionRef *ref) __asm__("FUN_0839edcc");

private:
    int m_count;
    CBrowserSession *m_session;
};

void CBrowserSessionRef::release(CBrowserSessionRef *ref)
{
    int differs = atomicAdd(ref, 1) != 1;
    if (!differs) {
        delete ref->m_session;
        delete ref;
    }
}
