/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CLwtLocationInputCache.h"

int CLwtBlockTable::add(int block)
{
    const unsigned short hash = getHash(block);
    int result = 0;
    short index = m_hashes[hash];
    while (index != -1) {
        SBlock &entry = m_blocks[index];
        if (entry.m_id == block) {
            entry.m_flags |= 1;
            result = 1;
            goto done;
        }
        index = entry.m_next;
    }
    if (m_amount < BlockAmount) {
        SBlock &entry = m_blocks[m_amount];
        entry.m_id = block;
        entry.m_flags = 1;
        m_collisions += m_hashes[hash] != -1;
        entry.m_next = m_hashes[hash];
        m_hashes[hash] = m_amount;
        m_amount++;
        result = 1;
    }
done:
    return result;
}
