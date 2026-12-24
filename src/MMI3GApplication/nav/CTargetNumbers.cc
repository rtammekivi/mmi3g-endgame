/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CNavLockC1EPv=0x093897d0 _ZN8CNavLockD1Ev=0x093897e8 _ZN10CPoolBlockC1Ej=0x09389730 _ZN10CPoolBlockC1ERKS_=0x09389740 */
class CKdvPool;

extern CKdvPool *g_kdvPool __asm__("d_09a5bfa0");

CKdvPool *createKdvPool() __asm__("FUN_08ed5c9c");

class CNavLock {
public:
    CNavLock(void *mutex);
    ~CNavLock();

private:
    void *m_mutex;
};

class CLimList {
public:
    int isEqual(const char *data, unsigned size) const __asm__("FUN_08ea0b80");
    unsigned getPackedSize() const __asm__("FUN_08ea0cd8");
    int pack(char *buffer, unsigned size) const __asm__("FUN_08ea0d14");
};

class CPoolBlock {
public:
    CPoolBlock(unsigned address);
    CPoolBlock(const CPoolBlock &other);
    CPoolBlock &operator=(const CPoolBlock &other) __asm__("FUN_093c9c64");
    void setAddress(unsigned address) __asm__("FUN_09389776");
    unsigned getAddress() const __asm__("FUN_09389766");
    unsigned getSize() const __asm__("FUN_09389752");
    const char *getData() const __asm__("FUN_0938979a");
    unsigned getDataSize() const __asm__("FUN_09389786");

private:
    unsigned m_address;
};

class CBlockPool {
public:
    CPoolBlock getLast() __asm__("FUN_093897ac");
    CPoolBlock allocate(unsigned size) __asm__("FUN_093c9d5c");
    CPoolBlock release(CPoolBlock block, int *movedBy) __asm__("FUN_093c9e0c");
    void releaseLast() __asm__("FUN_093c9f0c");

private:
    int m_0[5];
};

class CTargetUsage {
public:
    void set(unsigned address) __asm__("FUN_093898ec");

    unsigned m_address;
    unsigned short m_amount;
};

class CKdvPool {
public:
    enum { MaximumAmount = 60 };

    static CKdvPool *get() { return g_kdvPool ? g_kdvPool : createKdvPool(); }

    int m_0[25542];
    unsigned m_amount;
    CTargetUsage m_targets[MaximumAmount];
};

class CTargetNumbers {
public:
    int allocate(const CLimList *list, int *isKnown) __asm__("FUN_09389908");

private:
    enum { NoNumber = -1 };

    CBlockPool m_blocks;
    int m_mutex;
};

int CTargetNumbers::allocate(const CLimList *list, int *isKnown)
{
    CKdvPool *pool = CKdvPool::get();
    int unused = NoNumber;
    *isKnown = 0;
    CNavLock lock(&m_mutex);
    {
        CPoolBlock block = m_blocks.getLast();
        unsigned last = block.getAddress();
        for (unsigned i = 0; i < pool->m_amount; i++) {
            block.setAddress(pool->m_targets[i].m_address);
            if (list->isEqual(block.getData(), block.getDataSize())) {
                *isKnown = 1;
                pool->m_targets[i].m_amount++;
                return i;
            }
            if (!pool->m_targets[i].m_amount && (unused < 0 || pool->m_targets[i].m_address == last))
                unused = i;
        }
    }
    if (pool->m_amount < CKdvPool::MaximumAmount) {
        CPoolBlock block = m_blocks.allocate(list->getPackedSize());
        if (!block.getAddress())
            return NoNumber;
        list->pack((char *)block.getAddress(), block.getSize());
        pool->m_targets[pool->m_amount].set(block.getAddress());
        pool->m_targets[pool->m_amount].m_amount++;
        return pool->m_amount++;
    }
    if (unused >= 0) {
        CTargetUsage *target = &pool->m_targets[unused];
        CPoolBlock block(target->m_address);
        if (block.getAddress() == m_blocks.getLast().getAddress()) {
            m_blocks.releaseLast();
        } else {
            int movedBy;
            block = m_blocks.release(block, &movedBy);
            if (movedBy < 0) {
                for (unsigned i = 0; i < pool->m_amount; i++)
                    if (pool->m_targets[i].m_address >= block.getAddress())
                        pool->m_targets[i].m_address += movedBy;
            } else {
                for (unsigned i = 0; i < pool->m_amount; i++)
                    if (pool->m_targets[i].m_address <= block.getAddress())
                        pool->m_targets[i].m_address += movedBy;
            }
        }
        block = m_blocks.allocate(list->getPackedSize());
        if (!block.getAddress())
            return NoNumber;
        list->pack((char *)block.getAddress(), block.getSize());
        target->set(block.getAddress());
        target->m_amount++;
        return unused;
    }
    return NoNumber;
}
