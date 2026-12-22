/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBDmsError {
    CHBDmsError &operator=(const CHBDmsError &other) __asm__("FUN_08330018");

    int m_code;
    void *m_text;
};

enum { ATTRIBUTE_STATUS = 0xc0000000 };

class CHBDmsStub {
public:
    void setStatus(const CHBDmsError &status) __asm__("FUN_08330970");
    void sendAttribute(unsigned id) __asm__("FUN_083308ec");

private:
    int m_0[27];
    CHBDmsError m_status;
};

void CHBDmsStub::setStatus(const CHBDmsError &status)
{
    m_status = status;
    sendAttribute(ATTRIBUTE_STATUS);
}
