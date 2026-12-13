int CNdrSystem::iosRead(int id, int type, int len, const void *data, void **out)
{
    unsigned start = getTimeMs();
    if ((data == 0 || out == 0) != 0)
        return 0;
    lock(this->id());
    CIOSObject *obj = rootObject()->member(id);
    CValue &v = value(-1);
    v = invalidValue;
    int ret = 0;
    debugErr("iosRead: id(0x%08X), requestType(0x%04X), paramLength (%d)\n", id, type, len);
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
    if (obj->cast(&errorObjectClass) != 0) {
        debugErr("ERROR: iosRead: unknown object id, getValue() on 0x%08X failed\n", id);
        v = invalidValue;
        *out = v.header();
        ret = v.totalSize();
    } else {
        switch (type) {
        case 0:
        case 11:
            v = obj->value(id);
            break;
        case 1:
            v.assignChar(obj->value(id).charValue());
            break;
        case 2:
            v.assign(obj->value(id).ucharValue());
            break;
        case 3:
            v.assign((long)obj->value(id).boolValue());
            break;
        case 4:
            v.assign(obj->value(id).shortValue());
            break;
        case 5:
            v.assign(obj->value(id).ushortValue());
            break;
        case 6:
            v.assignInt(obj->value(id).intValue());
            break;
        case 7:
            v.assignUInt(obj->value(id).isTrue());
            break;
        case 8:
            v.assignFloat(obj->value(id).floatValue());
            break;
        case 0x40:
            v.assignInt(obj->mode());
            break;
        case 0x1000:
            v = obj->name();
            break;
        case 0x1001:
            v = obj->v52();
            break;
        case 0x1002:
            v = obj->v68();
            break;
        case 0x4002: {
            unsigned idx = 0;
            CValue req;
            req.setRaw(len, data);
            if (req.type() == 11) {
                CValueIter it(req);
                it.reset(1);
                int key = -1;
                if (!it.done())
                    idx = it.next(&key).isTrue();
                v = obj->value(id).at(idx);
                *out = v.header();
                ret = v.totalSize();
            } else
                debugErr("iosRead: GET_AT_INDEX failed!\n");
            goto done;
        }
        default:
            v = invalidValue;
            break;
        }
        *out = v.header();
        ret = v.totalSize();
    }
done:
    if (ret != 0 && traceLevel() == 3) {
        char line[256] = "iosRead returned data: 0x";
        char hb[4] = { 0 };
        const unsigned char *p = (const unsigned char *)*out;
        unsigned i;
        if ((unsigned)ret > 24) {
            for (i = 0; i < 24; i++) {
                sprintf(hb, "%02X ", *p++);
                strcat(line, hb);
            }
        } else {
            for (i = 0; i < (unsigned)ret; i++) {
                sprintf(hb, "%02X ", *p++);
                strcat(line, hb);
            }
        }
        debugInfo("%s\n", line);
    }
    unlock();
    checkTimeDbg(start, 1, "Ndr::CIOSubsystem read");
    return ret;
}
