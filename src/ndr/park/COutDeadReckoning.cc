CDrEngine *CDrEngine::instance()
{
    if (drEngineInit)
        return drEngine;
    CDrCore *core = new CDrCore;
    CDrEngine *e = (CDrEngine *)operator new(sizeof(CDrEngine));
    CDrEngine *r = 0;
    if (e != 0) {
        e->mCore = core;
        r = e;
    }
    drEngine = r;
    drEngineInit = 1;
    return drEngine;
}

void COutDeadReckoning::send(const void *data, unsigned short len)
{
    if (len == 0)
        return;
    CDrCmd c;
    c.type = 1;
    c.id = 0;
    c.len = 0;
    memcpy(c.data, data, len);
    c.len = len;
    mAdapter.dispatch(&c);
}


extern short drDisplacement __asm__("d_080997c8");
extern int drTimeDebug __asm__("d_080997c4");

unsigned short CDrFrame::convert(unsigned short senTime, int sync)
{
    unsigned short now = COutDeadReckoning::now10();
    mC++;
    if (m8 == 0) {
        if (sync) {
            m4 = now - senTime;
            m8 = 1;
            debugInfo("TimeOffset is %d Displacement is %d\n", m4, drDisplacement);
        }
    }
    if (senTime == 0xffff)
        return COutDeadReckoning::now10();
    unsigned short t = drDisplacement + m4 + senTime;
    if (sync) {
        short diff = t - now;
        if (drTimeDebug)
            debugInfo("tmr_sec100: %u SenTime: %u Offset: %u Diff: %d\n", now, senTime, m4, diff);
        if ((unsigned short)(diff + 99) > 198) {
            m4 = now - senTime;
            t = drDisplacement + now;
            for (int i = 0; i < 32; i++)
                m10[i] = 0;
            m50 = 0;
            m52 = 0;
            debugInfo("TimeResynch is %d diff was %d\n", m4, diff);
        } else {
            unsigned short i = m50;
            short old = m10[i];
            m10[i] = diff;
            m50 = (i + 1) & 31;
            short sum = diff + (m52 - old);
            m52 = sum;
            if (sum > 160) {
                m4 -= 5;
                debugInfo("Clock drift compensation: offset decreased. New offset is %d\n", m4);
            } else if (sum < -640) {
                m4 += 20;
                debugInfo("Clock drift compensation: offset increased. New offset is %d\n", m4);
            }
        }
    }
    return t;
}
