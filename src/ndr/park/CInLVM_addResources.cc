/* asmtree-syms: _ZN6CValueC1EPKc=0x08048254 */
void CInLVM::addResources()
{
    char *tok[32];
    char *ext[32];
    char buf[0x400];
    memset(tok, 0, sizeof(tok));
    memset(ext, 0, sizeof(ext));
    int n = split(m15c, ext, 32, "\"");
    if (n > 2) {
        debugErr("CInLVM::addLVMResources: extended userflags found (%s)", ext[1]);
        int k = split(ext[0], tok, 32, ",=");
        tok[k] = ext[1];
        int m = k + 1;
        n = m + split(ext[2], tok + m, 32, ",=");
    } else {
        n = split(m15c, tok, 32, ",=");
    }
    if (strnicmp(tok[2], "LVM_TPE_PACKAGE", 16) == 0) {
        if (n > 5) {
            memset(buf, 0, sizeof(buf));
            snprintf(buf, 0x3ff, "%s=%s@%s#1", tok[1], tok[5], tok[3]);
            CValue *v = new CValue(buf);
            if (v == 0)
                debugErr("initializeLVM error not enough memory!\n");
            else
                mQueue.add(mQueue.count(), (CIOSObject *)v);
        } else {
            debugErr("CInLVM addLVMResources: wrong number of parameters (%ld) for LVM_TPE_PACKAGE\n", n);
        }
    }
    if (strnicmp(tok[2], "LVM_TPE_FILEDEF", 16) == 0) {
        if (n > 10) {
            memset(buf, 0, sizeof(buf));
            snprintf(buf, 0x3ff, "%s=%s#%s@%s:%s:%s", tok[10], tok[5], "**UNKNOWN**", tok[3], tok[6], tok[7]);
            CValue *v = new CValue(buf);
            if (v == 0)
                debugErr("initializeLVM error not enough memory!\n");
            else
                mPending.add(mPending.count(), (CIOSObject *)v);
        } else {
            debugErr("CInLVM addLVMResources: wrong number of parameters (%ld) for LVM_TPE_FILEDEF\n", n);
        }
    }
}
