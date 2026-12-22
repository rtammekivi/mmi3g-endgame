/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGNavDevRouteSM {
public:
    void reset() __asm__("FUN_08d9752c");

private:
    char m_machine[236];
    int m_requested[4];
    int m_received[3];
};

void CGNavDevRouteSM::reset()
{
    m_requested[0] = 0;
    m_requested[1] = 0;
    m_requested[2] = 0;
    m_requested[3] = 0;
    m_received[0] = 0;
    m_received[1] = 0;
    m_received[2] = 0;
}
