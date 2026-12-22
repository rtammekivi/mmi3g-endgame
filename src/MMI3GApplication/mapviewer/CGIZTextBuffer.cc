/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
class CGIZTextBuffer {
public:
    const char *skipLine(const char *position) const __asm__("FUN_08d573dc");

private:
    char *m_text;
    int m_4;
};

static inline int isText(char character)
{
    return character && character != '\n';
}

const char *CGIZTextBuffer::skipLine(const char *position) const
{
    if (position) {
        while (isText(*position))
            position++;
        while (*position == '\n')
            position++;
    }
    return position;
}
