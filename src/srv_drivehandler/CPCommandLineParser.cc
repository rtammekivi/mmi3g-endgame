/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN19CPCommandLineParserC1EiPPc=0x0806cecc */
extern "C" int strcmp(const char *a, const char *b);
extern "C" int strncmp(const char *a, const char *b, unsigned size);
extern "C" unsigned strlen(const char *s);
extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int sscanf(const char *s, const char *format, ...);
extern "C" int sprintf(char *to, const char *format, ...);

extern void hbAssert(int line, const char *file) __asm__("FUN_0805b30c");

class CPCommandLineParser {
public:
    CPCommandLineParser(int argc, char **argv);
    bool hasOption(const char *name) __asm__("FUN_0806d10c");
    bool getInt(const char *name, int *value) __asm__("FUN_0806cf30");
    bool getString(const char *name, char *value, unsigned size) __asm__("FUN_0806cffc");

private:
    int m_argc;
    char **m_argv;
};

CPCommandLineParser::CPCommandLineParser(int argc, char **argv) : m_argc(argc), m_argv(argv)
{
    if ((argv == 0 && argc != 0) == 0) {
        for (int i = 0; i < argc; i++) {
            if (argv[i] == 0) {
                hbAssert(39, "CPCommandLineParser.cpp");
                m_argc = i;
                break;
            }
        }
    } else {
        hbAssert(33, "CPCommandLineParser.cpp");
        m_argc = 0;
    }
}

bool CPCommandLineParser::getInt(const char *name, int *value)
{
    bool found = false;
    for (int i = 0; (i < m_argc && name != 0) != 0; i++) {
        const char *arg = m_argv[i];
        if (strncmp(name, arg, strlen(name)) == 0) {
            const char *text = arg + strlen(name);
            if (*text != 0) {
                sscanf(text, "%d", value);
                found = true;
                break;
            }
            if (i + 1 < m_argc && *m_argv[i + 1] != '-') {
                sscanf(m_argv[i + 1], "%d", value);
                found = true;
                break;
            }
        }
    }
    return found;
}

bool CPCommandLineParser::getString(const char *name, char *value, unsigned size)
{
    bool found = false;
    if (value != 0) {
        memset(value, 0, size);
        for (int i = 0; (i < m_argc && name != 0) != 0; i++) {
            const char *arg = m_argv[i];
            if (strncmp(name, arg, strlen(name)) == 0) {
                const char *text = arg + strlen(name);
                if (*text != 0) {
                    if (strlen(text) < size) {
                        sprintf(value, "%s", text);
                        found = true;
                    } else {
                        found = false;
                    }
                    break;
                }
                if (i + 1 < m_argc && *m_argv[i + 1] != '-') {
                    if (strlen(m_argv[i + 1]) < size) {
                        sprintf(value, "%s", m_argv[i + 1]);
                        found = true;
                    } else {
                        found = false;
                    }
                    break;
                }
            }
        }
    }
    return found;
}

bool CPCommandLineParser::hasOption(const char *name)
{
    bool found = false;
    for (int i = 0; i < m_argc; i++) {
        if (strcmp(name, m_argv[i]) == 0) {
            found = true;
            break;
        }
    }
    return found;
}
