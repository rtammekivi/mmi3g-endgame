/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strncpy=0x0804b1ac */
struct SSignPostField {
    int m_type;
    SSignPostField *m_next;
    char m_text[224];
};

extern const char fieldSeparator[] __asm__("s_09467680");

extern "C" char *strncpy(char *destination, const char *source, unsigned int size);
extern "C" unsigned int strlcat(char *destination, const char *source, unsigned int size) __asm__("FUN_08edb6e4");
int signPostFieldText(void *self, const SSignPostField *field, char *text) __asm__("FUN_082c34a0");

int signPostFieldText(void *self, const SSignPostField *field, char *text)
{
    switch (field->m_type) {
    case 3:
    case 4:
    case 5:
        strncpy(text, field->m_text, sizeof(field->m_text));
        return 1;
    case 6:
        strncpy(text, field->m_text, sizeof(field->m_text));
        for (SSignPostField *next = field->m_next; next; next = next->m_next) {
            if (next->m_type == 9) {
                strlcat(text, fieldSeparator, sizeof(next->m_text) - 1);
                strlcat(text, next->m_text, sizeof(next->m_text) - 1);
                break;
            }
        }
        return 1;
    }
    return 0;
}
