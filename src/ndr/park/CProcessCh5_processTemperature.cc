int CProcessCh5::processTemperature(unsigned char id, const unsigned char *msg, unsigned short len,
                                    unsigned char flags)
{
    if (len != 16) {
        if (++mTempErrors <= 10 || mTempErrors % 10 == 0)
            debugErr("CProcessCh5::processTEMPERATURE length error %u/%i/%ld\n", len, 16, mTempErrors);
        return -1;
    }
    m138.assign(mTime10);
    member(0x20316)->update(m138, -1);
    unsigned short ts = 0;
    if (msg != 0)
        memcpy(&ts, msg + 16, 2);
    short t[8] = { 0 };
    const unsigned char *p = msg;
    unsigned char f = flags;
    for (unsigned char i = 0; i < 8; i++) {
        if (f & 1) {
            memcpy(&t[i], p, 2);
            member(0x20307)->value(-1).setElement(&CValue(t[i]), i);
        }
        p += 2;
        f >>= 1;
    }
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i)\n",
                  getTimeMs(), "Temperature", ts, (unsigned short)t[0], t[0], (unsigned short)t[1], t[1],
                  (unsigned short)t[2], t[2], (unsigned short)t[3], t[3], (unsigned short)t[4], t[4],
                  (unsigned short)t[5], t[5], (unsigned short)t[6], t[6], (unsigned short)t[7], t[7]);
    else
        debugStd("[%010lu]!%s %04X %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i) %.04X(%i)\n",
                 getTimeMs(), "Temperature", ts, (unsigned short)t[0], t[0], (unsigned short)t[1], t[1],
                 (unsigned short)t[2], t[2], (unsigned short)t[3], t[3], (unsigned short)t[4], t[4],
                 (unsigned short)t[5], t[5], (unsigned short)t[6], t[6], (unsigned short)t[7], t[7]);
    return 0;
}
