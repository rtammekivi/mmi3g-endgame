/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN10CGdbCursorD0Ev=0x08cdf710 _ZTV10CGdbCursor=0x09828700 _ZdlPv=0x0807e414 */
#pragma interface

void operator delete(void *memory);

class CGdbScope {
public:
    CGdbScope() {}
    ~CGdbScope() {}
};

class CGdbCursor {
public:
    virtual ~CGdbCursor();

private:
    bool m_isOpen;
    int m_8[3];
    long long m_position;
    void *m_first;
    int m_32;
    void *m_last;
};

CGdbCursor::~CGdbCursor()
{
    CGdbScope scope;
    m_isOpen = false;
    m_position = 0;
    m_first = 0;
    m_last = 0;
}
