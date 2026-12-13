/* asmtree-syms: _ZN6CValueC1EiiPKv=0x08048760 _ZN6CValueD1Ev=0x08046a20 */
static inline int valueType(int t)
{
    switch (t) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 8: return 10;
    }
    return 0;
}

static inline int valueSize(int t)
{
    switch (t) {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 2;
    case 4: return 2;
    case 5: return 4;
    case 6: return 4;
    case 7: return 4;
    }
    return 0;
}

int CIDNode::write(int off, const char *buf, int n, iofunc_attr_t *a)
{
    if (buf == 0 || (mObject == 0 || off != 0) != 0) {
        traceOut(75, 1, "write failed: IDNode 0x%p, buffer 0x%p, object 0x%p, offset %d", this, buf, mObject, off);
        return -1;
    }
    int type;
    int size;
    if (m36 == 9) {
        CValue &v = mObject->value(-1);
        size = v.size();
        type = v.type();
        switch (type) {
        case 0:
            type = 10;
            size = n;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (n != size) {
                traceOut(75, 1, "write failed: IDNode 0x%p, can not write %d bytes to %d must be %d", this, n, type, size);
                return -1;
            }
            break;
        case 9:
            traceOut(75, 1, "write failed: IDNode 0x%p, can not write to CValue array", this);
            return -1;
        case 10:
            size = n;
            break;
        case 11:
            traceOut(75, 1, "write failed: IDNode 0x%p, can not write to SUB container", this);
            return -1;
        default:
            traceOut(75, 1, "write failed: IDNode 0x%p, unknown type %d", this, type);
            return -1;
        }
    } else {
        type = valueType(m36);
        size = n;
        if ((unsigned)(type - 1) < 8)
            size = valueSize(m36);
    }
    CValue v(type, size, buf);
    mObject->update(v, -1);
    mObject->notifyListeners();
    return size;
}
