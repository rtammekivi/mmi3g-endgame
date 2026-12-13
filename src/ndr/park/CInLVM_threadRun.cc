int CInLVM::threadRun()
{
    if (mFd == -1) {
        mFd = open(lvmPath, O_RDWR);
        if (mFd == -1) {
            _Uint64t timeout = 60;
            debugCrit("Ndr::CInLVM could not open %s, next sleep %i sec\n", lvmPath, timeout);
            timeout *= 1000000000;
            int e = TimerTimeout_r(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEM, 0, &timeout, 0);
            int r = -e;
            if (e == 0)
                r = SyncSemWait_r(&mSem, 0);
            if (r == 0) {
                lvmRetries++;
            } else {
                debugErr("CInLVM::sem_timedwait() error (%s)\n", strerror(r));
                lvmRetries++;
            }
        } else {
            lvmRetries = 0;
            debugStd("Ndr::CInLVM open/reopen %s\n", lvmPath);
            mFile = fdopen(mFd, "r+");
            if (initializeLVM() != 0) {
                fclose(mFile);
                mFile = 0;
                mFd = -1;
                mf64 = 1;
            }
        }
    } else {
        if (mf64 == 1) {
            lock(id());
            int n = mRead > mWrite ? mWrite - mRead + 20 : mWrite - mRead;
            if (n > 0) {
                strncpy(mdc, m55c[mRead], 127);
                memset(m55c[mRead], 0, 0x80);
                debugStd("CInLVM processCommand [%d] %s\n", mRead > mWrite ? mWrite - mRead + 20 : mWrite - mRead, mdc);
                if (++mRead > 19)
                    mRead = 0;
            }
            unlock();
            if (n > 0)
                sendCommand(mdc);
        }
        processInput();
    }
    return 1;
}
