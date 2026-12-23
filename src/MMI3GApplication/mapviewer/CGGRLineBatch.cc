/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGGRLineBatchC1Ev=0x092b37d4 _ZN13CGGRLineBatchD1Ev=0x092b386c free=0x0805e7a0 */
extern "C" void free(void *memory);

extern int capSegments __asm__("d_09a5f628");

class CGGRValue {
public:
    CGGRValue() : m_value(0) {}
    CGGRValue(int value) : m_value(value) {}
    CGGRValue(float value) : m_value(value) {}
    ~CGGRValue() {}
    CGGRValue &operator=(const CGGRValue &other)
    {
        m_value = other.m_value;
        return *this;
    }

private:
    float m_value;
};

class CGGRLineBatch {
public:
    CGGRLineBatch();
    ~CGGRLineBatch();
    void invalidate() __asm__("FUN_092b4330");
    static void setStackSize(int size) __asm__("FUN_092b38c4");

private:
    enum { CapCount = 12, CapPoints = 16, PointCount = CapCount * CapPoints };

    void *m_data;
    void *m_end;
    int m_capacity;
    CGGRValue m_points[PointCount * 2];
    int m_isChanged[PointCount];
    CGGRValue m_scale[2];
    int m_2324;
    int m_count;
};

CGGRLineBatch::CGGRLineBatch() : m_data(0), m_end(0), m_capacity(0)
{
    m_count = 0;
    m_scale[0] = m_scale[1] = 0;
    for (unsigned i = 0; i < PointCount * 2; i++)
        m_points[i] = 0.0f;
    for (unsigned i = 0; i < PointCount; i++)
        m_isChanged[i] = 1;
}

CGGRLineBatch::~CGGRLineBatch()
{
    if (m_data)
        free(m_data);
}

void CGGRLineBatch::setStackSize(int size)
{
    capSegments = (size - 128) / 12;
}

void CGGRLineBatch::invalidate()
{
    for (int i = 0; i < PointCount; i++)
        m_isChanged[i] = 1;
}
