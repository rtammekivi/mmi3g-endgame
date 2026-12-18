int CBinaryParser::init()
{
    int r = -1;
    if (mSize > 2) {
        mSize -= 2;
        mData = (char *)malloc(mSize + 1);
        if (mData == 0) {
            debugErr("CBinaryParser::init: could not read the required amount of bytes\n");
        } else {
            mPos = mData;
            read(mFd, mData, 2);
            int n = read(mFd, mData, mSize);
            close(mFd);
            if (mSize != n)
                debugErr("CBinaryParser::init: could not read the required amount of bytes\n");
            else {
                mEnd = mData + mSize;
                r = 0;
            }
            return r;
        }
    }
    close(mFd);
    return -1;
}

struct TokStr2 {
    int type;
    int a;
    int b;
    int len1;
    char buf1[0x100];
    int len2;
    char buf2[0x100];
    int c;
};

struct TokStr4 {
    int type;
    int a;
    int b;
    int c;
    short s[4];
    short len1;
    short len2;
    char buf1[0x100];
    char buf2[0x100];
};

static inline int rd(int *&p)
{
    return *p++;
}

static inline int rdl(char *&p)
{
    int v = *(int *)p;
    p += 4;
    return v;
}

static inline int rds(char *&p)
{
    int v = *(short *)p;
    p += 2;
    return v;
}

static inline int rdl(char *&p)
{
    int v = *(int *)p;
    p += 4;
    return v;
}

static inline int rds(char *&p)
{
    int v = *(short *)p;
    p += 2;
    return v;
}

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

int CBinaryParser::readStr2(TokStr2 *t, char *d)
{
    if (d == 0)
        return -1;
    t->a = rdl(d);
    t->b = rdl(d);
    t->c = rdl(d);
    t->len1 = rds(d);
    t->len2 = rds(d);
    memcpy(t->buf1, d, t->len1);
    memcpy(t->buf2, d + t->len1, t->len2);
    return 0;
}

int CBinaryParser::readStr4(TokStr4 *t, char *d)
{
    if (d == 0)
        return -1;
    t->a = rdl(d);
    t->b = rdl(d);
    short *s = t->s;
    *s++ = rds(d);
    *s++ = rds(d);
    *s++ = rds(d);
    *s = rds(d);
    t->c = rdl(d);
    t->len1 = rds(d);
    t->len2 = rds(d);
    memcpy(t->buf1, d, t->len1);
    memcpy(t->buf2, d + t->len1, t->len2);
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
