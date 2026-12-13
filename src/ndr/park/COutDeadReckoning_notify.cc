extern int drNoMapMatch __asm__("d_08099570");

struct CDrState {
    unsigned value;
    int id;
};

struct CDrMapMatch {
    unsigned long v[8];
};

void COutDeadReckoning::notify(CIOSObject *src, int id)
{
    if (id == -1)
        id = src->id();
    CValue &v = src->value(-1);
    debugInfo("COutDeadReckoning: id=(%08x)\n", id);
    switch (id) {
    case 0x20318: {
        CDrState m;
        src->value(-1).get(8, &m);
        CDrCmd c;
        switch (m.value) {
        case 1:
            multicoreLog(50, 2, "DEAD_RECKONING_CMD : DR_CMD_MAP_MISSMATCH\n");
            c.type = 3;
            c.id = m.id;
            c.len = 0;
            c.i = 1;
            break;
        case 0:
            multicoreLog(50, 2, "DEAD_RECKONING_CMD : DR_CMD_RESET_KALMAN\n");
            c.type = 2;
            c.id = m.id;
            c.len = 0;
            break;
        default:
            debugErr("COutDeadReckoning: unknown command %08X\n", m.value);
            return;
        }
        mAdapter.dispatch(&c);
        break;
    }
    case 0x20319: {
        CDrState m;
        src->value(-1).get(8, &m);
        CDrCmd c;
        CDrCmd c2;
        switch (m.value) {
        case 1:
            multicoreLog(50, 2, "DEAD_RECKONING_OPERATION_MODE : DR_MODE_FERRY_TRAIN\n");
            c.type = 5;
            c.id = m.id;
            c.len = 0;
            c.i = 0;
            mAdapter.dispatch(&c);
            c2.type = 4;
            c2.id = m.id;
            c2.len = 0;
            c2.i = 1;
            mAdapter.dispatch(&c2);
            break;
        case 0:
            multicoreLog(50, 2, "DEAD_RECKONING_OPERATION_MODE : DR_MODE_NORMAL\n");
            c.type = 4;
            c.id = m.id;
            c.len = 0;
            c.i = 0;
            mAdapter.dispatch(&c);
            c2.type = 5;
            c2.id = m.id;
            c2.len = 0;
            c.i = 0;
            mAdapter.dispatch(&c2);
            break;
        case 2:
            multicoreLog(50, 2, "DEAD_RECKONING_OPERATION_MODE : DR_MODE_OFF_ROAD\n");
            c.type = 4;
            c.id = m.id;
            c.len = 0;
            c.i = 0;
            mAdapter.dispatch(&c);
            c2.type = 5;
            c2.id = m.id;
            c2.len = 0;
            c2.i = 1;
            mAdapter.dispatch(&c2);
            break;
        default:
            debugErr("COutDeadReckoning: unknown operationMode %08X\n", m.value);
            break;
        }
        break;
    }
    case 0x2066a: {
        char buf[0x1b4];
        v.get(0x1b4, buf);
        send(buf, 0x1b4);
        break;
    }
    case 0x20289: {
        CDrMapMatch mm;
        src->value(-1).get(32, &mm);
        CDrCmd c;
        c.type = 1;
        c.id = mm.v[4];
        c.len = 20;
        int *d = (int *)c.data;
        d[0] = 26;
        d[1] = mm.v[4];
        d[2] = mm.v[1];
        d[3] = mm.v[0];
        ((short *)c.data)[8] = mm.v[2] / 100;
        ((short *)c.data)[9] = mm.v[3] == 1;
        if (mm.v[3] == 0 || drNoMapMatch != 0) {
            multicoreLog(50, 2, "NO MAP MATCH (%lu %lu) %lu (%lu) DR %lu (%lu %lu) %lu", mm.v[0], mm.v[1], mm.v[2],
                         mm.v[3], mm.v[4], mm.v[5], mm.v[6], mm.v[7]);
        } else {
            multicoreLog(50, 2, "MAP MATCH (%lu %lu) %lu (%lu) DR %lu (%lu %lu) %lu", mm.v[0], mm.v[1], mm.v[2],
                         mm.v[3], mm.v[4], mm.v[5], mm.v[6], mm.v[7]);
            mAdapter.dispatch(&c);
        }
        break;
    }
    case 0x205dd: {
        int x;
        src->value(-1).get(4, &x);
        mAdapter.setMode(x);
        break;
    }
    case 0x70000003: {
        int r = 0;
        switch (v.type()) {
        case 1:
            r = v.charValue();
            break;
        case 2:
            r = v.ucharValue();
            break;
        case 4:
            r = v.shortValue();
            break;
        case 5:
            r = v.ushortValue();
            break;
        case 6:
            r = v.intValue();
            break;
        case 7:
            r = v.isTrue();
            break;
        }
        if (r == 1)
            mAdapter.flush();
        break;
    }
    default:
        COutBase::notify(src, -1);
        break;
    }
}
