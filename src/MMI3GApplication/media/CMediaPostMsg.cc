/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
struct Data08f64b64 {
    void *m_owner;
    int m_4;
    int m_8;
    int m_c;
};

struct Msg08f64b64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    int m_4;
    char m_pad8[12];
    Data08f64b64 m_data;
};

Msg08f64b64 *create08f64b64() __asm__("FUN_08f63fd4");
void post08f64b64(void *self, int a, int b, int c, const int d) __asm__("FUN_08f64b64");

void post08f64b64(void *self, int a, int b, int c, const int d)
{
    Msg08f64b64 *msg = create08f64b64();
    Data08f64b64 *data = &msg->m_data;
    msg->m_data.m_owner = self;
    data->m_8 = a;
    data->m_4 = b;
    data->m_c = c;
    msg->m_4 = d;
    msg->post();
}

struct Data08f6a9e0 {
    void *m_owner;
    int m_4;
    int m_8;
    int m_c;
};

struct Msg08f6a9e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    int m_4;
    char m_pad8[12];
    Data08f6a9e0 m_data;
};

Msg08f6a9e0 *create08f6a9e0() __asm__("FUN_08f6a1c8");
void post08f6a9e0(void *self, int a, int b, int c, const int d) __asm__("FUN_08f6a9e0");

void post08f6a9e0(void *self, int a, int b, int c, const int d)
{
    Msg08f6a9e0 *msg = create08f6a9e0();
    Data08f6a9e0 *data = &msg->m_data;
    msg->m_data.m_owner = self;
    data->m_8 = a;
    data->m_4 = b;
    data->m_c = c;
    msg->m_4 = d;
    msg->post();
}
