/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CElement {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int select(int value);
};

class CElementList {
public:
    CElement *&operator[](int index) __asm__("FUN_0805f3e4");

private:
    int m_0;
};

class CChangeFlags {
public:
    int isSet(int index) __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");

private:
    int m_0[13];
};

class CElementView {
public:
    int selectFirst(int index, int value) __asm__("FUN_08758398");
    int selectSecond(int index, int value) __asm__("FUN_08758468");

private:
    char m_0[180];
    CChangeFlags m_180;
    int m_232;
    char m_236[352];
    CElementList m_588;
};

int CElementView::selectFirst(int index, int value)
{
    int changed = 0;
    if (index < m_232 && m_588[index]->select(value) && !m_180.isSet(index)) {
        m_180.set(index);
        changed = 1;
    }
    return changed;
}

int CElementView::selectSecond(int index, int value)
{
    int changed = 0;
    if (index < m_232 && m_588[index]->select(value) && !m_180.isSet(index)) {
        m_180.set(index);
        changed = 1;
    }
    return changed;
}
