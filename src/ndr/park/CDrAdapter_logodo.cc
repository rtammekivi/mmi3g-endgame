extern unsigned gLastLog __asm__("d_080997d0");

struct DrRaw {
    int lat;
    int lon;
    int head;
    float b4;
    int c7;
    int ac;
    int aa;
    int a8;
    int a4;
    int a0;
    float c[7];
};

void CDrAdapter::LogOdo(const SenRec *r)
{
    int prev = mOdo.d.mc;
    unsigned now = getTimeMs();
    char buf[0x200];
    if (mLog.Encode(r, buf, 0x200))
        traceOut(50, 2, "%s", buf);
    if (mMapFeedback == 0 || now - gLastLog > 2000 || m12d4 != 0) {
        gLastLog = now;
        m12d4 = 0;
        GpsData *g = &mGps.d;

        traceOut(50, 2, "POS DR  %10.10u %11.11u %5.5u %5.5u %u\n", (unsigned)(r->fd38 * 100000.0f),
                 (unsigned)(r->fd3c * 100000.0f), r->b0, (int)(r->fc[7] + 0.5f), prev);
        traceOut(50, 2, "POS GPS %10.10u %11.11u %5.5u %5.5u\n", g->m_x30 / 10, g->m_x34 / 10,
                 (short)(g->m_x48 / 10), g->m_x40 / 100);
        unsigned long a[11];
        a[0] = (int)(r->fd38 * 100000.0f);
        a[1] = (int)(r->fd3c * 100000.0f);
        int h = 90 - r->b0;
        if (h < 0)
            h += 360;
        a[2] = h * 100;
        a[3] = (int)(r->fc[7] + 0.5);
        a[4] = r->ac;
        a[5] = r->aa;
        a[6] = r->a0;
        a[7] = g->m_x30 / 10;
        a[8] = g->m_x34 / 10;
        a[9] = g->m_x48 * 10;
        a[10] = rootObject()->member(0x200ae)->value(-1).intValue();
        CValue v(sizeof a, a, 0);
        rootObject()->member(0x2028a)->update(v, -1);
        traceOut(50, 2, "DR %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", a[0], a[1], a[2], a[3], a[4], a[5],
                 a[6], a[7], a[8], a[9], a[10]);
        DrRaw s;
        s.lat = (int)(r->fd38 * 100000.0f);
        s.lon = (int)(r->fd3c * 100000.0f);
        s.head = r->b0 * 100;
        s.b4 = r->fb4;
        s.c7 = (int)(r->fc[7] + 0.5);
        s.ac = r->ac;
        s.aa = r->aa;
        s.a8 = r->a8;
        s.a4 = r->a4;
        s.a0 = r->a0;
        s.c[0] = r->fc[0];
        s.c[1] = r->fc[1];
        s.c[2] = r->fc[2];
        s.c[3] = r->fc[3];
        s.c[4] = r->fc[4];
        s.c[5] = r->fc[5];
        s.c[6] = r->fc[6];
        gResetId = r->a0;
        CValue raw(sizeof s, &s, 0);
        rootObject()->member(0x20317)->update(v, -1);
        rootObject()->member(0x2028a)->notifyListeners();
        rootObject()->member(0x20317)->notifyListeners();
    }
    mOdo.d = *(const SenOdo *)r;
    CValue v(sizeof(SenOdo), &mOdo.d, 0);
    rootObject()->member(0x205c4)->update(v, -1);
    rootObject()->member(0x205c4)->notifyListeners();
}
