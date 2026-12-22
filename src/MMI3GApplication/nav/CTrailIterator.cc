/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CTrailPosition {
    int m_values[7];
};

struct CTrailBuffer {
    int m_handle;
    int m_count;
    CTrailPosition m_positions[32];
};

class CTrail {
public:
    int read(unsigned int index, CTrailBuffer *buffer) __asm__("FUN_0820d398");
};

class CTrailList {
public:
    CTrail *getTrail(unsigned short id) __asm__("FUN_0820ca98");
};

CTrailList *getTrailList() __asm__("FUN_0820c9d8");

extern const CTrailPosition noPosition __asm__("d_09a32a2c");

class CTrailIterator {
public:
    const CTrailPosition &getPosition() __asm__("FUN_0822a34c");

private:
    CTrailBuffer m_buffer;
    short m_segment;
    unsigned int m_index;
    unsigned short m_trail;
    int m_atEnd;
};

const CTrailPosition &CTrailIterator::getPosition()
{
    if (m_buffer.m_count <= m_segment) {
        CTrail *trail = getTrailList()->getTrail(m_trail);
        if (trail && trail->read(m_index, &m_buffer)) {
            m_segment = 0;
            return m_buffer.m_positions[0];
        }
        m_atEnd = 1;
        m_segment = 0;
        m_index = 0;
        return noPosition;
    }
    if (m_segment < 0) {
        CTrail *trail = getTrailList()->getTrail(m_trail);
        if (trail) {
            unsigned int index = m_index;
            int count = 32;
            if (index + 1 < (unsigned int)count)
                count = (unsigned short)(index + 1);
            if (trail->read(index - count + 1, &m_buffer) && m_buffer.m_count >= count) {
                m_segment = count - 1;
                return m_buffer.m_positions[m_segment];
            }
        }
        m_atEnd = 1;
        m_segment = 0;
        m_index = 0;
        return noPosition;
    }
    return m_buffer.m_positions[m_segment];
}
