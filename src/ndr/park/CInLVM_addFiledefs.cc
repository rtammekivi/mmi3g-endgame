void CInLVM::addFiledefs()
{
    char *tok[32];
    char *ext[32];
    char buf[0x400];
    char *p[32];
    char line[0x400];
    memset(tok, 0, sizeof(tok));
    memset(ext, 0, sizeof(ext));
    int n = split(m15c, ext, 32, "\"");
    if (n > 2) {
        debugErr("CInLVM::addLVMFiledefs: extended userflags found (%s)", ext[1]);
        int k = split(ext[0], tok, 32, ",=");
        tok[k] = ext[1];
        int m = k + 1;
        n = m + split(ext[2], tok + m, 32, ",=");
    } else {
        n = split(m15c, tok, 32, ",=");
    }
    if (strnicmp(tok[1], "FILEDEF", 8) != 0) {
        memset(buf, 0, sizeof(buf));
        if (n > 2)
            snprintf(buf, 0x3ff, "%s:%s=%s", (const char *)((CValue *)mQueue.objAt(mState - 1))->payload(), tok[1],
                     tok[2]);
        else
            snprintf(buf, 0x3ff, "%s:%s=", (const char *)((CValue *)mQueue.objAt(mState - 1))->payload(), tok[1]);
        for (int i = 3; i < n; i++) {
            strncat(buf, ",", 1);
            strncat(buf, tok[i], 0x400);
        }
        *(CValue *)mQueue.objAt(mState - 1) = buf;
        return;
    }
    if (n == 7) {
        memset(buf, 0, sizeof(buf));
        memset(p, 0, sizeof(p));
        for (int i = 0; i < mPending.count(); i++) {
            ((CValue *)mPending.objAt(i))->get(0x400, buf);
            int k = split(buf, p, 32, "=,:@# ");
            debugStd("CInLVM %s %s %s %s %s\n", p[2], p[0], p[1], p[3], mLine);
            debugStd("CInLVM %s %s %s\n", tok[6], tok[5], tok[4]);
            if (k > 5) {
                if (strnicmp(p[2], "**UNKNOWN**", 12) == 0 && strnicmp(p[0], tok[6], 0x400) == 0 &&
                    strnicmp(p[1], tok[5], 0x400) == 0 && strnicmp(p[3], tok[4], 0x400) == 0) {
                    memset(line, 0, sizeof(line));
                    snprintf(line, 0x400, "%s=%s#%s@%s:%s:%s", p[0], p[1], mLine, p[3], p[4], p[5]);
                    ((CValue *)mPending.objAt(i))->setBytes(line, strlen(line));
                }
            } else {
                debugErr("CInLVM addLVMFiledefs: wrong number of filetokens (%ld)\n", k);
            }
        }
        if (mIdle == 1) {
            mIdle = checkVersion(tok[6], tok[5]);
            if (mIdle == 0) {
                char *h = strchr((char *)((CValue *)mQueue.objAt(mState - 1))->payload(), '#');
                if (h != 0)
                    h[1] = '0';
            }
        }
    } else {
        debugErr("CInLVM addLVMFiledefs: wrong number of parameters (%ld)\n", n);
    }
}
