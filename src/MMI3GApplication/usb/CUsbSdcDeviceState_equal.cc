/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CUsbSdcDeviceState {
    int operator==(const CUsbSdcDeviceState &other) const __asm__("FUN_089c1926");

    unsigned char m_type;
    int m_value;
};

int CUsbSdcDeviceState::operator==(const CUsbSdcDeviceState &other) const
{
    if (this == &other)
        return 1;
    if (m_type == other.m_type && m_value == other.m_value)
        return 1;
    return 0;
}
