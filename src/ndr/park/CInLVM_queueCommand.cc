static inline int nextSlot(int i)
{
    i++;
    if (i > 19)
        i = 0;
    return i;
}

int CInLVM::queueCommand(const char *cmd)
{
    for (int i = mRead; i != mWrite; i = nextSlot(i)) {
        if (strncmp(m55c[i], cmd, 127) == 0) {
            debugStd("CInLVM identical command not queued %s\n", cmd);
            return 0;
        }
    }
    strncpy(m55c[mWrite], cmd, 127);
    if (++mWrite > 19)
        mWrite = 0;
    if (mWrite == mRead) {
        debugStd("CInLVM queueLVMCommand lost data\n");
        if (++mRead > 19)
            mRead = 0;
    }
    debugStd("CInLVM queueCommand [%d] %s\n", mRead > mWrite ? mWrite - mRead + 20 : mWrite - mRead, cmd);
    return 0;
}
