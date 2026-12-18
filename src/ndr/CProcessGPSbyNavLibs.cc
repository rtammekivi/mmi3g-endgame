/* asmtree-syms: _ZTV20CProcessGPSbyNavLibs=0x0808e6d0 _ZN20CProcessGPSbyNavLibsC1EiPKcS1_=0x08058154 _ZN20CProcessGPSbyNavLibsD1Ev=0x0805820c _ZN20CProcessGPSbyNavLibsD0Ev=0x08058250 _ZN6CSeActC2EiPKcS1_S1_=0x080880e0 _ZN6CSeActD2Ev=0x08088148 _ZN9CGpsStateC1Ev=0x0807d570 _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 */
#include <string.h>
#include "CComponent.h"
#include "CContainer.h"
#include "CGpsState.h"
#include "CProcessGPS_hfs.h"
#include "CTrace.h"

struct NavMsg {
    int type;
    unsigned short len;
    char data[0x1ae];
};

class CProcessGPSbyNavLibs : public CSeAct {
public:
    CProcessGPSbyNavLibs(int id, const char *name, const char *b);
    virtual ~CProcessGPSbyNavLibs();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805812c");
    virtual const char *className() __asm__("FUN_08058104");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080582e0");

    int setUbx(const void *buf, unsigned n) __asm__("FUN_0805829c");

    char mBuf[0x800];
    int mTime;
    char m874[0x10c];
    CGpsData mData;
    NavMsg mMsg;
    CGpsState mState;
    CValue mee8;
    CValue mValue2;
};

extern CClassInfo navLibsClass __asm__("d_0809b4e0");

const char *CProcessGPSbyNavLibs::className()
{
    const char *n = navLibsClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CProcessGPSbyNavLibs::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &navLibsClass, 1))
        return this;
    return CSeAct::cast(info);
}

CProcessGPSbyNavLibs::CProcessGPSbyNavLibs(int id, const char *name, const char *b)
    : CSeAct(id, name, b, ""), mTime(0)
{
    memset(mBuf, 0, sizeof mBuf);
    memset(m874, 0, sizeof m874);
    memset(&mData, 0, sizeof mData);
    memset(&mMsg, 0, sizeof mMsg);
    memset(&mState, 0, sizeof mState);
}

CProcessGPSbyNavLibs::~CProcessGPSbyNavLibs()
{
}

int CProcessGPSbyNavLibs::setUbx(const void *buf, unsigned n)
{
    if (n > 0x10c) {
        debugInfo("convertBinaryGpsToUblox error! length/sizeOF(mBinaryGpsData) = %lu/%i\n", n, 0x10c);
        return 0;
    }
    memcpy(&mMsg.len, buf, n);
    return 1;
}

void staticInit(int init, int prio) __asm__("FUN_08058560");
void globalInit() __asm__("FUN_080585c8");
void globalExit() __asm__("FUN_080585e4");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&navLibsClass, "CProcessGPSbyNavLibs");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&navLibsClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
