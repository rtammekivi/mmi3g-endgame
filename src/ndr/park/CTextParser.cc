int CTextParser::init()
{
    int r = -1;
    mBuf = (char *)malloc(mSize + 1);
    mCur = mBuf;
    if (mBuf == 0) {
        debugErr("CTextParser::init: required memory(%ld bytes) not available\n", mSize);
        close(mFd);
        return -1;
    }
    unsigned start = getTimeMs();
    int n = read(mFd, mBuf, mSize);
    close(mFd);
    if (mSize == n) {
        mBuf[mSize] = 0;
        r = mPre.process(mBuf, mBuf);
        mEnd = mBuf + r;
        unsigned t = getTimeMs() - start;
        debugErr("CConfig::read and preprocess ConfigFile: required time %ld ms.\n", t);
        CTrace::instance()->point(0x578, 14);
        CTrace::log(5, "CTextParser::init: required time %ld ms\n", t);
    } else
        debugErr("CTextParser::init: could not read the required amount of bytes\n");
    return r;
}

int CTextParser::parse2(int *t, char *s)
{
    char *end;
    if (s == 0)
        return -1;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return -1;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[2] = strtol(p, &end, 0);
    return 0;
}

int CTextParser::parseList(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s != 0) {
        char *p = mPre.token(s, " ,{", 0);
        if (p != 0) {
            t[1] = strtol(p, &end, 0);
            p = mPre.token(0, " ,{", 0);
            if (p != 0) {
                t[2] = strtol(p, &end, 0);
                int n = 0;
                p = mPre.token(0, " ,{", 0);
                if (p != 0) {
                    int *q = &t[3];
                    r = 0;
                    do {
                        *++q = strtol(p, &end, 0);
                        p = mPre.token(0, " \t{},", 0);
                        if (++n > 0xfff)
                            break;
                    } while (p != 0);
                }
                t[3] = n;
            }
        }
    }
    return r;
}

int CTextParser::parsePair(int *t, char *s)
{
    char *end;
    if (s == 0)
        return -1;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return -1;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[2] = strtol(p, &end, 0);
    return -1;
}

int CTextParser::parseIdList(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s != 0) {
        char *p = mPre.token(s, " ,{", 0);
        if (p != 0) {
            t[1] = strtol(p, &end, 0);
            p = mPre.token(0, " ,{", 0);
            if (p != 0) {
                t[3] = strtol(p, &end, 0);
                int n = 0;
                p = mPre.token(0, " ,{", 0);
                if (p != 0) {
                    int *q = &t[3];
                    do {
                        *++q = strtol(p, &end, 0);
                        p = mPre.token(0, " \t{},", 0);
                        if (++n > 0xfff)
                            break;
                    } while (p != 0);
                }
                t[2] = n;
            }
        }
    }
    return r;
}

int CTextParser::parsePair2(int *t, char *s)
{
    char *end;
    if (s == 0)
        return -1;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return -1;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[2] = strtol(p, &end, 0);
    return -1;
}

char *cfgToken(struct CfgTokenizer *t, char *s, const char *delim, int mode)
{
    char *start = 0;
    char *cur = t->cur;
    char *p;
    char ch;
    if (delim == 0)
        return 0;
    if (s == 0) {
        if (cur == 0 || t->end == 0)
            return 0;
        p = cur + 1;
        if (p >= t->end) {
            if (t->save == 0)
                return 0;
            t->end = t->save;
            t->save = 0;
            return 0;
        }
    } else {
        p = s;
        if (mode == 1)
            t->save = t->end;
        else
            t->save = 0;
        t->end = s + strlen(s);
    }
    ch = *p;
    while (p < t->end && ch != 0) {
        const char *d = delim;
        int found = 0;
        char c;
        while ((c = *d++) != 0)
            if (c == ch) {
                found = 1;
                break;
            }
        if (start == 0) {
            if (!found)
                start = p;
        } else if (found == 1) {
            *p = 0;
            break;
        }
        p++;
        ch = *p;
    }
    t->cur = p;
    if (start == 0) {
        t->end = t->save;
        t->save = 0;
    }
    return start;
}
