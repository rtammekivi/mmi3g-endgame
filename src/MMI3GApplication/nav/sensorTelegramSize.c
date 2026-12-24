/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 */
unsigned strlen(const char *text);

typedef struct {
    unsigned m_kind;
    char m_text[2];
    char m_name[2];
    unsigned short m_length;
} SSensorTelegram;

enum { MinimumSize = 4, MaximumSize = 436 };

unsigned getSensorTelegramSize(const SSensorTelegram *telegram, int size) __asm__("FUN_09383dcc");

unsigned getSensorTelegramSize(const SSensorTelegram *telegram, int size)
{
    if (size < MinimumSize)
        return 0;
    unsigned result = 4;
    switch (telegram->m_kind) {
    case 1:
    case 6:
        result = 18;
        break;
    case 2:
    case 7:
        result = 12;
        break;
    case 4:
    case 8:
        result = strlen(telegram->m_name) + 7;
        break;
    case 21:
    case 31:
        result = telegram->m_length + 12;
        break;
    case 3:
    case 33:
        result = 16;
        break;
    case 5:
        result = strlen(telegram->m_text) + 5;
        break;
    case 22:
    case 32:
        result = 10;
        break;
    case 9:
        result = 16;
        break;
    case 20:
        result = 12;
        break;
    case 23:
        result = 436;
        break;
    case 24:
        result = 60;
        break;
    case 25:
        result = 22;
        break;
    case 26:
        result = 20;
        break;
    case 27:
        result = 24;
        break;
    case 28:
        result = 160;
        break;
    case 0:
        result = 0;
        break;
    }
    if (result > MaximumSize)
        result = 0;
    return result;
}
