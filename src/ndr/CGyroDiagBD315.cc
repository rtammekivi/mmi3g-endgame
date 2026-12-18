/* asmtree-syms: _ZTV14CGyroDiagBD315=0x08091964 _ZN14CGyroDiagBD315C1EiPKciii=0x08068904 _ZN14CGyroDiagBD315D1Ev=0x08068968 _ZN14CGyroDiagBD315D0Ev=0x08068988 _ZN6CSeActC2EiPKcS1_S1_=0x080880e0 _ZN6CSeActD2Ev=0x08088148 */
#include "CComponent.h"
#include "CContainer.h"
#include "CTrace.h"

class CGyroDiagBD315 : public CSeAct {
public:
    CGyroDiagBD315(int id, const char *name, int speed, int heading, int drift);
    virtual ~CGyroDiagBD315();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08068c44");
    virtual const char *className() __asm__("FUN_080688dc");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08068a34");

    int init() __asm__("FUN_080689b4");

    unsigned mSpeed;
    int mHeading;
    int mDrift;
    int mMin;
    int mMax;
    int mStart;
    int mActive;
};

extern CClassInfo gyroDiagClass __asm__("d_0809bd40");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CGyroDiagBD315::className()
{
    const char *n = gyroDiagClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CGyroDiagBD315::CGyroDiagBD315(int id, const char *name, int speed, int heading, int drift)
    : CSeAct(id, name, "", "")
{
    mSpeed = speed * 100;
    mHeading = heading * 10;
    mDrift = drift;
    mMin = 0xffff;
    mMax = 0;
    mStart = 0;
    mActive = 0;
}

CGyroDiagBD315::~CGyroDiagBD315()
{
}

int CGyroDiagBD315::init()
{
    CContainer *root = rootObject();
    root->member(0x200de)->addListener(this, -1);
    root->member(0x200bd)->addListener(this, -1);
    root->member(0x200be)->addListener(this, -1);
    return 0;
}

void CGyroDiagBD315::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    switch (arg) {
    case 0x200de: {
        int v = rootObject()->member(0x200dc)->value(-1).asInt();
        if (mMax < v)
            mMax = v;
        if (mMin > v)
            mMin = v;
        break;
    }
    case 0x200bd: {
        unsigned v = src->value(-1).asUInt();
        if (v > mSpeed) {
            if (mActive == 0) {
                mActive = 1;
                mMin = 0xffff;
                mMax = 0;
                mStart = rootObject()->member(0x200be)->value(-1).asInt();
            }
        } else if (mActive != 0) {
            mActive = 0;
        }
        break;
    }
    case 0x200be: {
        int d = src->value(-1).asInt() - mStart;
        if (d < 0) {
            if (d > -1800)
                d = -d;
            else
                d += 3600;
        } else if (d > 1800) {
            d = 3600 - d;
        }
        if (mActive != 0 && d > mHeading) {
            mActive = 0;
            if (mDrift < mMax - mMin) {
                debugErr("CGyroDiagBD315: Gyro plausibility check o.k.\n");
                value(-1).setLong(0);
            } else {
                debugErr("CGyroDiagBD315: Gyro plausibility check failed\n");
                value(-1).setLong(1);
            }
        }
        break;
    }
    }
}

CIOSObject *CGyroDiagBD315::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &gyroDiagClass, 1))
        return this;
    return CSeAct::cast(info);
}

void staticInit(int init, int prio) __asm__("FUN_08068c6c");
void globalInit() __asm__("FUN_08068cd4");
void globalExit() __asm__("FUN_08068cf0");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&gyroDiagClass, "CGyroDiagBD315");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&gyroDiagClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
