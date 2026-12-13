struct Ch5GyroMsg {
    unsigned time;
    unsigned short ticks;
};

struct Ch5GyroRec {
    int value;
    unsigned short count;
};

int CProcessCh5::processGyro(unsigned char id, const unsigned char *msg, unsigned short len, unsigned char flags)
{
    if (len != 6) {
        debugErr("CProcessCh5::processGYRO length error data/length received %i/%i\n", len, 6);
        return -1;
    }
    const Ch5GyroMsg *g = (const Ch5GyroMsg *)msg;
    m138.assign(mTime10);
    member(0x200de)->update(m138, -1);
    CIOSObject *angle = member(0x200dc);
    short a = angle->value(-1).shortValue();
    CIOSObject *count = member(0x200dd);
    unsigned short n = count->value(-1).ushortValue();
    if (mGyroInit == 0) {
        mGyroInit = 1;
    } else {
        unsigned short d = g->ticks - mGyroTicks;
        if (d != 0) {
            unsigned t = g->time - mGyroTime + mGyroRest;
            if (m134 & 1)
                a = a + t / d - 512;
            else
                a = a - t / d + 512;
            mGyroRest = t % d;
            n++;
        }
        m138.assign((int)a);
        angle->update(m138, -1);
    }
    mGyroTicks = g->ticks;
    mGyroTime = g->time;
    m138.assign(n);
    count->update(m138, -1);
    unsigned short ts = 0;
    memcpy(&ts, msg + 6, 2);
    member(0x21100)->update(CValue(ts), -1);
    Ch5GyroRec rec;
    rec.value = a;
    rec.count = n;
    CGpsLog::instance()->write(2, 1, mTime, &rec, sizeof rec);
    if (ch5StdTrace == 0)
        debugInfo("[%010lu]!%s %04X %04X %08X\n", getTimeMs(), "IGyro", ts, g->ticks, g->time);
    else
        debugStd("[%010lu]!%s %04X %04X %08X\n", getTimeMs(), "IGyro", ts, g->ticks, g->time);
    return 0;
}
