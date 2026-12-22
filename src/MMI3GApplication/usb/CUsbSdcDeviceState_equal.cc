/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CUsbSdcDeviceState {
    int operator==(const CUsbSdcDeviceState &other) const __asm__("FUN_089c1926");

    signed char m_type;
    int m_value;
};

int CUsbSdcDeviceState::operator==(const CUsbSdcDeviceState &other) const
{
    return this == &other || (m_type == other.m_type && m_value == other.m_value);
}
