/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SRouteEntry {
    int m_id;
    int m_order;
};

int compareRouteEntries(const SRouteEntry *first, const SRouteEntry *second) __asm__("FUN_08223cc0");

int compareRouteEntries(const SRouteEntry *first, const SRouteEntry *second)
{
    if (int both = first && second)
        return first->m_order - second->m_order;
    return 0;
}

struct SAttributePair {
    unsigned char m_type;
    unsigned char m_value;
};

class CAttributePairList {
public:
    int next(int &index, SAttributePair &pair) const __asm__("FUN_08267c4c");

private:
    int m_count;
    SAttributePair m_pairs[1];
};

int CAttributePairList::next(int &index, SAttributePair &pair) const
{
    int found = 0;
    ++index;
    if (index >= 0 && index < m_count) {
        pair.m_type = m_pairs[index].m_type;
        pair.m_value = m_pairs[index].m_value;
        found = 1;
    } else {
        pair.m_type = 0;
        pair.m_value = 0;
    }
    return found;
}

class CSegmentIdSet {
public:
    int add(const int &id) __asm__("FUN_08270514");

private:
    short m_count;
    int m_ids[36];
};

int CSegmentIdSet::add(const int &id)
{
    for (int i = 0; i < m_count; i++)
        if (m_ids[i] == id)
            return 2;
    if (m_count < 36) {
        m_ids[m_count++] = id;
        return 2;
    }
    return 1;
}

int roundSpeechDistance(int distance) __asm__("FUN_082afac0");

int roundSpeechDistance(int distance)
{
    if (distance > 89) {
        if (distance > 149)
            return (distance + 35) / 100 * 100;
        return 100;
    }
    return 0;
}

extern short speechPhraseCount __asm__("d_09a32efc");

void clearSpeechPhrases() __asm__("FUN_082bb8b0");

void clearSpeechPhrases()
{
    speechPhraseCount = 0;
}
