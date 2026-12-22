/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CAmpChangeFlags {
public:
    int isSet(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");

private:
    int m_0[9];
};

class CAmpTargetMixerLevel {
public:
    virtual ~CAmpTargetMixerLevel();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void setPosition(unsigned char position);
    int selectAll() __asm__("FUN_08371164");

private:
    char m_4[384];
    CAmpChangeFlags m_changes;
    unsigned char m_count;
    unsigned char m_width;
    unsigned char m_mixers;
};

int CAmpTargetMixerLevel::selectAll()
{
    for (int i = 0; i < m_count; i++) {
        if (i <= 1)
            setPosition(i + 1);
        if (i < m_mixers) {
            if (!m_changes.isSet(i * m_width))
                m_changes.set(i * m_width);
            if (!m_changes.isSet(i * m_width + 1))
                m_changes.set(i * m_width + 1);
            if (!m_changes.isSet(i * m_width + 2))
                m_changes.set(i * m_width + 2);
        }
    }
    return 1;
}
