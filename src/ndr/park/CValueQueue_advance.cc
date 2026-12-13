int CValueQueue::advance()
{
    int ret = 0;
    if (++mWrite >= mSize)
        mWrite = 0;
    for (int i = 0; i < 10; i++) {
        if (mRead[i] != mWrite)
            continue;
        int n = -1;
        if (mRead[i] != -1)
            n = mPos[i];
        if (n <= 0)
            continue;
        CValue *v = (CValue *)readValue(i);
        int id;
        memcpy(&id, v->payload(), 4);
        if (strnicmp((const char *)name().payload(), "ENG", 3) != 0) {
            if (strnicmp((const char *)name().payload(), "NOTIFY", 6) == 0) {
                mF8[11 + i]++;
                if (mF8[1 + i] != mWrite - 1)
                    debugErr("data loss on %s, id[0x%08X] for client[%d] on pos[%02d] \n",
                             (const char *)name().payload(), id, i, mWrite);
                if (mWrite == 0) {
                    debugErr("data loss on %s, client[%d] on pos[%02d] %02d times \n",
                             (const char *)name().payload(), i, mWrite, mF8[11 + i]);
                    mF8[11 + i] = 0;
                }
                mF8[1 + i] = mWrite;
            } else if (strnicmp((const char *)name().payload(), "MSQ", 3) == 0) {
                m14c[11 + i]++;
                if (m14c[1 + i] != mWrite - 1)
                    debugErr("data loss on %s, id[0x%08X] for client[%d] on pos[%02d] \n",
                             (const char *)name().payload(), id, i, mWrite);
                if (mWrite == 0) {
                    debugErr("data loss on %s, client[%d] on pos[%02d] %02d times \n",
                             (const char *)name().payload(), i, mWrite, m14c[11 + i]);
                    m14c[11 + i] = 0;
                }
                m14c[1 + i] = mWrite;
            } else {
                debugErr("data loss on %s, client[%d] on pos[%02d] device not supported \n",
                         (const char *)name().payload(), i, mWrite);
            }
        }
        if (mRead[i] != -1) {
            if (++mRead[i] >= mSize)
                mRead[i] = 0;
        }
        int sz = v->totalSize();
        if (mRead[i] != -1) {
            mPos[i] -= sz;
            if (mPos[i] < 0)
                mPos[i] = 0;
        }
        ret = -1;
    }
    return ret;
}
