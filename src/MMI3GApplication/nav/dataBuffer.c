/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef struct SDebprot SDebprot;

typedef struct {
    char *m_data;
    char *m_next;
    unsigned m_size;
} SDataBuffer;

enum { AlignmentMask = 3, MinimumSize = 4 };

extern const SDebprot g_error __asm__("d_09d2aa88");
extern const char g_file[] __asm__("s_09a1efa0");

void printDebprotLine(const SDebprot *config, const char *format, int line, ...) __asm__("FUN_08e832b0");

void initDataBuffer(SDataBuffer *buffer, char *data, unsigned size) __asm__("FUN_0938ffa8");

void initDataBuffer(SDataBuffer *buffer, char *data, unsigned size)
{
    if (!buffer) {
        printDebprotLine(&g_error, g_file, 27, 0);
        return;
    }
    if (!data) {
        printDebprotLine(&g_error, g_file, 28, 0);
        return;
    }
    if ((int)data & AlignmentMask) {
        printDebprotLine(&g_error, g_file, 29, data);
        return;
    }
    if (size <= MinimumSize) {
        printDebprotLine(&g_error, g_file, 30, size);
        return;
    }
    buffer->m_data = data;
    buffer->m_next = data;
    buffer->m_size = size;
}
