/* asmtree-syms: _ZTV10CIOSSocket=0x0808fc1c _ZN10CIOSSocketC1Ei=0x0805fdec _ZN10CIOSSocketC1Eii=0x0805fe4c _ZN10CIOSSocketD1Ev=0x0805feb4 _ZN10CIOSSocketD0Ev=0x0805ff34 _ZN10COutNotifyC2EiPKcS1_=0x0805f2d0 _ZN10COutNotifyD2Ev=0x0805f1cc */
/* asmtree-syms: _ZN11CSocketBaseC1Ei=0x08087d10 _ZN11CSocketBaseD1Ev=0x08087f20 _ZN9CMsgQueueC1Ei=0x08064564 _ZN9CMsgQueueD1Ev=0x08064448 _ZN7CIOSMsgC1EiiiRK6CValue=0x080647e0 _ZN7CIOSMsgD1Ev=0x08064a24 */
#include <stdlib.h>
#include "CIOSSocket.h"

extern template class TList<CIOSObject *>;

extern CClassInfo iosSocketClass __asm__("d_0809b504");
extern int iosSocketType __asm__("d_0809b508");

const char *CIOSSocket::className()
{
    const char *n = iosSocketClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CIOSSocket::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &iosSocketClass, 1))
        return this;
    return COutNotify::cast(info);
}

CIOSSocket::CIOSSocket(int id)
    : COutNotify(id, "", ""), mSock(-1), mBuf(0), mD4(0), mQueue(32000)
{
}

CIOSSocket::CIOSSocket(int id, int fd)
    : COutNotify(id, "", ""), mSock(fd), mBuf(0), mD4(0), mQueue(32000)
{
}

CIOSSocket::~CIOSSocket()
{
    if (mBuf != 0)
        free(mBuf);
}

void CIOSSocket::notify(CIOSObject *src, int arg)
{
    CValue &v = src->getChangedValue(arg);
    int key = arg;
    if (arg == -1)
        key = src->id();
    CIOSMsg msg(2, key, 0, v);
    mSock.send(msg.mBuf, msg.mLen);
}

int CIOSSocket::isA(const void *type)
{
    if (type == &iosSocketType)
        return 1;
    return CIOSObject::isA(type);
}

void staticInit(int init, int prio) __asm__("FUN_080605d8");
void globalInit() __asm__("FUN_08060654");
void globalExit() __asm__("FUN_08060670");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        iosSocketType = newType();
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&iosSocketClass, "CIOSSocket");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&iosSocketClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
