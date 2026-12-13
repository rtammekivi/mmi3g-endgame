int CValueQueue::read(int handle, void **buf)
{
    CValue *v = (CValue *)readValue(handle);
    int n;
    if (v->scalar() != 0 || v->type() != 0) {
        n = v->totalSize();
        if (mRead[handle] != -1) {
            mPos[handle] -= n;
            if (mPos[handle] < 0)
                mPos[handle] = 0;
        }
    } else {
        n = 0;
    }
    if (mRead[handle] != -1) {
        if (++mRead[handle] >= mSize)
            mRead[handle] = 0;
    }
    if (strnicmp((const char *)name().payload(), "MSQ", 3) != 0) {
        if (buf != 0)
            *buf = v->header();
        return n;
    }
    if (buf != 0)
        *buf = v->payload();
    n -= 8;
    return n < 0 ? 0 : n;
}
