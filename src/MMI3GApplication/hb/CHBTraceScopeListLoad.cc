/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 memset=0x0804b7cc strncpy=0x0804b1ac strtok=0x0804b3dc sscanf=0x0804b4d8 feof=0x08049be8 fclose=0x0804b98c */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTraceScopeManager.h"

struct FILE;

extern "C" {
void *memset(void *to, int value, unsigned size);
char *strncpy(char *to, const char *from, unsigned size);
char *strtok(char *text, const char *separators);
int sscanf(const char *text, const char *format, ...);
int feof(FILE *file);
int fclose(FILE *file);
}

FILE *hbOpenTracePersistence(const char *path) __asm__("FUN_08094fc4");
int hbReadLine(char *line, int size, FILE *file) __asm__("FUN_08094eb4");
void hbFinishReadLine() __asm__("FUN_08094e78");

extern const CHBTraceInfo s_tracePersistence __asm__("d_09a6b8e0");
extern const char textLineFormat[] __asm__("s_093d7d70");
extern const char textNewline[] __asm__("s_093d7d88");
extern const char textInvalidLine[] __asm__("s_093d7d8c");
extern const char textNoMatch[] __asm__("s_093d7dc0");

enum { NAME_SIZE = 400, FORMAT_SIZE = 18, LINE_SIZE = 4096 };

int CHBTraceScopeList::load(const char *path)
{
    int isLoaded = 0;
    m_enabled = 0;
    CHBTrace trace(&s_tracePersistence);
    FILE *file = hbOpenTracePersistence(path);
    if (file) {
        int lineNumber = 1;
        char name[NAME_SIZE];
        char format[FORMAT_SIZE];
        char line[LINE_SIZE];
        memset(name, 0, sizeof name);
        memset(format, 0, sizeof format);
        memset(line, 0, sizeof line);
        strncpy(format, CHBFormatString(textLineFormat, NAME_SIZE).c_str(), sizeof format);
        while (hbReadLine(line, sizeof line - 1, file) > 0) {
            for (char *token = strtok(line, textNewline); token; token = strtok(0, textNewline), lineNumber++) {
                if (*token == '#')
                    continue;
                int text = 0;
                int binary = 0;
                int mode = 0;
                int found;
                switch (sscanf(token, format, name, &text, &binary, &mode)) {
                case 3:
                    found = setLevels(name, text, binary);
                    break;
                case 4:
                case 5:
                    found = setLevels(name, text, binary, mode);
                    break;
                default:
                    trace.error(textInvalidLine, path, lineNumber, token);
                    continue;
                }
                if (!found)
                    trace.warning(textNoMatch, path, lineNumber, name);
            }
        }
        hbFinishReadLine();
        isLoaded = feof(file) != 0;
        fclose(file);
    }
    m_enabled = isLoaded ^ 1;
    return isLoaded;
}
