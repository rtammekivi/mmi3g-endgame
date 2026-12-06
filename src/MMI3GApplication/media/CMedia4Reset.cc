/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct P087cc8f4 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18(int a);
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};

struct S087cc8f4 {
    int m_pad[12];
    int m_48;
    int m_52;
    int m_56;
};

struct T087cc8f4 {
    int g087937b0() __asm__("FUN_087937b0");
    void c087cd02e() __asm__("FUN_087cd02e");
    void f087cc8f4() __asm__("FUN_087cc8f4");
    char m_0[32];
    P087cc8f4 **m_32;
    char m_pad[52];
    int m_pad2;
};

void h087cc8f4(void *a) __asm__("FUN_087781e0");

void T087cc8f4::f087cc8f4()
{
    char *self = (char *)this;
    if (*(int *)(self + 0x130)) {
        if (!((T087cc8f4 *)(self + 0x98))->g087937b0())
            (*m_32)->vf18((int)0x80000000);
    }
    S087cc8f4 *s = (S087cc8f4 *)(self + 0xfc);
    s->m_48 = 0;
    s->m_52 = 0;
    s->m_56 = 0;
    ((T087cc8f4 *)(self + 80))->c087cd02e();
    ((T087cc8f4 *)(self + 0x98))->c087cd02e();
    s->m_pad[11] = 0;
    h087cc8f4(self + 40);
}
