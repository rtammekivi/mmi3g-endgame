/* asmtree-syms: _ZTV14CWheelPolarity=0x080953e8 _ZN14CWheelPolarityC1Ev=0x0807a9b8 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdlib.h>
#include "CIFFDataBlock.h"
#include "SenTrace.h"

class CSenPhalanx {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void SetDirection(int dir, int axis);
    float GetSpeed() __asm__("FUN_080742f4");
    void Trace(int level, const char *fmt, ...) __asm__("FUN_08064e44");
};

extern CSenPhalanx *senPhalanx __asm__("d_0809a86c");

struct WheelSample {
    long time;
    float speed;
};

class CWheelPolarity {
public:
    CWheelPolarity();
    virtual void Save(CIFFDataBlock *b) __asm__("FUN_0807aa5c");
    virtual void Clear() __asm__("FUN_0807aab0");
    virtual int Load(CIFFDataBlock *b) __asm__("FUN_0807aac0");
    void ResetState() __asm__("FUN_0807a9f8");
    void Reset() __asm__("FUN_0807aa0c");
    void Print() __asm__("FUN_0807aa28");
    int Quality() __asm__("FUN_0807ab30");
    void Update(int forward) __asm__("FUN_0807ab70");
    int IsReversed() __asm__("FUN_0807ac34");
    int reversed()
    {
        if (mPolarity == 0)
            return 0;
        if (mPolarity < 0 && mBack == 1)
            return 1;
        if (mPolarity > 0 && mBack == 0)
            return 1;
        return 0;
    }
    void Apply(const WheelSample *s) __asm__("FUN_0807ac78");
    void AddDistance(float d) __asm__("FUN_0807ad6c");

    short mPolarity;
    long mChanges;
    int mChanged;
    float mDistance;
    int mBack;
    int mCount;
    int mLastBack;
    int mDir;
    int mAxisDir;
};

CWheelPolarity::CWheelPolarity()
{
    mPolarity = 0;
    mChanges = 0;
    mChanged = 0;
    mDistance = 0.0f;
    mBack = 0;
    mCount = -2;
    mLastBack = 0;
    mDir = 0;
    mAxisDir = 0;
}

void CWheelPolarity::ResetState()
{
    mCount = 0;
    mBack = 0;
}

void CWheelPolarity::Reset()
{
    mPolarity = 0;
    mChanges = 0;
}

void CWheelPolarity::Print()
{
    senTrace(senTracer(), 1, "SOP CPWHEEL BACK_POLARITY %d %d", mPolarity, mChanges);
}

void CWheelPolarity::Save(CIFFDataBlock *b)
{
    int ok = 1;
    ok &= b->Add(0x190, 2, &mPolarity);
    ok &= b->Add(0x195, 4, &mChanges);
    ok &= b->Add(0x7fff, 2, &mPolarity);
}

void CWheelPolarity::Clear()
{
}

int CWheelPolarity::Load(CIFFDataBlock *b)
{
    if ((unsigned short)b->GetId() == 0x190) {
        mPolarity = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x195) {
        mChanges = b->GetULong();
        return 1;
    }
    return 0;
}

int CWheelPolarity::Quality()
{
    int r = 0;
    if (labs(mPolarity) > 2) {
        if (mChanges <= 3)
            r = 75;
        else
            r = 100;
    }
    return r;
}

void CWheelPolarity::Update(int forward)
{
    mLastBack = mBack;
    if (senPhalanx->GetSpeed() > 20.0f && Quality() == 100) {
        if (mCount > 0) {
            mCount = 2;
            mBack = 1;
        }
        if (mCount < 0) {
            mCount = -2;
            mBack = 0;
        }
    }
    if (forward != 0) {
        if (mCount < 2) {
            mCount++;
            if (mCount == 2)
                mBack = 1;
        }
    } else {
        if (mCount > -2) {
            mCount--;
            if (mCount == -2)
                mBack = 0;
        }
    }
    if (mChanged == 0 && mBack != mLastBack) {
        mChanged = 1;
        mChanges++;
    }
}

int CWheelPolarity::IsReversed()
{
    return reversed();
}

void CWheelPolarity::Apply(const WheelSample *s)
{
    int changed = mLastBack != mBack;
    if (changed || mDir == 0) {
        int d = reversed() ? -1 : 1;
        if (mDir != d) {
            mDir = d;
            senPhalanx->SetDirection(d, 0);
        }
    } else {
        if (s->speed < -0.1f) {
            if (mAxisDir != -1) {
                mAxisDir = -1;
                senPhalanx->SetDirection(0, -1);
            }
        } else if (s->speed > 0.1f) {
            if (mAxisDir != 1) {
                mAxisDir = 1;
                senPhalanx->SetDirection(0, 1);
            }
        }
    }
}
void CWheelPolarity::AddDistance(float d)
{
    mDistance += d;
    if (mDistance > 250.0f) {
        if (senPhalanx->GetSpeed() >= 40.0f) {
            if (mBack != 0) {
                mPolarity++;
                if (mPolarity > 10)
                    mPolarity = 10;
            } else {
                mPolarity--;
                if (mPolarity < -10)
                    mPolarity = -10;
            }
            mDistance = 0.0f;
        }
    }
}
