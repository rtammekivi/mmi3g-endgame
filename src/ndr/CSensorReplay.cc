/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fweb */
/* asmtree-syms: _ZTV13CSensorReplay=0x0808d200 _ZN13CSensorReplayC1EiPKcS1_=0x080521c0 _ZN13CSensorReplayD1Ev=0x08052244 _ZN13CSensorReplayD0Ev=0x08052278 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN9CGpsStateC1Ev=0x0807d570 _ZN13CReplayOutputC1Ev=0x08063efc _ZN13CReplayOutputD1Ev=0x08063f38 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Et=0x08048534 _ZN6CValueC1Es=0x080485b4 _ZN6CValueC1El=0x080483b4 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueC1Ej=0x08048434 _ZN6CValueC1Eh=0x08048634 _ZN6CValueC1Eb=0x080486b4 _ZN6CValueC1Ea=0x080486b4 _ZN6CValueC1Ef=0x08048334 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1EjPKvi=0x08048894 */
#define CVALUE_IMPL
#include <string.h>
#include <arpa/inet.h>
#include "CContainer.h"
#include "CProcessGPS_hfs.h"
#include "CGpsState.h"

struct CTokenizer {
    char mData[32];
};

void tokInit(CTokenizer *t, const char *buf, int mode) __asm__("FUN_08081550");
int nmeaParse(CGpsState *s, CTokenizer *t, CGpsData *out, unsigned short len) __asm__("FUN_0807f31c");

class CReplayOutput {
public:
    CReplayOutput();
    ~CReplayOutput();
    unsigned short wheel(unsigned short v, int n) __asm__("FUN_08063f6c");
    char mData[0x54];
};

struct CReplayUbx {
    short time;
    unsigned char cls;
    unsigned char id;
    short len;
    unsigned char ckA;
    unsigned char ckB;
    char payload[0x1a8];
};

struct CReplayRecord {
    short s0;
    short s2;
    short s4;
    short s6;
    short s8;
    short sa;
    short sc;
    short se;
};

struct CReplayNmea {
    short s0;
    short s2;
    unsigned u04;
    int i08;
    int i0c;
    int i10;
    short time;
    short h16;
    short h18;
    short h1a;
    short h1c;
    short h1e;
    short h20;
    short h22;
    short h24;
    short h26;
    short h28;
    int lat;
    int lon;
    int i34;
    int i38;
    int i3c;
    int i40;
    short h44;
    short h46;
    short h48;
    short h4a;
    short h4c;
    short h4e;
    unsigned u50[19];
};

extern int replayStarted __asm__("d_08099784");
CContainer *rootObject() __asm__("FUN_08048abc");

class CSensorReplay : public CContainer {
public:
    CSensorReplay(int id, const char *name, const char *b);
    virtual ~CSensorReplay();
    virtual int reconstruct(const CValue &v) __asm__("FUN_08053b94");
    virtual int replayGps() __asm__("FUN_08052884");
    virtual int replaySpeed() __asm__("FUN_080526a4");
    virtual int replayGyro() __asm__("FUN_08052bd4");
    virtual int replayWheel() __asm__("FUN_08052504");
    virtual int replayCh5() __asm__("FUN_0805381c");
    virtual int replayNmea() __asm__("FUN_08052e1c");
    virtual int replayText() __asm__("FUN_08052394");

    int load(const CValue &v) __asm__("FUN_080522b8");
    int read(void *dst, unsigned n) __asm__("FUN_0805232c");
    int readU16(unsigned short *v) __asm__("FUN_08052434");
    int readS16(short *v) __asm__("FUN_0805249c");
    int readU32(unsigned *v) __asm__("FUN_08052b6c");
    int readS32(int *v) __asm__("FUN_08052db4");
    int readU8(unsigned char *v)
    {
        int r = 0;
        if (mPos != -1 && (unsigned)mPos < mLen) {
            *v = mBuf[mPos];
            mPos++;
            r = 1;
        }
        return r;
    }

    char mBuf[0x1b0];
    int m23c;
    int mPos;
    unsigned mLen;
    int mKind;
    union {
        char mText[0x1b0];
        CReplayRecord mRec;
        CReplayUbx mUbx;
        CReplayNmea mNmea;
    };
    CReplayOutput mOut;
    CGpsData mGps;
    CGpsState mState;
};

int CGpsState::nmea(const char *buf, CGpsData *out, unsigned short len)
{
    CTokenizer t;
    tokInit(&t, buf, 0);
    return nmeaParse(this, &t, out, len);
}

CSensorReplay::CSensorReplay(int id, const char *name, const char *b)
    : CContainer(id, name, b), mPos(-1), mLen(0)
{
    mKind = 0;
    memset(&mGps, 0, sizeof(mGps));
    memset(&mState, 0, sizeof(mState));
}

CSensorReplay::~CSensorReplay()
{
}

int CSensorReplay::load(const CValue &v)
{
    int r = 0;
    CValue &w = const_cast<CValue &>(v);
    if ((unsigned)w.size() <= sizeof(mBuf) + 4) {
        mLen = w.get(sizeof(mBuf) + 4, mBuf);
        mPos = 0;
        r = 1;
    } else {
        mLen = 0;
        mPos = -1;
    }
    return r;
}

int CSensorReplay::read(void *dst, unsigned n)
{
    int r = 0;
    if ((mPos != -1 && dst != 0) != 0) {
        if ((unsigned)mPos < mLen) {
            unsigned avail = mLen - mPos;
            if ((n != 0 && n <= avail) != 0)
                avail = n;
            memcpy(dst, mBuf + mPos, avail);
            r = 1;
            mPos += n;
        }
    }
    return r;
}

int CSensorReplay::readU16(unsigned short *v)
{
    int r = 0;
    if (mPos != -1 && (unsigned)mPos < mLen) {
        unsigned p = (mPos + 1) & ~1;
        *v = ntohs(*(unsigned short *)(mBuf + p));
        r = 1;
        mPos = p + 2;
    }
    return r;
}

int CSensorReplay::readS16(short *v)
{
    int r = 0;
    if (mPos != -1 && (unsigned)mPos < mLen) {
        unsigned p = (mPos + 1) & ~1;
        *v = ntohs(*(unsigned short *)(mBuf + p));
        r = 1;
        mPos = p + 2;
    }
    return r;
}

int CSensorReplay::readU32(unsigned *v)
{
    int r = 0;
    if (mPos != -1 && (unsigned)mPos < mLen) {
        unsigned p = (mPos + 3) & ~3;
        *v = ntohl(*(unsigned *)(mBuf + p));
        r = 1;
        mPos = p + 4;
    }
    return r;
}

int CSensorReplay::readS32(int *v)
{
    int r = 0;
    if (mPos != -1 && (unsigned)mPos < mLen) {
        unsigned p = (mPos + 3) & ~3;
        *v = ntohl(*(unsigned *)(mBuf + p));
        r = 1;
        mPos = p + 4;
    }
    return r;
}

int CSensorReplay::replayText()
{
    int r = read(mText, 0);
    if (r == 1) {
        member(0x205c2)->update(CValue(mText), -1);
        notifyMembers();
    } else
        mKind = 0;
    return r;
}

int CSensorReplay::reconstruct(const CValue &v)
{
    int r = 0;
    int kind;
    if (const_cast<CValue &>(v).type() == 10 && load(v) != 0 && readS32(&kind) != 0) {
        mKind = kind;
        switch (kind) {
        case 1:
            r = replayGps();
            break;
        case 2:
            r = replaySpeed();
            break;
        case 3:
            r = replayGyro();
            break;
        case 22:
            r = replayWheel();
            break;
        case 4:
        case 21:
            r = replayCh5();
            break;
        case 28:
            r = replayNmea();
            break;
        case 5:
            r = replayText();
            break;
        }
    }
    return r;
}

int CSensorReplay::replayWheel()
{
    int r = 0;
    if (readS16(&mRec.s0) != 0 && readU16((unsigned short *)&mRec.s2) != 0 && readS16(&mRec.s4) != 0)
        r = 1;
    if (r == 1) {
        mRec.s0 = mOut.wheel(mRec.s0, 1);
        if (replayStarted == 0) {
            CContainer *root = rootObject();
            root->member(0x7c000102)->update(CValue(1L), -1);
            root->member(0x7c000101)->update(CValue(1L), -1);
            replayStarted = r;
        }
        member(0x20316)->update(CValue((unsigned short)mRec.s0), -1);
        member(0x20307)->update(CValue(mRec.s2), -1);
        notifyMembers();
    } else
        mKind = 0;
    return r;
}

int CSensorReplay::replaySpeed()
{
    int r = 0;
    if (readS16(&mRec.s0) != 0 && readS16(&mRec.s2) != 0 && readU16((unsigned short *)&mRec.s4) != 0 &&
        readS16(&mRec.s6) != 0)
        r = 1;
    if (r == 1) {
        mRec.s0 = mOut.wheel(mRec.s0, 1);
        if (replayStarted == 0) {
            CContainer *root = rootObject();
            root->member(0x7c000102)->update(CValue(1L), -1);
            root->member(0x7c000101)->update(CValue(1L), -1);
            replayStarted = r;
        }
        member(0x200de)->update(CValue((unsigned short)mRec.s0), -1);
        member(0x200dc)->update(CValue(mRec.s4), -1);
        member(0x200dd)->update(CValue((unsigned short)mRec.s6), -1);
        notifyMembers();
    } else
        mKind = 0;
    return r;
}

int CSensorReplay::replayGps()
{
    int r = 0;
    if (readS16(&mRec.s0) != 0 && readS16(&mRec.s4) != 0 && readS16(&mRec.s6) != 0 && readS16(&mRec.s8) != 0 &&
        readS16(&mRec.sa) != 0 && readS16(&mRec.sc) != 0 && readS16(&mRec.s2) != 0)
        r = 1;
    if (r == 1) {
        mRec.s0 = mOut.wheel(mRec.s0, 1);
        if (replayStarted == 0) {
            CContainer *root = rootObject();
            root->member(0x7c000102)->update(CValue(1L), -1);
            root->member(0x7c000101)->update(CValue(1L), -1);
            replayStarted = r;
        }
        member(0x200db)->update(CValue((unsigned short)mRec.s0), -1);
        member(0x200da)->update(CValue((unsigned char)((unsigned short)mRec.s2 >> 15)), -1);
        member(0x200d9)->update(CValue((unsigned short)mRec.s0), -1);
        member(0x200d2)->update(CValue((unsigned short)mRec.s4), -1);
        member(0x200d3)->update(CValue((unsigned short)mRec.s6), -1);
        member(0x200d4)->update(CValue((unsigned short)mRec.s8), -1);
        member(0x200d5)->update(CValue((unsigned short)mRec.sa), -1);
        notifyMembers();
    } else
        mKind = 0;
    return r;
}

int CSensorReplay::replayGyro()
{
    int r = 0;
    if (readS16(&mRec.s0) != 0 && readS16(&mRec.s2) != 0 && readU32((unsigned *)&mRec.s4) != 0 &&
        readS16(&mRec.s8) != 0)
        r = 1;
    if (r == 1) {
        mRec.s0 = mOut.wheel(mRec.s0, 1);
        if (replayStarted == 0) {
            CContainer *root = rootObject();
            root->member(0x7c000102)->update(CValue(1L), -1);
            root->member(0x7c000101)->update(CValue(1L), -1);
            replayStarted = r;
        }
        member(0x200e2)->update(CValue((unsigned short)mRec.s0), -1);
        member(0x200df)->update(CValue(*(int *)&mRec.s4), -1);
        member(0x200e1)->update(CValue((unsigned short)mRec.s8), -1);
        notifyMembers();
    } else
        mKind = 0;
    return r;
}

int CSensorReplay::replayCh5()
{
    int r = 0;
    int ok = 0;
    switch (mKind) {
    case 4: {
        int n;
        if (readS16(&mRec.s0) != 0 && readS32(&n) != 0 && read(mText + 2, n) != 0)
            r = 1;
        if (r == 1) {
            unsigned short len = mOut.wheel(mRec.s0, 0);
            mRec.s0 = len;
            ok = mState.nmea(mText + 2, &mGps, len);
        }
        break;
    }
    case 21: {
        int u = 0;
        if (readS16(&mUbx.time) != 0 && readU8(&mUbx.cls) != 0 && readU8(&mUbx.id) != 0 &&
            readS16(&mUbx.len) != 0 && readU8(&mUbx.ckA) != 0 && readU8(&mUbx.ckB) != 0 &&
            read(mUbx.payload, (unsigned short)mUbx.len) != 0)
            u = 1;
        r = u;
        if (r == 1) {
            mUbx.time = mOut.wheel(mUbx.time, 0);
            ok = mState.ubx(&mUbx, &mGps, 1);
        }
        break;
    }
    }
    if (r == 1) {
        if (replayStarted == 0) {
            CContainer *root = rootObject();
            root->member(0x7c000102)->update(CValue(1L), -1);
            root->member(0x7c000101)->update(CValue(1L), -1);
            replayStarted = r;
        }
        member(0x2066a)->update(CValue(0x1b4, &mKind, 0), -1);
        if (ok != 0)
            rootObject()->member(0x7c000103)->reconstruct(CValue(0x1b0, &mGps, 0));
        notifyMembers();
    } else
        mKind = 0;
    return r;
}

static inline signed char nextPart(float &f)
{
    signed char v = (signed char)(int)f;
    f -= (int)f;
    f *= 60.0f;
    return v;
}

int CSensorReplay::replayNmea()
{
    int r = 0;
    if (readU32(&mNmea.u04) != 0 &&
        readS32(&mNmea.i08) != 0 &&
        readS32(&mNmea.i0c) != 0 &&
        readS32(&mNmea.i10) != 0 &&
        readS16(&mNmea.time) != 0 &&
        readU16((unsigned short *)&mNmea.h16) != 0 &&
        readU16((unsigned short *)&mNmea.h18) != 0 &&
        readU16((unsigned short *)&mNmea.h1a) != 0 &&
        readU16((unsigned short *)&mNmea.h1c) != 0 &&
        readU16((unsigned short *)&mNmea.h1e) != 0 &&
        readU16((unsigned short *)&mNmea.h20) != 0 &&
        readU16((unsigned short *)&mNmea.h22) != 0 &&
        readU16((unsigned short *)&mNmea.h24) != 0 &&
        readU16((unsigned short *)&mNmea.h26) != 0 &&
        readU16((unsigned short *)&mNmea.h28) != 0 &&
        readU32((unsigned *)&mNmea.lat) != 0 &&
        readU32((unsigned *)&mNmea.lon) != 0 &&
        readU32((unsigned *)&mNmea.i34) != 0 &&
        readU32((unsigned *)&mNmea.i38) != 0 &&
        readU32((unsigned *)&mNmea.i3c) != 0 &&
        readU32((unsigned *)&mNmea.i40) != 0 &&
        readU16((unsigned short *)&mNmea.h44) != 0 &&
        readU16((unsigned short *)&mNmea.h46) != 0 &&
        readU16((unsigned short *)&mNmea.h48) != 0 &&
        readU16((unsigned short *)&mNmea.h4a) != 0 &&
        readU16((unsigned short *)&mNmea.h4c) != 0 &&
        readU16((unsigned short *)&mNmea.h4e) != 0 &&
        readU32(&mNmea.u50[0]) != 0 &&
        readU32(&mNmea.u50[1]) != 0 &&
        readU32(&mNmea.u50[2]) != 0 &&
        readU32(&mNmea.u50[3]) != 0 &&
        readU32(&mNmea.u50[4]) != 0 &&
        readU32(&mNmea.u50[5]) != 0 &&
        readU32(&mNmea.u50[6]) != 0 &&
        readU32(&mNmea.u50[7]) != 0 &&
        readU32(&mNmea.u50[8]) != 0 &&
        readU32(&mNmea.u50[9]) != 0 &&
        readU32(&mNmea.u50[10]) != 0 &&
        readU32(&mNmea.u50[11]) != 0 &&
        readU32(&mNmea.u50[12]) != 0 &&
        readU32(&mNmea.u50[13]) != 0 &&
        readU32(&mNmea.u50[14]) != 0 &&
        readU32(&mNmea.u50[15]) != 0 &&
        readU32(&mNmea.u50[16]) != 0 &&
        readU32(&mNmea.u50[17]) != 0 &&
        readU32(&mNmea.u50[18]) != 0)
        r = 1;
    if (r == 1) {
        float f;
        signed char d;
        signed char m;
        signed char sec;
        mNmea.time = mOut.wheel(mNmea.time, 0);
        mNmea.s0 = *(short *)&r;
        mNmea.s2 = 0;
        if (replayStarted == 0) {
            CContainer *root = rootObject();
            root->member(0x7c000102)->update(CValue(1L), -1);
            root->member(0x7c000101)->update(CValue(1L), -1);
            replayStarted = r;
        }
        member(0x2066a)->update(CValue(0x1b4, &mKind, 0), -1);
        member(0x200c5)->update(CValue(mNmea.h28), -1);
        member(0x200af)->update(CValue((unsigned char)mNmea.i10), -1);
        unsigned date = mNmea.h16 << 16 | (mNmea.h18 << 8 & 0xff00) | (unsigned char)mNmea.h1a;
        member(0x200b2)->update(CValue(date), -1);
        member(0x200b1)->update(CValue((unsigned char)0), -1);
        member(0x200be)->update(CValue(mNmea.h44), -1);
        member(0x200ae)->update(CValue((unsigned char)mNmea.i08), -1);
        member(0x200c1)->update(CValue(mNmea.h48), -1);
        member(0x200bf)->update(CValue(mNmea.i34), -1);
        member(0x200c3)->update(CValue(0.0f), -1);
        member(0x200b3)->update(CValue(mNmea.lat), -1);
        f = mNmea.lat;
        f /= 1000000.0f;
        d = nextPart(f);
        m = nextPart(f);
        sec = nextPart(f);
        member(0x200b4)->update(CValue(d), -1);
        member(0x200b5)->update(CValue(m), -1);
        member(0x200b6)->update(CValue(sec), -1);
        member(0x200b7)->update(CValue(mNmea.lon), -1);
        f = mNmea.lon;
        f /= 1000000.0f;
        d = nextPart(f);
        m = nextPart(f);
        sec = nextPart(f);
        member(0x200b8)->update(CValue(d), -1);
        member(0x200b9)->update(CValue(m), -1);
        member(0x200ba)->update(CValue(sec), -1);
        member(0x200c0)->update(CValue(mNmea.h4c), -1);
        member(0x200bb)->update(CValue(mNmea.h26), -1);
        member(0x200bc)->update(CValue(mNmea.h24), -1);
        member(0x200bd)->update(CValue(mNmea.i3c), -1);
        unsigned time = mNmea.h1c << 24 | (unsigned char)mNmea.h1e << 16 | (mNmea.h20 << 8 & 0xff00);
        member(0x200b0)->update(CValue(time), -1);
        member(0x200f7)->update(CValue((unsigned)(unsigned short)mNmea.time), -1);
        member(0x200c2)->update(CValue(mNmea.h4a), -1);
        member(0x200c4)->update(CValue((unsigned short)mNmea.u04), -1);
        notifyMembers();
    } else
        mKind = 0;
    return r;
}
