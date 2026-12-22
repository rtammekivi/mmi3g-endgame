/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 */
unsigned strlen(const char *text);

struct STextBuffer {
    int m_0;
    int m_size;
    char *m_text;
};

void trimLeft(struct STextBuffer *buffer) __asm__("FUN_08e7d478");
void trimRight(struct STextBuffer *buffer) __asm__("FUN_08e7d4e4");

void trimLeft(struct STextBuffer *buffer)
{
    while (buffer->m_text[0] == ' ' || buffer->m_text[0] == '\t' || buffer->m_text[0] == '\n') {
        int length = strlen(buffer->m_text);
        int i;
        for (i = 1; i < length; i++)
            buffer->m_text[i - 1] = buffer->m_text[i];
        buffer->m_text[length - 1] = 0;
    }
}

void trimRight(struct STextBuffer *buffer)
{
    int last = strlen(buffer->m_text) - 1;
    while (buffer->m_text[last] == ' ' || buffer->m_text[last] == '\t' || buffer->m_text[last] == '\n') {
        buffer->m_text[last] = 0;
        last = strlen(buffer->m_text) - 1;
    }
}
