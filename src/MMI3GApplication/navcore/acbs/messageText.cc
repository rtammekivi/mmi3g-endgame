/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 __assert=0x0804cd20 */
enum { MessageIncomplete = -4099, MessageOverflow = -4097 };
enum { TextTag = 0, TagBits = 2, StepBits = 6, ByteBits = 8, UpEscape = 31, DownEscape = -32 };

struct SMessage {
    char m_text[516];
    char m_stream[12];
    int m_isValid;
    char m_214[8];
    int m_isFull;
};

extern const char g_noText[] __asm__("s_09871064");
extern const char g_sourceFile[] __asm__("s_09871074");

extern "C" int strlen(const char *text);
extern "C" void __assert(const char *condition, const char *file, int line, const char *function);
void putStreamBits(void *stream, unsigned value, int count) __asm__("FUN_08e7d578");
int putMessageText(SMessage *message, const char *text, int length) __asm__("FUN_08e8159c");
const char *getMessageText(SMessage *message, int *length) __asm__("FUN_08e816dc");

int putMessageText(SMessage *message, const char *text, int length)
{
    if (!text)
        __assert(g_noText, g_sourceFile, 45, 0);
    if (length < 0)
        length = strlen(text);
    if (message->m_isFull)
        return MessageIncomplete;
    putStreamBits(message->m_stream, TextTag, TagBits);
    putStreamBits(message->m_stream, length, ByteBits);
    if (length == 0)
        return 0;
    putStreamBits(message->m_stream, *text++, ByteBits);
    length--;
    while (length > 0) {
        int step = text[0] - text[-1];
        if (step >= UpEscape) {
            putStreamBits(message->m_stream, UpEscape, StepBits);
            putStreamBits(message->m_stream, step, ByteBits);
        } else if (step <= DownEscape) {
            putStreamBits(message->m_stream, DownEscape, StepBits);
            putStreamBits(message->m_stream, step, ByteBits);
        } else {
            putStreamBits(message->m_stream, step, StepBits);
        }
        text++;
        length--;
    }
    return message->m_isValid ? 0 : MessageOverflow;
}

const char *getMessageText(SMessage *message, int *length)
{
    if (!message->m_isFull)
        return 0;
    *length = strlen(message->m_text);
    return message->m_text;
}
