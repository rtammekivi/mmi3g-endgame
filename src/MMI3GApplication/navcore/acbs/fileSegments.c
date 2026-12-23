/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
typedef struct SFileSegment {
    int m_start;
    unsigned m_size;
    struct SFileSegment *m_next;
} SFileSegment;

const SFileSegment *findSegment(const SFileSegment *segment, unsigned *offset, unsigned distance) __asm__("FUN_08e8acb0");

const SFileSegment *findSegment(const SFileSegment *segment, unsigned *offset, unsigned distance)
{
    unsigned position = *offset + distance;
    while (segment) {
        if (position < segment->m_size) {
            *offset = position;
            return segment;
        }
        position -= segment->m_size;
        segment = segment->m_next;
    }
    return 0;
}
