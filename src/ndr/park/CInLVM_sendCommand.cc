int CInLVM::sendCommand(const char *cmd)
{
    int ret = -1;
    int fd = mFd;
    if (fd == -1) {
        debugErr("CInLVM sendLVMCommand filehandle invalid!\n");
    } else if (write(fd, cmd, strlen(cmd)) == -1) {
        debugErr("CInLVM sendLVMCommand error %s %s\n", strerror(errno), cmd);
    } else {
        ret = 0;
        mf64 = ret;
        debugStd("CInLVM sendLVMCommand %s", cmd);
        if (strncmp(mdc, "DISPLAY RESOURCES\n", 19) == 0) {
            mfa0 = 2;
            lock(id());
            clearQueues();
            unlock();
        }
    }
    return ret;
}
