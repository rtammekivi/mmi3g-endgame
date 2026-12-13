int CProcessCh5::processRev(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len < 1 || len > 4) {
        if (++mRevErrors <= 10 || mRevErrors % 10 == 0)
            debugErr("CProcessCh5::processREV length error %i/%i\n", len, 4);
        return -1;
    }
    unsigned short ts;
    unsigned w[4];
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    const unsigned char *p = msg;
    m138.assign(mTime10);
    member(0x200db)->update(m138, -1);
    unsigned char dir = 0;
    unsigned i = w[3];
    unsigned v;
    unsigned char f = flags;
    do {
        switch (i) {
        case 0:
            w[0] = 0;
            if (f & 1) {
                v = *p;
                w[0] = v;
                if (v == 2)
                    dir = 1;
            }
            break;
        case 1:
            w[1] = 0;
            if (f & 1) {
                v = *p;
                w[1] = v;
                if (v == 2)
                    dir = 1;
            }
            break;
        case 2:
            w[2] = 0;
            if (f & 1) {
                v = *p;
                w[2] = v;
                if (v == 2)
                    dir = 1;
            }
            break;
        case 3:
            w[3] = 0;
            if (f & 1) {
                v = *p;
                w[3] = v;
                if (v == 2)
                    dir = 1;
            }
            break;
        }
            p++;
        f >>= 1;
    } while ((i = (unsigned char)(i + 1)) < 4);
    ts = 0;
    memcpy(&ts, msg + 4, 2);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %02X\n", getTimeMs(), "RevW4", ts, dir);
    else
        debugStd("[%010lu]!%s %04X %02X\n", getTimeMs(), "RevW4", ts, dir);
    m138.assign(dir);
    member(0x200da)->update(m138, -1);
    m138.assignByte(w[0]);
    member(0x200e3)->update(m138, -1);
    m138.assignByte(w[1]);
    member(0x200e4)->update(m138, -1);
    m138.assignByte(w[2]);
    member(0x200e5)->update(m138, -1);
    m138.assignByte(w[3]);
    member(0x200e6)->update(m138, -1);
    return 0;
}
