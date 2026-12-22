/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
struct CTunerVersion {
    int m_values[3];
};

enum { ATTRIBUTE_VERSION = 0xc0000008 };

class CSPHSDARSTunerStub {
public:
    void updateVersion(const CTunerVersion &version) __asm__("FUN_091a23f0");
    void sendAttribute(unsigned id) __asm__("FUN_091a1ee0");

private:
    char m_0[200];
    CTunerVersion m_version;
};

void CSPHSDARSTunerStub::updateVersion(const CTunerVersion &version)
{
    m_version = version;
    sendAttribute(ATTRIBUTE_VERSION);
}
