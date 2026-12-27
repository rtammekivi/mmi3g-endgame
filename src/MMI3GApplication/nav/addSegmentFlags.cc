/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
class CSegmentFlags {
public:
    CSegmentFlags(short bits) : m_bits(bits) {}

    int bits() const __asm__("FUN_0828c546");
    void setBits(const short &bits) __asm__("FUN_0828c574");
    CSegmentFlags &add(short bits) __asm__("FUN_08295dac");

    short m_bits;
};

CSegmentFlags &CSegmentFlags::add(short bits)
{
    short all;
    const CSegmentFlags &added = CSegmentFlags(bits);
    if (added.bits()) {
        all = this->bits();
        all |= added.bits();
        setBits(all);
    }
    return *this;
}
