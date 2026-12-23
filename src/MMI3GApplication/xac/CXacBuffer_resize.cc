/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN10CXacBufferD1Ev=0x0924b5ec _Znaj=0x0807e760 */

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size) throw();

class CXacBuffer {
public:
    ~CXacBuffer();
    bool resize(unsigned size) __asm__("FUN_0924b5a0");
    void clear() __asm__("FUN_0924b57c");

    char *m_data;
    unsigned m_size;
};

bool CXacBuffer::resize(unsigned size)
{
    clear();
    if (size) {
        m_data = new char[size];
        m_size = size;
    }
    return m_data && m_size;
}

CXacBuffer::~CXacBuffer()
{
    clear();
}
