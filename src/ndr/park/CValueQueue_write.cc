int CValueQueue::write(const void *buf, unsigned n)
{
    int r;
    if (strnicmp((const char *)name().payload(), "MSQ", 3) == 0) {
        CValue *v = &mValue;
        v->setBytes(buf, n);
        r = put(v->header(), v->totalSize());
        n = v->totalSize();
    } else {
        r = put(buf, n);
    }
    for (int i = 0; i < 10; i++)
        if (mRead[i] != -1)
            mPos[i] += n;
    return r;
}
