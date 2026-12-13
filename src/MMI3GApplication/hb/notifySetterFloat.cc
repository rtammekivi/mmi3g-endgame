/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

struct S09064060 {
    void set(float v) __asm__("FUN_09064060");
    void notify(unsigned id) __asm__("FUN_090634d0");
    char m_0[0x11c];
    float m_value;
    char m_pad[0x254 - 0x11c - 4];
    int m_state;
};

void S09064060::set(float v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000015);
}

struct S090643dc {
    void set(float v) __asm__("FUN_090643dc");
    void notify(unsigned id) __asm__("FUN_090634d0");
    char m_0[0xc8];
    float m_value;
    char m_pad[0x224 - 0xc8 - 4];
    int m_state;
};

void S090643dc::set(float v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08d2a6cc {
    void set(float v) __asm__("FUN_08d2a6cc");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[108];
    float m_value;
    char m_pad[0x230 - 108 - 4];
    int m_state;
};

void S08d2a6cc::set(float v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08167b94 {
    void set(float v) __asm__("FUN_08167b94");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[0x268];
    float m_value;
    char m_pad[0x360 - 0x268 - 4];
    int m_state;
};

void S08167b94::set(float v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000015);
}
