/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN12CGdbRefTableD1Ev=0x08cb5abc _ZN12CGdbRefTableD0Ev=0x08cb5ae4 _ZTV12CGdbRefTable=0x0982098c */
#pragma interface

class CHeapObject {
public:
    virtual ~CHeapObject();
    static void operator delete(void *object) __asm__("FUN_080b6afc");

private:
    char m_object[24];
};

class CGdbRefTable : public CHeapObject {
public:
    virtual ~CGdbRefTable();

private:
    int m_blocks;
    char m_directory[12];
    int m_levels;
    char m_header[20];
    int m_offsets;
};

CGdbRefTable::~CGdbRefTable()
{
    m_blocks = 0;
    m_levels = 0;
    m_offsets = 0;
}
