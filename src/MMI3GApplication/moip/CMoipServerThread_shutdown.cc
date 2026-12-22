/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CTcpClientSocketC1EiPKc=0x08c775c8 _ZN16CTcpClientSocketD1Ev=0x08c77538 _ZN16CTcpClientSocket7connectEv=0x08c7760c _ZN16CTcpSocketStreamC1ER16CTcpClientSocket=0x08c76f88 _ZN16CTcpSocketStreamD1Ev=0x08c76fe8 */

class CTcpClientSocket {
public:
    CTcpClientSocket(int port, const char *host);
    ~CTcpClientSocket();
    int connect();

private:
    int m_0[4];
};

class IInputStream {
public:
    virtual void v0();
};

class IOutputStream {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const char &value, int flags);

private:
    int m_4;
};

class CTcpSocketStream : public IInputStream, public IOutputStream {
public:
    CTcpSocketStream(CTcpClientSocket &socket);
    ~CTcpSocketStream();
};

class IServerSocket {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void close(int force);
    virtual int port();
};

class CMoipServerThread {
public:
    void shutdown() __asm__("FUN_08186df8");
    void stop() __asm__("FUN_08186d74");

private:
    int m_0[11];
    IServerSocket *m_socket;
};

extern const char s_localhost[] __asm__("s_09403784");

void CMoipServerThread::shutdown()
{
    stop();
    CTcpClientSocket client(m_socket->port(), s_localhost);
    if (client.connect()) {
        CTcpSocketStream stream(client);
        char value = 0;
        IOutputStream *output = &stream;
        output->write(value, 0);
    } else
        m_socket->close(1);
}
