/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CWaySignC1ERK13CWayFlagEntry=0x08229752 */
struct CWayFlagEntry {
    int m_values[14];
};

struct CWayFlagData {
    int m_values[17];
    short m_count;
    CWayFlagEntry m_entries[12];
};

class CWayFlagList {
public:
    void clear() __asm__("FUN_08226a70");
    int append(const int &flag) __asm__("FUN_08226a82");
};

class CWayFlagMask {
public:
    int isSet(int index) const __asm__("FUN_08226894");

private:
    unsigned int m_flags;
};

class CWaySign {
public:
    CWaySign(const CWayFlagEntry &entry);
    int isOpen() __asm__("FUN_08229794");
    int isClosed() __asm__("FUN_082297b0");

private:
    int m_value;
};

int isEntrySelected(const void *mask, int index) __asm__("FUN_08226960");

class CWayFlagReader {
public:
    int readFlags(const CWayFlagData &data, CWayFlagList *list) __asm__("FUN_08226aac");
    int isUsed(const CWayFlagEntry *entry) __asm__("FUN_08226984");
    bool hasSign(const CWayFlagData &data, const void *mask) __asm__("FUN_082269c4");

private:
    int m_values[3];
    CWayFlagMask m_mask;
};

int CWayFlagReader::readFlags(const CWayFlagData &data, CWayFlagList *list)
{
    int count = 0;
    list->clear();
    for (int i = 0; i < data.m_count; i++) {
        if (!isUsed(&data.m_entries[i])) {
            list->append(1);
            count++;
        } else {
            list->append(0);
        }
    }
    return count;
}

bool CWayFlagReader::hasSign(const CWayFlagData &data, const void *mask)
{
    bool isFound = false;
    int count = 0;
    for (int i = 0; i < data.m_count; i++) {
        if (isEntrySelected(mask, i)) {
            CWaySign sign(data.m_entries[i]);
            count++;
            if (sign.isOpen())
                isFound = true;
            if (m_mask.isSet(6) && sign.isClosed())
                isFound = true;
        }
    }
    if (!isFound && count > 1)
        isFound = true;
    return isFound;
}
