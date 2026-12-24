/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
class CMostParser {
public:
    int parse(const char *data, int size, const char **names, int amount, unsigned short kind, unsigned short flags) __asm__("FUN_09391a0c");

private:
    int m_0;
};

class CMostLinkParser {
public:
    int parse(const char *data, int size, int kind, int amount) __asm__("FUN_09391b24");

private:
    int m_0;
};

int parsePage(const char *data, int size, int kind, int amount, int state) __asm__("FUN_0938e098");
int parseDetails(const char *data, int size, int kind, int amount) __asm__("FUN_0938e200");
int parseHead(const char *data, int size, int kind) __asm__("FUN_0938e318");

int readDirectory(const char *data, int size, const char **names, int amount, unsigned short kind, unsigned short flags) __asm__("FUN_0938e3c8");
int readLinks(const char *data, int size, int kind, int amount) __asm__("FUN_0938e418");
int readPage(const char *data, int size, int kind, int amount, int state) __asm__("FUN_0938e60c");
int readDetails(const char *data, int size, int kind, int amount) __asm__("FUN_0938e634");
int readHead(const char *data, int size, int kind) __asm__("FUN_0938e654");

int readDirectory(const char *data, int size, const char **names, int amount, unsigned short kind, unsigned short flags)
{
    CMostParser parser;
    return parser.parse(data, size, names, amount, kind, flags) ? 0 : -1;
}

int readLinks(const char *data, int size, int kind, int amount)
{
    CMostLinkParser parser;
    return parser.parse(data, size, kind, amount) ? 0 : -1;
}

int readPage(const char *data, int size, int kind, int amount, int state)
{
    return parsePage(data, size, kind, amount, state) ? 0 : -1;
}

int readDetails(const char *data, int size, int kind, int amount)
{
    return parseDetails(data, size, kind, amount) ? 0 : -1;
}

int readHead(const char *data, int size, int kind)
{
    return parseHead(data, size, kind) ? 0 : -1;
}
