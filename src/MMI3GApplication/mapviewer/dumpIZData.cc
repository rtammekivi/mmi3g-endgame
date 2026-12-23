/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: fprintf=0x0804a7f0 */
struct FILE;

class CHBByteArray {
public:
    const char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }

private:
    int m_0[4];
    unsigned m_size;
};

extern "C" int fprintf(FILE *file, const char *format, ...);
extern const char s_header[] __asm__("s_09839bd4");
extern const char s_byte[] __asm__("s_09839be0");
extern const char s_lineEnd[] __asm__("s_09839be4");
extern const char s_separator[] __asm__("s_09839be8");

enum { BYTES_PER_LINE = 16 };

void dumpIZData(const CHBByteArray &data, FILE *file) __asm__("FUN_08d56084");

void dumpIZData(const CHBByteArray &data, FILE *file)
{
    if (file) {
        unsigned i = 0;
        int column = 0;
        const char *bytes = data.data();
        fprintf(file, s_header, data.size());
        for (; i < data.size(); i++) {
            fprintf(file, s_byte, bytes[i]);
            column++;
            if (column == BYTES_PER_LINE) {
                column = 0;
                fprintf(file, s_lineEnd);
            } else {
                fprintf(file, s_separator);
            }
        }
    }
}
