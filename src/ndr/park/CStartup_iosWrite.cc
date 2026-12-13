int CNdrSystem::iosWrite(int id, int type, int len, const void *data)
{
    debugErr("iosWrite: id(0x%08X), requestType(0x%04X), paramLength (%d), pData(0x%08X)\n", id, type, len, data);
    unsigned start = getTimeMs();
    if (data == 0)
        return 0;
    if (len != 0 && traceLevel() == 3) {
        char line[256] = "input data: 0x";
        char hb[4] = { 0 };
        const unsigned char *p = (const unsigned char *)data;
        unsigned i;
        if ((unsigned)len > 24) {
            for (i = 0; i < 24; i++) {
                sprintf(hb, "%02X ", *p++);
                strcat(line, hb);
            }
        } else {
            for (i = 0; i < (unsigned)len; i++) {
                sprintf(hb, "%02X ", *p++);
                strcat(line, hb);
            }
        }
        debugInfo("%s\n", line);
    }
    bool b;
    unsigned char uc;
    short s;
    unsigned short us;
    long l;
    int n;
    unsigned u;
    float f;
    int key1;
    int key2;
    lock(this->id());
    CIOSObject *obj = rootObject()->member(id);
    if (obj->cast(&errorObjectClass) != 0) {
        debugErr("WARNING: iosWrite: unknown object id, setValue() on 0x%08X failed\n", id);
        if (type == 0x2000) {
            CStartup *st = (CStartup *)rootObject()->member(0x201ed);
            if (st->cast(&startupClass) != 0 && st->value(-1).intValue() < startupReady)
                st->add(id, rootObject()->member(0x7c000005));
        } else if (type == 0x2001) {
            CStartup *st = (CStartup *)rootObject()->member(0x201ed);
            if (st->cast(&startupClass) != 0 && st->value(-1).intValue() < startupReady)
                st->remove(id, rootObject()->member(0x7c000005));
        }
        type = -1;
    }
    int ret = len;
    switch (type) {
    case 0:
    {
        CValue &cv = value(-1);
        cv.setRaw(len, data);
        setValue(obj, id, cv);
        break;
    }
    case 1:
        memcpy(&b, data, 1);
        setValue(obj, id, CValue(b));
        break;
    case 2:
        memcpy(&uc, data, 1);
        setValue(obj, id, CValue(uc));
        break;
    case 3:
        memcpy(&l, data, 4);
        setValue(obj, id, CValue(l));
        break;
    case 4:
        memcpy(&s, data, 2);
        setValue(obj, id, CValue(s));
        break;
    case 5:
        memcpy(&us, data, 2);
        setValue(obj, id, CValue(us));
        break;
    case 6:
        memcpy(&n, data, 4);
        setValue(obj, id, CValue(n));
        break;
    case 7:
        memcpy(&u, data, 4);
        setValue(obj, id, CValue(u));
        break;
    case 8:
        memcpy(&f, data, 4);
        setValue(obj, id, CValue(f));
        break;
    case 11:
        setValue(obj, id, CValue(len, data, 0));
        break;
    case 0x30:
        obj->invalidate();
        obj->notifyListeners();
        ret = 0;
        debugInfo("iosWrite: clearValue() on %08x\n", id);
        break;
    case 0x40: {
        CValue v(len, data, 0);
        int r = obj->setMode(v.intValue());
        if (r != 0)
            debugInfo("iosWrite: setMode(%ul) on %08x\n", *(const unsigned char *)data, id);
        else
            debugInfo("Info: iosWrite: setMode(%ul) on %08x failed\n", *(const unsigned char *)data, id);
        break;
    }
    case 0x70:
        if (obj->cast(&startupClass) != 0 && (ret = ((CStartup *)obj)->run()) >= 0) {
            obj->invalidate();
            obj->notifyListeners();
        }
        break;
    case 0x71:
    case 0x72:
        break;
    case 0x2000:
        if (obj->addListener(rootObject()->member(0x7c000005), -1) == 1) {
            ret = 0;
            debugInfo("iosWrite: setNotification() on %08x\n", id);
        } else {
            ret = -1;
            debugInfo("Info: iosWrite: setNotification() on %08x failed\n", id);
        }
        break;
    case 0x2001:
        obj->removeListener(rootObject()->member(0x7c000005), -1);
        ret = 0;
        debugInfo("iosWrite: removeNotification() on %08x\n", id);
        break;
    case 0x4000: {
        unsigned idx = 0;
        CValue req;
        req.setRaw(len, data);
        if (req.type() == 11) {
            CValueIter it(req);
            it.reset(1);
            if (!it.done()) {
                key1 = -1;
                idx = it.next(&key1).isTrue();
            }
            if (obj->value(id).add(1, idx) == 1) {
                obj->invalidate();
                obj->notifyListeners();
            } else
                ret = -1;
        } else
            ret = -1;
        break;
    }
    case 0x4001: {
        unsigned idx = 0;
        CValue req;
        req.setRaw(len, data);
        if (req.type() == 11) {
            CValueIter it(req);
            it.reset(1);
            key2 = -1;
            CValue val;
            if (!it.done())
                idx = it.next(&key2).isTrue();
            if (!it.done())
                val = it.next(&key2);
            if (obj->value(id).setElement(&val, idx) == 1) {
                obj->invalidate();
                obj->notifyListeners();
            } else
                ret = -1;
        } else
            ret = -1;
        break;
    }
    default:
        ret = len;
        break;
    }
    unlock();
    checkTimeDbg(start, 1, "Ndr::CIOSubsystem write");
    return ret;
}
