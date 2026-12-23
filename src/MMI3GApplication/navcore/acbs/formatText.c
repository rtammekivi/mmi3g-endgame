/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */
typedef __builtin_va_list Arguments;

typedef struct {
    char *m_text;
    unsigned m_length;
    unsigned m_size;
} STextBuffer;

typedef void (*TextWriter)(const char *text, unsigned size, void *context);

int formatArguments(const char *format, TextWriter writer, void *context, Arguments arguments) __asm__("FUN_08e862b4");
void appendText(const char *text, unsigned size, void *context) __asm__("FUN_08e85774");
int scanArguments(const char **text, const char **format, Arguments arguments) __asm__("FUN_08e8720c");

int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
int vformatText(char *text, unsigned size, const char *format, Arguments arguments) __asm__("FUN_08e857c8");
int formatText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int vformatUnlimited(char *text, const char *format, Arguments arguments) __asm__("FUN_08e858bc");
int formatUnlimited(char *text, const char *format, ...) __asm__("FUN_08e85900");

int scanText(const char *text, const char *format, ...)
{
    if (text && *text) {
        Arguments arguments;
        __builtin_va_start(arguments, format);
        return scanArguments(&text, &format, arguments);
    }
    return -1;
}

int vformatText(char *text, unsigned size, const char *format, Arguments arguments)
{
    STextBuffer buffer;
    int result;
    buffer.m_text = text;
    buffer.m_length = 0;
    buffer.m_size = size;
    formatArguments(format, appendText, &buffer, arguments);
    if (buffer.m_length < size) {
        text[buffer.m_length] = 0;
        result = buffer.m_length;
    } else if (size) {
        text[size - 1] = 0;
        result = -buffer.m_length;
    } else {
        result = buffer.m_length ? -buffer.m_length : -1;
    }
    return result;
}

int formatText(char *text, unsigned size, const char *format, ...)
{
    Arguments arguments;
    int result;
    __builtin_va_start(arguments, format);
    result = vformatText(text, size, format, arguments);
    __builtin_va_end(arguments);
    return result;
}

int vformatUnlimited(char *text, const char *format, Arguments arguments)
{
    int result = vformatText(text, -1, format, arguments);
    if (result >= 0)
        text[result] = 0;
    return result;
}

int formatUnlimited(char *text, const char *format, ...)
{
    Arguments arguments;
    int result;
    __builtin_va_start(arguments, format);
    result = vformatUnlimited(text, format, arguments);
    __builtin_va_end(arguments);
    return result;
}
