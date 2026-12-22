/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN17CHBProxyIndexBaseC2Ei=0x0808489c _ZN13CHBProxyIndexC1ERK16CHBThreadAddressi=0x080710a8 _ZN13CHBProxyIndexaSERKS_=0x080710cc _Z10hbListCopyI13CHBProxyIndexEvPT_PKS1_i=0x08071d58 _ZN17CHBProxyIndexListC1Ei=0x08071480 _ZN7CHBListI13CHBProxyIndexE6insertEiiPKS0_=0x08071dd4 */
#include "CHBList.h"

void *operator new[](__SIZE_TYPE__ size) throw();
void operator delete[](void *p);

struct CHBThreadAddress {
    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_09a6b3b0");

struct CHBProxyIndex {
    CHBProxyIndex(const CHBThreadAddress &address = noThread, int index = -1);
    ~CHBProxyIndex() {}
    CHBProxyIndex &operator=(const CHBProxyIndex &other);

    int m_process;
    int m_thread;
    int m_index;
};

class CHBProxyIndexBase {
public:
    CHBProxyIndexBase(int capacity);
    ~CHBProxyIndexBase() {}

protected:
    int m_count;
    int m_capacity;
};

class CHBProxyIndexList : public CHBProxyIndexBase {
public:
    CHBProxyIndexList(int capacity);

private:
    CHBProxyIndex *m_data;
    CHBProxyIndex m_default;
};

CHBProxyIndexList::CHBProxyIndexList(int capacity) : CHBProxyIndexBase(capacity), m_data(new CHBProxyIndex[m_capacity])
{
}

template void CHBList<CHBProxyIndex>::insert(int index, int n, const CHBProxyIndex *values);
