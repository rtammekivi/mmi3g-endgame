/* asmtree-syms: _ZN7CDrCoreC1Ev=0x08081858 */
#include <string.h>

void *operator new(unsigned n) throw();

struct DrChannel {
    DrChannel(char *p, int n, int per) : prev(p), size(n), prevLen(0), count(-1), period(per) {}
    char *prev;
    int size;
    unsigned prevLen;
    int count;
    int period;
};

class CDrCore {
public:
    CDrCore();
    DrChannel *mCh[256];
};

CDrCore::CDrCore()
{
    memset(mCh, 0, sizeof(mCh));
    mCh[26] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[28] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[31] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[29] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[30] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[32] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[33] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[34] = new DrChannel(new char[0x200], 0x200, 0);
    mCh[35] = new DrChannel(new char[0x200], 0x200, 0);
    mCh[36] = new DrChannel(new char[0x200], 0x200, 0);
    mCh[21] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[22] = new DrChannel(new char[64], 64, 0);
    mCh[39] = new DrChannel(new char[3000], 39, 0);
    mCh[41] = new DrChannel(new char[0x200], 0x200, 0);
}
