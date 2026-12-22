/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CPoolAllocatorD2Ev=0x08237218 _ZN15CBlockAllocatorD1Ev=0x08237cd8 _ZTV15CBlockAllocator=0x094260c4 */
#pragma interface

class CPoolAllocator {
public:
    virtual ~CPoolAllocator();
};

class CBlockAllocator : public CPoolAllocator {
public:
    virtual ~CBlockAllocator();
};

CBlockAllocator::~CBlockAllocator()
{
}
