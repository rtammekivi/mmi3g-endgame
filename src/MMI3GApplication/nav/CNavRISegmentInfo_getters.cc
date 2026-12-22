/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CNavRISegmentInfo {
public:
    int getPosition(int &longitude, int &latitude) __asm__("FUN_08e36204");
    int getInfo13(int &value) __asm__("FUN_08e36328");
    int getInfo14(int &value) __asm__("FUN_08e36348");

private:
    int m_vtable;
    int m_id;
    int m_value;
    int m_latitude;
};

int CNavRISegmentInfo::getPosition(int &longitude, int &latitude)
{
    longitude = m_value;
    latitude = m_latitude;
    return 1;
}

int CNavRISegmentInfo::getInfo13(int &value)
{
    int found = 0;
    value = found;
    if (m_id == 13) {
        found = 1;
        value = m_value;
    }
    return found;
}

int CNavRISegmentInfo::getInfo14(int &value)
{
    int found = 0;
    value = found;
    if (m_id == 14) {
        found = 1;
        value = m_value;
    }
    return found;
}
