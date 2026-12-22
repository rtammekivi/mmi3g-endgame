/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CGtmChunkTable {
public:
    int getOffset(int type) __asm__("FUN_08231fd0");
    int getCount(int type) __asm__("FUN_0823200c");

private:
    int m_header[3];
    int m_values[6];
};

int CGtmChunkTable::getOffset(int type)
{
    int offset = 0;
    switch (type) {
    case 0:
        offset = m_values[0];
        break;
    case 1:
        offset = m_values[1];
        break;
    case 2:
        offset = m_values[4];
        break;
    }
    return offset;
}

int CGtmChunkTable::getCount(int type)
{
    int count = 0;
    switch (type) {
    case 0:
        count = m_values[1];
        break;
    case 1:
        count = m_values[3];
        break;
    case 2:
        count = m_values[5];
        break;
    }
    return count;
}
