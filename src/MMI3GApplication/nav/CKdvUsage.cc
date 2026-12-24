/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CNavLockC1EPv=0x093897d0 _ZN8CNavLockD1Ev=0x093897e8 */
class CKdvPool;

extern CKdvPool *g_kdvPool __asm__("d_09a5bfa0");
extern const char g_kdvFile[] __asm__("s_09a1e340");

CKdvPool *createKdvPool() __asm__("FUN_08ed5c9c");
void assertFailed(int condition, const char *file, int line) __asm__("FUN_08e8ba78");

class CNavLock {
public:
    CNavLock(void *mutex);
    ~CNavLock();

private:
    void *m_mutex;
};

struct SKdvUsage {
    unsigned short m_amount;
    int m_4;
};

class CKdvPool {
public:
    static CKdvPool *get() { return g_kdvPool ? g_kdvPool : createKdvPool(); }

    int m_0[25544];
    SKdvUsage m_usages[1];
};

class CKdvUser {
public:
    void release(int index) __asm__("FUN_09389c20");

private:
    int m_0[5];
    int m_mutex;
};

void CKdvUser::release(int index)
{
    CKdvPool *pool = CKdvPool::get();
    CNavLock lock(&m_mutex);
    SKdvUsage *usage = &pool->m_usages[index];
    if (!usage->m_amount)
        assertFailed(0, g_kdvFile, 205);
    usage->m_amount--;
}
