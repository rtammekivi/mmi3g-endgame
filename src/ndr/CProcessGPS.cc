/* asmtree-syms: _ZTV11CProcessGPS=0x0808e980 _ZN11CProcessGPSC1EiPKcS1_=0x0805a06c _ZN11CProcessGPSD1Ev=0x0805a0dc _ZN11CProcessGPSD0Ev=0x0805a120 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 */
#include <string.h>
#include "CContainer.h"
#include "CProcessGPS_hfs.h"

class CProcessGPS : public CContainer {
public:
    CProcessGPS(int id, const char *name, const char *b);
    virtual ~CProcessGPS();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805a044");
    virtual const char *className() __asm__("FUN_0805a01c");
    virtual int reconstruct(const CValue &v) __asm__("FUN_0805a16c");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805abb4");

    void clearMembers() __asm__("FUN_08045fce");

    char mBuf[0x800];
    int m88c;
    CValue m890;
    CValue m8a0;
    CGpsData mData;
};

extern CClassInfo processGpsClass __asm__("d_0809b4e8");

const char *CProcessGPS::className()
{
    const char *n = processGpsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CProcessGPS::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &processGpsClass, 1))
        return this;
    return CContainer::cast(info);
}

CProcessGPS::CProcessGPS(int id, const char *name, const char *b)
    : CContainer(id, name, b), m88c(0)
{
    memset(mBuf, 0, sizeof mBuf);
    memset(&mData, 0, sizeof mData);
}

CProcessGPS::~CProcessGPS()
{
}

void CProcessGPS::notify(CIOSObject *src, int arg)
{
    update(src->value(-1), -1);
    notifyListeners();
    clearMembers();
}

void staticInit(int init, int prio) __asm__("FUN_0805abf4");
void globalInit() __asm__("FUN_0805ac5c");
void globalExit() __asm__("FUN_0805ac78");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&processGpsClass, "CProcessGPS");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&processGpsClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
