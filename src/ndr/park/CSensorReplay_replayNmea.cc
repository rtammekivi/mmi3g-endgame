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
    {
        float f = mNmea.lat;
        f /= 1000000.0f;
        signed char d = (signed char)(int)f;
        f -= (int)f;
        f *= 60.0f;
        signed char m = (signed char)(int)f;
        f -= (int)f;
        f *= 60.0f;
        signed char sec = (signed char)(int)f;
        member(0x200b4)->update(CValue(d), -1);
        member(0x200b5)->update(CValue(m), -1);
        member(0x200b6)->update(CValue(sec), -1);
    }
        member(0x200b7)->update(CValue(mNmea.lon), -1);
    {
        float f = mNmea.lon;
        f /= 1000000.0f;
        signed char d = (signed char)(int)f;
        f -= (int)f;
        f *= 60.0f;
        signed char m = (signed char)(int)f;
        f -= (int)f;
        f *= 60.0f;
        signed char sec = (signed char)(int)f;
        member(0x200b8)->update(CValue(d), -1);
        member(0x200b9)->update(CValue(m), -1);
        member(0x200ba)->update(CValue(sec), -1);
    }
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
