/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CByteListC1Ev=0x08085636 */
class CByteList {
public:
    CByteList();
    void append(const signed char &value) __asm__("FUN_08066ae0");

private:
    int m_count;
    int m_capacity;
    signed char *m_data;
    signed char m_default;
};

class CPDTCPConfiguration {
public:
    CByteList getParameters() const __asm__("FUN_085f1298");
};

CByteList CPDTCPConfiguration::getParameters() const
{
    CByteList parameters;
    parameters.append(34);
    parameters.append(52);
    parameters.append(-55);
    return parameters;
}
