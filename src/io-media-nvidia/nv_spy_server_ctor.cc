/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CNvSpyServer {
    CNvSpyServer();
    virtual void v0();
    void *target;
};

CNvSpyServer::CNvSpyServer() : target(0)
{
}

__asm__(".global FUN_0816c5a0\n.set FUN_0816c5a0, _ZN12CNvSpyServerC1Ev\n"
        ".set _ZTV12CNvSpyServer, d_082b5a4e + 2");
