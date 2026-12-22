/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CDateTimeC1Ev=0x0832a81c _ZN9CDateTimeC1Ex=0x0832a894 */
class CDateTime {
public:
    CDateTime();
    CDateTime(long long microseconds);
    CDateTime(const CDateTime &other);

private:
    int m_0[2];
};

enum { VARIANT_TIME = 10 };
enum { MICROSECONDS_PER_SECOND = 1000000 };

class CHBVariant {
public:
    CDateTime toTime() const __asm__("FUN_083291f0");

private:
    char m_type;
    unsigned m_value;
};

CDateTime CHBVariant::toTime() const
{
    if (m_type == VARIANT_TIME)
        return CDateTime((unsigned long long)m_value * MICROSECONDS_PER_SECOND);
    return CDateTime();
}
