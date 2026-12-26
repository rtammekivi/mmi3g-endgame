    int readPair(int *t, int *d)
    {
        if (d == 0)
            return -1;
        t[1] = d[0];
        t[2] = d[1];
        return 0;
    }

    int readPair3(int *t, int *d)
    {
        if (d == 0)
            return -1;
        t[1] = d[0];
        t[3] = d[1];
        return 0;
    }

int CBinaryParser::next(int *t)
{
    int r = -1;
    if (mPos == 0 || mEnd == 0)
        return r;
    if (mPos >= mEnd)
        return r;
    int len = *(short *)mPos;
    mPos += 2;
    memset(t, 0, 0x411c);
    t[0] = r;
    char *p = mPos;
    if (len > 0 && p + len <= mEnd) {
        int type = *(short *)p;
        char *d = p + 2;
        t[0] = type;
        switch (type) {
        case 16:
        case 17:
        case 29:
            *(float *)&t[1] = *(float *)d;
            break;
        case 22:
        case 23:
        case 28:
            strncpy((char *)&t[1], d, 0x4000);
            break;
        case 48:
            readStr4((TokStr4 *)t, d);
            break;
        case 49:
        case 51:
            readPair(t, (int *)d);
            break;
        case 50:
            readList((TokList *)t, (int *)d);
            break;
        case 52:
            readStr2((TokStr2 *)t, d);
            break;
        case 53:
            readList2((TokList2 *)t, (int *)d);
            break;
        case 55:
            readSeven(t, (int *)d);
            break;
        case 80:
            t[1] = *(int *)d;
            break;
        case 82:
            readPair3(t, (int *)d);
            break;
        case 83:
            t[1] = *(signed char *)d;
            break;
        default:
            CConfigLogger::print("ERROR: Invalid command: 0x%02x", t[0]);
            break;
        }
        mPos += len;
        r = 0;
    }
    return r;
}
