/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct INvSocket {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int Recv(void *buf, unsigned *n, int flags);
    virtual int v26();
    virtual int Send(void *buf, unsigned *n, int flags);
};

struct INvMsgBuf {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual unsigned Size();
    virtual char *Data();
    virtual int v9();
    virtual int v10();
    virtual void SetSize(unsigned n);
};

struct NvByteOrder {
    char x;
};

void nv_put_be32(NvByteOrder *o, unsigned v, char *p) __asm__("FUN_0817e320");
unsigned nv_get_be32(NvByteOrder *o, const char *p) __asm__("FUN_0817e4e0");

struct NvSpyBase {
    char x0[52];
    void *target;
    INvSocket *sock;
    INvMsgBuf *msg;
};

struct NvSpyThread {
    char x0[124];
    NvSpyBase base;
    char xc0[4];
    NvByteOrder order;
};

int nv_spy_send(NvSpyThread *s) __asm__("FUN_0816c460");
int nv_spy_send(NvSpyThread *s)
{
    unsigned n = s->base.msg->Size();
    char *d = s->base.msg->Data();
    nv_put_be32(&s->order, n - 4, d);
    return s->base.sock->Send(s->base.msg->Data(), &n, 0);
}

int nv_spy_recv(NvSpyThread *s) __asm__("FUN_0816c4e0");
int nv_spy_recv(NvSpyThread *s)
{
    char hdr[4];
    unsigned n = 4;
    int hr = s->base.sock->Recv(hdr, &n, 0);
    bool ok = hr >= 0;
    if (ok) {
        hr = 0x8000000a;
        unsigned len = nv_get_be32(&s->order, hdr);
        if (len <= 0x1fff) {
            hr = s->base.sock->Recv(s->base.msg->Data(), &len, 0);
            s->base.msg->SetSize(len);
        }
    }
    return hr;
}
