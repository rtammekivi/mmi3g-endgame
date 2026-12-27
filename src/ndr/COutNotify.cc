/* asmtree-syms: _ZTV10COutNotify=0x0808f918 _ZN10COutNotifyC1EiPKcS1_=0x0805f284 _ZN10COutNotifyC2EiPKcS1_=0x0805f2d0 _ZN10COutNotifyD0Ev=0x0805f0bc _ZN10COutNotifyD1Ev=0x0805f148 _ZN10COutNotifyD2Ev=0x0805f1cc _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08045a28 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE5clearEv=0x08046154 */
#include "COutNotify.h"

extern template class TList<CIOSObject *>;

class CResMgr {
public:
    static CResMgr *instance() __asm__("FUN_08083a4c");
    int send(const void *buf, unsigned n, const char *dev) __asm__("FUN_080831d0");
};

extern CIOSErrorObject errorObject __asm__("d_0809ac10");

unsigned getTimeMs() __asm__("FUN_0804379c");
void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");

int COutNotify::acceptListener(CIOSObject *o)
{
    return 1;
}

int COutNotify::removeClient(CIOSObject *o)
{
    return mClients.remove(o->id(), o);
}

void COutNotify::send(const void *buf, unsigned n)
{
    CResMgr::instance()->send(buf, n, "NOTIFY");
}

void COutNotify::notify(CIOSObject *src, int arg)
{
    CValue &v = value(-1);
    int key = arg;
    if (arg == -1)
        key = src->id();
    v.setType(11);
    v.append(key, src->getChangedValue(-1));
    send(v.header(), v.totalSize());
}

COutNotify::~COutNotify()
{
    for (int i = 0; i < mClients.count(); i++)
        mClients.objAt(i)->removeListener(this);
    mClients.clear();
}

int COutNotify::sendData()
{
    CValue v;
    v.setType(11);
    int n = members()->count();
    int sent = 0;
    int i = 0;
    for (; i < n; i++) {
        CIOSObject *o = members()->objAt(i);
        int id = o->id();
        v.append(id, o->value(-1));
        if (i != 0 && i % 10 == 0) {
            unsigned t = getTimeMs();
            send(v.header(), v.totalSize());
            checkTimeDbg(t, 1, "Ndr::COutNotify::sendData");
            v.setType(11);
        }
        sent++;
    }
    if (i % 10 != 0) {
        unsigned t = getTimeMs();
        send(v.header(), v.totalSize());
        v.setType(11);
        checkTimeDbg(t, 1, "Ndr::COutNotify::sendData rest");
    }
    return sent;
}

int COutNotify::addClient(CIOSObject *o)
{
    return mClients.add(o->id(), o);
}

COutNotify::COutNotify(int id, const char *name, const char *b)
    : CContainer(id, name, b), mClients(&errorObject, 10, 5)
{
}
