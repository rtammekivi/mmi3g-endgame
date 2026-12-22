/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN16CGdbSharedObjectD2Ev=0x080b6b00 _ZN13CGdbMrdObjectD2Ev=0x08cbefbc _ZN13CGdbMrdObjectD1Ev=0x08cbf014 _ZN13CGdbMrdObjectD0Ev=0x08cbf06c _ZTV13CGdbMrdObject=0x098241ec */
#pragma interface

class CGdbSharedObject {
public:
    virtual ~CGdbSharedObject();
    static void operator delete(void *object) __asm__("FUN_080b6afc");

private:
    char m_object[24];
};

class CGdbDestructorScope {
public:
    CGdbDestructorScope() {}
    ~CGdbDestructorScope() {}
};

template <class T>
inline void assign(T &field, const T &value)
{
    field = value;
}

class CGdbMrdKey {
public:
    enum {
        UNDEFINED = -18
    };

    CGdbMrdKey()
    {
        m_tile = 0;
        m_type = UNDEFINED;
        assign(m_object, 0);
        assign(m_index, 0);
        assign(m_level, 0);
    }

    CGdbMrdKey &operator=(const CGdbMrdKey &other)
    {
        assign(m_tile, other.m_tile);
        m_type = other.m_type;
        m_object = other.m_object;
        m_index = other.m_index;
        m_level = other.m_level;
        return *this;
    }

private:
    int m_tile;
    int m_object;
    int m_index;
    int m_level;
    signed char m_type;
};

class CGdbMrdOwner {
public:
    bool m_isSet;
    void *m_owner;
};

class CGdbMrdObject : public CGdbSharedObject {
public:
    virtual ~CGdbMrdObject();

private:
    void *m_data;
    CGdbMrdKey m_key;
    bool m_isValid;
    bool m_isReleased;
    CGdbMrdOwner m_owner;
};

CGdbMrdObject::~CGdbMrdObject()
{
    CGdbDestructorScope scope;
    m_isReleased = true;
    m_data = 0;
    m_key = CGdbMrdKey();
    m_isValid = false;
    m_owner.m_isSet = false;
    m_owner.m_owner = 0;
}
