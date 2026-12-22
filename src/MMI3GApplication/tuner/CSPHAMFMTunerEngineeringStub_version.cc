/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
struct CTunerVersion {
    int m_values[3];
};

enum { ATTRIBUTE_VERSION = 0xc0000005 };

class CSPHAMFMTunerEngineeringStub {
public:
    void updateVersion(const CTunerVersion &version) __asm__("FUN_0912eb48");
    void sendAttribute(unsigned id) __asm__("FUN_0912de24");

private:
    char m_0[112];
    CTunerVersion m_version;
};

void CSPHAMFMTunerEngineeringStub::updateVersion(const CTunerVersion &version)
{
    m_version = version;
    sendAttribute(ATTRIBUTE_VERSION);
}
