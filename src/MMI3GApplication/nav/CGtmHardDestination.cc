/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-omit-frame-pointer */

struct CViewpoint {
    int m_way;
    int m_segment;
};

class CGtmHardDestination {
public:
    CViewpoint *readNext() __asm__("FUN_08232200");
    int bufferViewpointChunk() __asm__("FUN_082320a8");

private:
    int m_values[9];
    unsigned int m_type;
    int m_values2[5];
    int m_last;
    int m_first;
    int m_index;
    int m_count;
    CViewpoint *m_buffer;
    int m_bufferSize;
};

CViewpoint *CGtmHardDestination::readNext()
{
    CViewpoint *point = 0;
    int isBuffered = 1;
    if (m_type <= 1 && m_buffer) {
        if (!(m_index <= m_last || (m_count != -1 && m_index >= m_count - 1)))
            isBuffered = bufferViewpointChunk();
        if (isBuffered) {
            if (m_index <= m_last) {
                point = &m_buffer[m_index - m_first];
                m_index++;
            }
        }
    }
    return point;
}
