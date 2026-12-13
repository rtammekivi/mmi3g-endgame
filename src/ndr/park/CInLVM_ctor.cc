/* asmtree-syms: _ZN6CInLVMC1EiPKcS1_ii=0x08055fbc _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN7CThreadC1Eii=0x08043f58 */
extern CIOSObject inLVMInvalid __asm__("d_0809ac94");

CInLVM::CInLVM(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy), mFile(0), mFd(-1), mWrite(0), mRead(0), mf64(1),
      mQueue(&inLVMInvalid, 10, 5), mPending(&inLVMInvalid, 10, 5), mfa0(0), mState(0), mfa8(0), mIdle(1), m18b0(0)
{
    memset(mdc, 0, sizeof(mdc));
    memset(m15c, 0, sizeof(m15c));
    memset(mLine, 0, sizeof(mLine));
    memset(m182c, 0, sizeof(m182c));
    int r = sem_init(&mSem, 0, 0);
    if (r != 0)
        debugErr("CInLVM::sem_init() error (%s)\n", strerror(r));
    for (int i = 0; i < 20; i++)
        memset(m55c[i], 0, sizeof(m55c[i]));
}
