struct hb_buf {
    int d[4];
    hb_buf(unsigned n);
    ~hb_buf();
};

struct nv_fh_msg {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    nv_fh_msg(unsigned n, void *sem);
    int d[15];
};

struct nv_fh_cache {
    virtual void v0();
    virtual void v1(void *dev);
};

struct CNvFileHandleNet : CNvFileHandleCommon {
    int AddRef();
    int Release();
    CNvFileHandleNet(unsigned n);
    ~CNvFileHandleNet();
    int Close() __asm__("FUN_08249ca0");
    virtual int n0();
    virtual int n1();
    virtual int n2();
    nv_fh_msg *m_msg;
    void *m_dev;
    hb_buf m_buf;
    long long m_pos;
    long long m_size;
    int m_x40;
    unsigned m_n;
    int m_x48;
    int m_x4c;
    CNvBinarySerializer m_ser;
    int m_arg;
    std::string m_host;
    int m_x5c[2];
    nv_fh_cache *m_cache;
};
