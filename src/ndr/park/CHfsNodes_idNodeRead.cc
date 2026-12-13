int CIDNode::read(int off, char *buf, int n, HfsAttr *a, int z)
{
    if (buf == 0 || mObject == 0)
        return -1;
    a->m140 = 0;
    CValue &v = mObject->value(mId);
    if (a->info.a != 0) {
        int cnt = v.size() - off / 3;
        if (cnt > n / 3)
            cnt = n / 3;
        unsigned char *p = (unsigned char *)v.payload() + off / 3;
        int j = 0;
        for (int i = 0; i < cnt; i++) {
            if (j + 3 > n)
                break;
            int c = p[i];
            *buf++ = "0123456789ABCDEF"[(c >> 4) & 15];
            *buf++ = "0123456789ABCDEF"[c & 15];
            *buf++ = ' ';
            j += 3;
        }
        if (cnt > 0) {
            buf[-1] = '\n';
            return j;
        }
        return j;
    }
    int cnt = n < v.size() - off ? n : v.size() - off;
    traceOut(75, 3, "CIDNode::read: %d of %d, offset: %d ", cnt, n, off);
    if (cnt > 0) {
        memcpy(buf, (char *)v.payload() + off, cnt);
        return cnt;
    }
    return 0;
}
