/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct El084a3a10 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084a3a10 {
    int m_count;
    int m_cap;
    El084a3a10 *m_data;
    El084a3a10 m_dflt;
    El084a3a10 &at(int i) __asm__("FUN_084a2f08");
};

struct Out084a3a10 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084a3888");
    void append(const int &v) __asm__("FUN_084a39f4");
};

struct Host084a3a10 {
    Out084a3a10 &convert() __asm__("FUN_084a3a10");
    char m_0[4];
    In084a3a10 m_in;
    Out084a3a10 m_out;
};

Out084a3a10 &Host084a3a10::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084a3a10 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084a3f5c {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084a3f5c {
    int m_count;
    int m_cap;
    El084a3f5c *m_data;
    El084a3f5c m_dflt;
    El084a3f5c &at(int i) __asm__("FUN_084a3124");
};

struct Out084a3f5c {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084a3dd4");
    void append(const int &v) __asm__("FUN_084a3f40");
};

struct Host084a3f5c {
    Out084a3f5c &convert() __asm__("FUN_084a3f5c");
    char m_0[4];
    In084a3f5c m_in;
    Out084a3f5c m_out;
};

Out084a3f5c &Host084a3f5c::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084a3f5c *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084a4398 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084a4398 {
    int m_count;
    int m_cap;
    El084a4398 *m_data;
    El084a4398 m_dflt;
    El084a4398 &at(int i) __asm__("FUN_084a331c");
};

struct Out084a4398 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084a4210");
    void append(const int &v) __asm__("FUN_084a437c");
};

struct Host084a4398 {
    Out084a4398 &convert() __asm__("FUN_084a4398");
    char m_0[4];
    In084a4398 m_in;
    Out084a4398 m_out;
};

Out084a4398 &Host084a4398::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084a4398 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b4548 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b4548 {
    int m_count;
    int m_cap;
    El084b4548 *m_data;
    El084b4548 m_dflt;
    El084b4548 &at(int i) __asm__("FUN_084b405c");
};

struct Out084b4548 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b43c0");
    void append(const int &v) __asm__("FUN_084b452c");
};

struct Host084b4548 {
    Out084b4548 &convert() __asm__("FUN_084b4548");
    char m_0[4];
    In084b4548 m_in;
    Out084b4548 m_out;
};

Out084b4548 &Host084b4548::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b4548 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b49e8 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b49e8 {
    int m_count;
    int m_cap;
    El084b49e8 *m_data;
    El084b49e8 m_dflt;
    El084b49e8 &at(int i) __asm__("FUN_084b3f10");
};

struct Out084b49e8 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b4860");
    void append(const int &v) __asm__("FUN_084b49cc");
};

struct Host084b49e8 {
    Out084b49e8 &convert() __asm__("FUN_084b49e8");
    char m_0[4];
    In084b49e8 m_in;
    Out084b49e8 m_out;
};

Out084b49e8 &Host084b49e8::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b49e8 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b4c5c {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b4c5c {
    int m_count;
    int m_cap;
    El084b4c5c *m_data;
    El084b4c5c m_dflt;
    El084b4c5c &at(int i) __asm__("FUN_084b3f48");
};

struct Out084b4c5c {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b4ad4");
    void append(const int &v) __asm__("FUN_084b4c40");
};

struct Host084b4c5c {
    Out084b4c5c &convert() __asm__("FUN_084b4c5c");
    char m_0[4];
    In084b4c5c m_in;
    Out084b4c5c m_out;
};

Out084b4c5c &Host084b4c5c::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b4c5c *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b4ed0 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b4ed0 {
    int m_count;
    int m_cap;
    El084b4ed0 *m_data;
    El084b4ed0 m_dflt;
    El084b4ed0 &at(int i) __asm__("FUN_084b3f80");
};

struct Out084b4ed0 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b4d48");
    void append(const int &v) __asm__("FUN_084b4eb4");
};

struct Host084b4ed0 {
    Out084b4ed0 &convert() __asm__("FUN_084b4ed0");
    char m_0[4];
    In084b4ed0 m_in;
    Out084b4ed0 m_out;
};

Out084b4ed0 &Host084b4ed0::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b4ed0 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b5144 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b5144 {
    int m_count;
    int m_cap;
    El084b5144 *m_data;
    El084b5144 m_dflt;
    El084b5144 &at(int i) __asm__("FUN_084b3fb8");
};

struct Out084b5144 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b4fbc");
    void append(const int &v) __asm__("FUN_084b5128");
};

struct Host084b5144 {
    Out084b5144 &convert() __asm__("FUN_084b5144");
    char m_0[4];
    In084b5144 m_in;
    Out084b5144 m_out;
};

Out084b5144 &Host084b5144::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b5144 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b53b8 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b53b8 {
    int m_count;
    int m_cap;
    El084b53b8 *m_data;
    El084b53b8 m_dflt;
    El084b53b8 &at(int i) __asm__("FUN_084b3ff0");
};

struct Out084b53b8 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b5230");
    void append(const int &v) __asm__("FUN_084b539c");
};

struct Host084b53b8 {
    Out084b53b8 &convert() __asm__("FUN_084b53b8");
    char m_0[4];
    In084b53b8 m_in;
    Out084b53b8 m_out;
};

Out084b53b8 &Host084b53b8::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b53b8 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084b5d24 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084b5d24 {
    int m_count;
    int m_cap;
    El084b5d24 *m_data;
    El084b5d24 m_dflt;
    El084b5d24 &at(int i) __asm__("FUN_084b3ed8");
};

struct Out084b5d24 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084b5b9c");
    void append(const int &v) __asm__("FUN_084b5d08");
};

struct Host084b5d24 {
    Out084b5d24 &convert() __asm__("FUN_084b5d24");
    char m_0[4];
    In084b5d24 m_in;
    Out084b5d24 m_out;
};

Out084b5d24 &Host084b5d24::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084b5d24 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084bf988 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084bf988 {
    int m_count;
    int m_cap;
    El084bf988 *m_data;
    El084bf988 m_dflt;
    El084bf988 &at(int i) __asm__("FUN_084bee70");
};

struct Out084bf988 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084bf800");
    void append(const int &v) __asm__("FUN_084bf96c");
};

struct Host084bf988 {
    Out084bf988 &convert() __asm__("FUN_084bf988");
    char m_0[4];
    In084bf988 m_in;
    Out084bf988 m_out;
};

Out084bf988 &Host084bf988::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084bf988 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084bfed4 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084bfed4 {
    int m_count;
    int m_cap;
    El084bfed4 *m_data;
    El084bfed4 m_dflt;
    El084bfed4 &at(int i) __asm__("FUN_084bf0bc");
};

struct Out084bfed4 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084bfd4c");
    void append(const int &v) __asm__("FUN_084bfeb8");
};

struct Host084bfed4 {
    Out084bfed4 &convert() __asm__("FUN_084bfed4");
    char m_0[4];
    In084bfed4 m_in;
    Out084bfed4 m_out;
};

Out084bfed4 &Host084bfed4::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084bfed4 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}

struct El084c0198 {
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    int m[2];
};

struct In084c0198 {
    int m_count;
    int m_cap;
    El084c0198 *m_data;
    El084c0198 m_dflt;
    El084c0198 &at(int i) __asm__("FUN_084bf104");
};

struct Out084c0198 {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("FUN_084c0010");
    void append(const int &v) __asm__("FUN_084c017c");
};

struct Host084c0198 {
    Out084c0198 &convert() __asm__("FUN_084c0198");
    char m_0[4];
    In084c0198 m_in;
    Out084c0198 m_out;
};

Out084c0198 &Host084c0198::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In084c0198 *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s5();
        m_out.append(v);
    }
    return m_out;
}
