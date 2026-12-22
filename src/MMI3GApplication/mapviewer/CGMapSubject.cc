/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _ZTV12CGMapSubject=0x09832714 _ZN12CGMapSubjectC1Ev=0x08d20c80 _ZN12CGMapSubjectC2Ev=0x08d20cbc _ZN17CGPointerListBaseC2Ev=0x0805f2ec */
#pragma interface

class CGMapSubject;

class CGMapObserver {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void subjectChanged(CGMapSubject *subject);
};

class CGPointerListBase {
public:
    CGPointerListBase();

protected:
    int m_count;
    int m_capacity;
    void *m_data;
};

class CGMapObserverList : public CGPointerListBase {
public:
    CGMapObserverList() : m_default(0) {}
    int count() const { return m_count; }
    CGMapObserver *&operator[](int index) __asm__("FUN_0805f3e4");

private:
    CGMapObserver *m_default;
};

class CGMapSubject {
public:
    CGMapSubject();
    virtual void reserved0();
    virtual void reserved1();
    virtual void changed();
    void setChanged() __asm__("FUN_08d20b58");
    void notify() __asm__("FUN_08d20c04");

private:
    int m_isChanged;
    CGMapObserverList m_observers;
    int m_isEnabled;
};

CGMapSubject::CGMapSubject() : m_isChanged(0), m_isEnabled(1)
{
}

void CGMapSubject::setChanged()
{
    if (!m_isChanged) {
        m_isChanged = 1;
        changed();
    }
}

void CGMapSubject::notify()
{
    for (int i = 0; i < m_observers.count(); i++) {
        if (m_observers[i])
            m_observers[i]->subjectChanged(this);
    }
}
