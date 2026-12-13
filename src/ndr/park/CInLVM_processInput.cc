void CInLVM::processInput()
{
    fd_set fds;
    struct timeval tv;
    FD_ZERO(&fds);
    FD_SET(mFd, &fds);
    tv.tv_sec = 1;
    tv.tv_usec = 0;
    int r = select(mFd + 1, &fds, 0, 0, &tv);
    if (r > 0) {
        if (fgets(m15c, 0x400, mFile) != 0) {
            long code = 0;
            if (sscanf(m15c, "%3ld", &code) == 1) {
                debugStd("CInLVM read %s", m15c);
                int len = strlen(m15c);
                if (m15c[len - 4] == '*') {
                    len -= 4;
                    m15c[len] = 0;
                }
                switch (code) {
                case 200:
                    if (mfa0 == 2) {
                        if (requestPackage() != 0) {
                            lock(id());
                            mfa0 = 0;
                            publishQueues();
                            mf64 = 1;
                            unlock();
                        }
                        debugStd("CInLVM suppressed sending of status %s in state LVM_PACKAGES\n", m15c + 11);
                    } else {
                        mf64 = 1;
                        mfa0 = 0;
                        if (m18b0 != 0) {
                            debugStd("CInLVM suppressed sending of status %s due to an internal command\n", m15c + 11);
                        } else if (len > 15) {
                            m15c[len - 1] = 0;
                            lock(id());
                            CIOSObject *o = rootObject()->member(0x203b8);
                            o->update(CValue(m15c + 11), -1);
                            o->notifyListeners();
                            unlock();
                        }
                    }
                    break;
                case 201:
                    strncpy(mdc, "DISPLAY RESOURCES\n", 19);
                    lock(id());
                    queueCommand(mdc);
                    unlock();
                    break;
                case 202: {
                    char *tok[32];
                    memset(tok, 0, sizeof(tok));
                    if (split(m15c, tok, 32, "=,:@# ") > 2) {
                        char buf[0x80];
                        memset(buf, 0, sizeof(buf));
                        snprintf(buf, 127, "%ld,%s,%s,%s,%s", mfa8, tok[3], tok[4], tok[6], m182c);
                        if (m18b0 != 0) {
                            debugStd("CInLVM suppressed sending of progress %s due to an internal command\n", buf);
                        } else {
                            debugStd("CInLVM progress %s\n", buf);
                            lock(id());
                            CIOSObject *o = rootObject()->member(0x203b8);
                            o->update(CValue(buf), -1);
                            o->notifyListeners();
                            unlock();
                        }
                    }
                    break;
                }
                case 203:
                    mfa8++;
                    break;
                case 204:
                    mfa8--;
                    break;
                case 205:
                    break;
                case 206: {
                    char *tok[32];
                    memset(tok, 0, sizeof(tok));
                    if (split(m15c, tok, 32, "=,:@# ") > 1)
                        snprintf(m182c, 127, "%s", tok[1]);
                    break;
                }
                case 210: {
                    lock(id());
                    CIOSObject *o = rootObject()->member(0x2065b);
                    o->update(CValue(m15c + 4), -1);
                    o->notifyListeners();
                    unlock();
                    break;
                }
                case 300:
                    addResources();
                    break;
                case 301:
                    addFiledefs();
                    break;
                }
            } else {
                debugErr("CInLVM invalid message %s", m15c);
            }
        } else {
            debugErr("LVM loop read error %s!\n", strerror(errno));
            fclose(mFile);
            mFile = 0;
            mFd = -1;
            mf64 = 1;
        }
    }
    if (r == -1) {
        debugErr("LVM loop read error!\n");
        fclose(mFile);
        mFile = 0;
        mFd = r;
        mf64 = 1;
    }
}
