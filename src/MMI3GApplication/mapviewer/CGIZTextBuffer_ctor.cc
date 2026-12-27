/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN14CGIZTextBufferC1EP4FILE=0x08d57330 _Znaj=0x0807e760 feof=0x08049be8 fgetc=0x0804bf04 rewind=0x0804c700 */
struct FILE;

extern "C" {
int feof(FILE *file);
int fgetc(FILE *file);
void rewind(FILE *file);
}

class CGIZTextBuffer {
public:
    CGIZTextBuffer(FILE *file);
    void convertLineEnds() __asm__("FUN_08d57300");

private:
    char *m_text;
    int m_id;
};

CGIZTextBuffer::CGIZTextBuffer(FILE *file)
    : m_text(0)
    , m_id(1)
{
    if (file) {
        unsigned size = 0;
        while (!feof(file)) {
            fgetc(file);
            size++;
        }
        m_text = new char[size];
        if (m_text) {
            rewind(file);
            for (unsigned i = 0; i < size; i++) {
                char *text = m_text;
                text[i] = fgetc(file);
            }
            m_text[size - 1] = 0;
            convertLineEnds();
        }
    }
}
