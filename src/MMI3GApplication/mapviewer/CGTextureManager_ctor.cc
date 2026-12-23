/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGTextureManagerC1Ev=0x092afffc _ZN20CGTextureManagerBaseC2Ev=0x092affe4 _ZN8CHBMutexC1Ev=0x08081b74 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN12CHBMutexPairC1Eii=0x080847d8 */
class CHBMutex {
public:
    CHBMutex();

private:
    int m_mutex[2];
};

class CHBMutexPair {
public:
    CHBMutexPair(int isRecursive, int isShared);

private:
    int m_mutex[2];
};

class CGPointerListBase {
public:
    CGPointerListBase();

private:
    int m_count;
    int m_capacity;
    void **m_data;
};

class CGTextureList : public CGPointerListBase {
public:
    CGTextureList() : m_default(0) {}

private:
    void *m_default;
};

class CGTextureManagerBase {
public:
    CGTextureManagerBase();

private:
    int m_0[12];
};

class CGTextureManager : public CGTextureManagerBase {
public:
    CGTextureManager();

private:
    CHBMutex m_mutex;
    CGTextureList m_textures;
    CHBMutexPair m_condition;
};

CGTextureManager::CGTextureManager() : m_condition(1, 0)
{
}
