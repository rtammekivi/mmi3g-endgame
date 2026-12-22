/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
struct CHBParameterRecord {
    int operator==(const CHBParameterRecord &other) const { return m_tag == other.m_tag; }

    unsigned short m_tag;
    int m_4[4];
};

class CHBParameterRecords {
public:
    int indexOf(const CHBParameterRecord &record) const __asm__("FUN_080a197c");

private:
    int m_count;
    int m_capacity;
    CHBParameterRecord *m_records;
};

int CHBParameterRecords::indexOf(const CHBParameterRecord &record) const
{
    int index = -1;
    if (m_count > 0) {
        index = m_count;
        while (index-- && !(record == m_records[index]))
            ;
    }
    return index;
}
