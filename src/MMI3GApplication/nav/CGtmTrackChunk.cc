/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CGtmChunkSource;

class CGtmTrackChunk {
public:
    bool readFrom(CGtmChunkSource *source, int offset) __asm__("FUN_082315f4");
    bool read(int offset) __asm__("FUN_08231e1c");
    int getPosition() __asm__("FUN_08231554");
    int readPoints(int offset, void *points, int size) __asm__("FUN_082322a8");

private:
    void *m_vtable;
    int m_isValid;
    int m_offset;
    int m_headerOffset;
    int m_trackOffset;
    int m_headerEnd;
    int m_trackEnd;
    int m_pointOffset;
    int m_pointEnd;
    int m_values[13];
    int m_previousTrack;
    int m_previousTrackEnd;
    int m_previousPoint;
    int m_nextHeader;
    int m_nextHeaderEnd;
    int m_nextPoint;
    int m_values2[7];
    char m_points[1];
};

bool CGtmTrackChunk::readFrom(CGtmChunkSource *source, int offset)
{
    bool isRead = false;
    int size = 0;
    m_offset = offset;
    if (read(offset)) {
        if (m_nextPoint && m_nextPoint != m_nextHeaderEnd && m_nextPoint != m_nextHeader) {
            m_pointOffset = m_offset + m_nextPoint;
            size = m_pointOffset - m_offset - 56;
        }
        if (m_nextHeaderEnd && m_nextHeaderEnd != m_nextHeader) {
            m_headerEnd = m_offset + m_nextHeaderEnd;
            if (!size)
                size = m_headerEnd - m_offset - 56;
        }
        if (m_nextHeader) {
            m_headerOffset = m_offset + m_nextHeader;
            if (!size)
                size = m_headerOffset - m_offset - 56;
        } else if (!size) {
            size = getPosition() - m_offset - 56;
        }
        if (m_previousPoint && m_previousPoint != m_previousTrackEnd && m_previousPoint != m_previousTrack)
            m_pointEnd = m_offset - m_previousPoint;
        if (m_previousTrackEnd && m_previousTrackEnd != m_previousTrack)
            m_trackEnd = m_offset - m_previousTrackEnd;
        if (m_previousTrack)
            m_trackOffset = m_offset - m_previousTrack;
        isRead = size && readPoints(offset + 56, m_points, size);
    }
    return isRead;
}
