/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
struct SNavTreePosition {
    int m_offset;
    unsigned short m_child;
};

class CNavTreeStack {
public:
    int current(SNavTreePosition &position) __asm__("FUN_08f3ea1a");
    int next() __asm__("FUN_08f3ea48");
    int push(const SNavTreePosition &position) __asm__("FUN_08f3ea66");
    int setTop(const SNavTreePosition &position) __asm__("FUN_08f3ea96");
    int pop() __asm__("FUN_08f3eabc");
    int clear() __asm__("FUN_08f3ead8");

    int m_depth;
    int m_size;
    SNavTreePosition m_positions[1];
};

struct SNavTreeState {
    int m_0[4];
    unsigned short m_valueWidth;
    unsigned short m_offsetWidth;
};

class CNavTreeReader {
public:
    int select(const SNavTreeState &state, unsigned offset) __asm__("FUN_08f3f010");
    int selectChild(const SNavTreeState &parent, unsigned offset) __asm__("FUN_08f3f05c");

private:
    enum {
        OFFSET_WIDTH = 1,
        VALUE_WIDTH = 2,
        CHILD = 3
    };

    const unsigned char *m_data;
    int m_4[11];
    CNavTreeStack m_stack;
};

int CNavTreeReader::selectChild(const SNavTreeState &parent, unsigned offset)
{
    SNavTreePosition position;
    if (m_stack.current(position) && position.m_offset) {
        if (position.m_offset == offset)
            m_stack.next();
        else
            return 0;
    } else {
        position.m_offset = offset;
        position.m_child = 0;
        if (!m_stack.push(position))
            return 0;
    }
    SNavTreeState state = parent;
    unsigned short child = 0;
    for (;;) {
        switch (m_data[offset++]) {
        case OFFSET_WIDTH:
            state.m_offsetWidth = 0;
            for (int i = 2; i > 0; i--) {
                state.m_offsetWidth <<= 8;
                state.m_offsetWidth += m_data[offset++];
            }
            break;
        case VALUE_WIDTH:
            state.m_valueWidth = 0;
            for (int i = 2; i > 0; i--) {
                state.m_valueWidth <<= 8;
                state.m_valueWidth += m_data[offset++];
            }
            break;
        case CHILD: {
            unsigned childOffset = 0;
            for (int i = state.m_offsetWidth; i > 0; i--) {
                childOffset <<= 8;
                childOffset += m_data[offset++];
            }
            if (position.m_child <= child) {
                if (childOffset && select(state, childOffset)) {
                    position.m_child = child;
                    m_stack.setTop(position);
                    m_stack.pop();
                    return 1;
                }
            }
            break;
        }
        default:
            m_stack.clear();
            return 0;
        }
        child++;
    }
}
