/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strcpy=0x08048cd0 strlen=0x0804cc08 */
enum { MaxPrefixLength = 7, MaxCommands = 100, CommandError = -1 };
enum { CommandUnknown, CommandPrefix, CommandExact };

typedef int (*CommandHandler)(const char *line);

typedef struct {
    char m_prefix[8];
    CommandHandler m_handler;
} SCommand;

extern int g_errorLog __asm__("d_09a5b6a4");
extern int g_commandLog __asm__("d_09a5b684");
extern short g_commandCount __asm__("d_09a5b6da");
extern SCommand g_commands[] __asm__("d_09d12c9c");
extern const char g_noPrefix[] __asm__("s_09875668");
extern const char g_prefixTooLong[] __asm__("s_098756f4");
extern const char g_noFreeEntries[] __asm__("s_09875788");
extern const char g_changeHandler[] __asm__("s_0987581c");
extern const char g_unknownCommand[] __asm__("s_098758b4");
extern const char g_removedCommand[] __asm__("s_098758cc");

#define REPORT_ERROR(format, ...) \
    do { \
        printDebprotLine(&g_errorLog, format, CommandError, __VA_ARGS__); \
    } while (0)

char *strcpy(char *target, const char *source);
unsigned strlen(const char *text);
void printDebprotLine(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
int comparePrefix(const char *left, const char *right, int length) __asm__("FUN_08e85630");
int compareNames(const char *left, const char *right) __asm__("FUN_08e85694");
int lockCommands() __asm__("FUN_08e88dc8");
int unlockCommands() __asm__("FUN_08e88de0");

int findCommand(const char *line, SCommand **command) __asm__("FUN_08e851e0");
void setCommandHandler(const char *prefix, CommandHandler handler) __asm__("FUN_08e85280");
CommandHandler getCommandHandler(const char *line) __asm__("FUN_08e853b4");

int findCommand(const char *line, SCommand **command)
{
    int longest;
    short i;
    *command = 0;
    longest = 0;
    for (i = 0; i < g_commandCount; i++) {
        SCommand *entry = &g_commands[i];
        short length;
        if (compareNames(entry->m_prefix, line) == 0) {
            *command = entry;
            return CommandExact;
        }
        length = strlen(entry->m_prefix);
        if (length > longest && comparePrefix(entry->m_prefix, line, length) == 0) {
            *command = entry;
            longest = length;
        }
    }
    if (*command)
        return CommandPrefix;
    return CommandUnknown;
}

void setCommandHandler(const char *prefix, CommandHandler handler)
{
    if (!prefix || !*prefix) {
        REPORT_ERROR(g_noPrefix, 165, prefix);
    } else if (strlen(prefix) > MaxPrefixLength) {
        REPORT_ERROR(g_prefixTooLong, 170, prefix);
    } else {
        SCommand *command;
        if (findCommand(prefix, &command) != CommandExact) {
            lockCommands();
            if (g_commandCount >= MaxCommands) {
                command = 0;
            } else {
                command = &g_commands[g_commandCount];
                strcpy(command->m_prefix, prefix);
                command->m_handler = 0;
                g_commandCount++;
            }
            unlockCommands();
        }
        if (!command) {
            REPORT_ERROR(g_noFreeEntries, 198, prefix);
        } else {
            if (handler && command->m_handler && handler != command->m_handler)
                REPORT_ERROR(g_changeHandler, 204, prefix, command->m_handler, handler);
            lockCommands();
            command->m_handler = handler;
            unlockCommands();
        }
    }
}

CommandHandler getCommandHandler(const char *line)
{
    CommandHandler handler = 0;
    SCommand *command;
    lockCommands();
    if (line) {
        if (findCommand(line, &command) == CommandUnknown) {
            printDebprotLine(&g_commandLog, g_unknownCommand, line);
        } else {
            handler = command->m_handler;
            if (!handler)
                printDebprotLine(&g_commandLog, g_removedCommand, line, command->m_prefix);
        }
    }
    unlockCommands();
    return handler;
}
