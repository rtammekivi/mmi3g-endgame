int COutBase::sendGyrSum(CValue &v)
{
    OutMsg m;
    m.type = 2;
    CValueIter it(v);
    it.reset(1);
    if (gOldGyrCalc == 0) {
        m.w[2] = it.next(0).shortValue();
        m.w[3] = it.next(0).ushortValue();
        m.w[0] = it.next(0).ushortValue();
        m.w[1] = 0;
    } else if (mA4 == 0) {
        it.next(0);
        it.next(0);
        it.next(0);
        gGyrLastCount = it.next(0).ushortValue();
        mA4 = 1;
        return 1;
    } else {
        short sum = it.next(0).shortValue();
        m.w[3] = it.next(0).ushortValue();
        m.w[0] = it.next(0).ushortValue();
        unsigned short count = it.next(0).ushortValue();
        unsigned short dt;
        if (count > gGyrLastCount)
            dt = count - gGyrLastCount;
        else
            dt = count + 0x10000 - gGyrLastCount;
        if (dt != gGyrLastDt || gGyrSumFactor == 0) {
            debugErr("COutNavCore old calcedGyrSumFactor = %i\n", gGyrSumFactor);
            gGyrSumFactor = dt * 1000u / 160;
            debugErr("COutNavCore new calcedGyrSumFactor = %i\n", gGyrSumFactor);
        }
        m.w[2] = sum * 1000 / gGyrSumFactor;
        gGyrLastCount = count;
        gGyrLastDt = dt;
    }
    send(&m, 12);
    return 1;
}

int COutBase::sendTemp(CValue &v)
{
    OutMsg m;
    int count = 0;
    m.type = 22;
    CValueIter it(v);
    it.reset(1);
    do {
        int key = 0;
        CValue e = it.next(&key);
        if (key == 0x20307) {
            if (e.type() == 9)
                memcpy(&count, e.payload(), 4);
            if (count != 8)
                debugStd("arraySize temperature error = %i)\n", count);
            short t = e.at(0).shortValue();
            m.w[1] = toTemp(t);
            m.w[2] = 1;
            send(&m, 12);
            e.at(1).shortValue();
            t = e.at(2).shortValue();
            m.w[1] = toTemp(t);
            m.w[2] = 0;
        } else if (key == 0x20316) {
            m.w[0] = e.ushortValue();
        }
    } while (!it.done());
    send(&m, 10);
    return 1;
}

void COutBase::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    CValue &v = src->value(-1);
    debugInfo("COutNavCore: id=(%08x)\n", arg);
    switch (arg) {
    case 0x10c0002:
        sendWheel(v);
        break;
    case 0x10c0003: {
        CValueIter it(v);
        it.reset(1);
        int on = it.next(0).isTrue();
        mA0 = on == 1;
        debugInfo("COutNavCore: rev=%s\n", mA0 == 1 ? "true" : "false");
        break;
    }
    case 0x10c0004:
        sendGyrSum(v);
        break;
    case 0x10c000a:
        sendStatus(v);
        break;
    case 0x10c000e:
        sendTemp(v);
        break;
    case 0x20649:
        sendGyro(v);
        break;
    case 0x205c2:
        sendRaw(v);
        break;
    case 0x2066a:
        sendGps(v);
        break;
    }
}
