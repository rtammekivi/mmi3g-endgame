/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
extern const char s_mainModule[] __asm__("s_0992a8c0");
extern const char s_buildType[] __asm__("s_0992a8d8");
extern const char s_navLabel[] __asm__("s_0992a8e8");
extern const char s_cdLabel[] __asm__("s_0992a8fc");
extern const char s_cdTitle[] __asm__("s_0992a920");
extern const char s_currentCd[] __asm__("s_0992a938");
extern const char s_database[] __asm__("s_0992a94c");
extern const char s_noDatabase[] __asm__("s_0992a978");
extern const char s_gpsVersion[] __asm__("s_0992a998");
extern const char s_mainVersion[] __asm__("s_0992a9ac");
extern const char s_text[] __asm__("s_0992a9c0");
extern const char s_line[] __asm__("s_0992a9c4");
extern const char s_debuggerStarted[] __asm__("s_0992a9c8");
extern const char s_commandGroup[] __asm__("s_0992a9e0");
extern const char s_prompt[] __asm__("s_0992a9e4");
extern const char s_quit[] __asm__("s_0992a9f8");
extern const char s_help[] __asm__("s_0992aa00");
extern const char s_funnyKeys[] __asm__("s_0992aa08");
extern const char s_versions[] __asm__("s_0992aa28");
extern const char s_execute[] __asm__("s_0992aa48");
extern const char s_returnCode[] __asm__("s_0992aa5c");
extern const char s_invalidKey[] __asm__("s_0992aa74");

struct SNavDatabaseInfo {
    char m_version[16];
    char m_id[16];
    char m_name[84];
};

void debugPrint(const char *format, ...) __asm__("FUN_08e830f0");
const char *mainVersion() __asm__("FUN_08f4bd18");
const char *mainDate() __asm__("FUN_08f4bd40");
const char *buildType() __asm__("FUN_08f4bd2c");
void traceModuleVersions() __asm__("FUN_08f4ba70");
const char *navSoftwareLabel() __asm__("FUN_08e99ea8");
const char *externalCdLabel() __asm__("FUN_08e99e7c");
const char *internalCdLabel() __asm__("FUN_08e99dcc");
int getNavCdTitle(int isNavCd, char *text, int size) __asm__("FUN_08e99644");
int getDatabaseInfo(SNavDatabaseInfo *info) __asm__("FUN_08ec0e5c");
int gpsVersion() __asm__("FUN_08eca0f8");
void traceVersionInfo(const char *title) __asm__("FUN_08e8510c");
const char *versionText(int index, int *size) __asm__("FUN_093880ac");
void registerCommands(const char *group, const char *(*handler)(const char *command, int context))
    __asm__("FUN_08e85280");
short readKey(int isWaiting) __asm__("FUN_093883dc");
char *readLine(char *line, int size) __asm__("FUN_09388340");
int executeCommand(const char *command) __asm__("FUN_093887b0");

const char *handleNavCommand(const char *command, int context) __asm__("FUN_08f4c6e4");
void printNavVersions() __asm__("FUN_08f4bdf8");
void runNavDebugger() __asm__("FUN_08f4bfa4");

void printNavVersions()
{
    SNavDatabaseInfo database;
    char title[64];
    char line[80];
    int size;
    const char *version = mainVersion();
    debugPrint(s_mainModule, version, mainDate());
    debugPrint(s_buildType, buildType());
    traceModuleVersions();
    debugPrint(s_navLabel, navSoftwareLabel());
    const char *label = externalCdLabel();
    debugPrint(s_cdLabel, label, internalCdLabel());
    getNavCdTitle(1, title, sizeof title);
    debugPrint(s_cdTitle, title);
    getNavCdTitle(0, title, sizeof title);
    debugPrint(s_currentCd, title);
    if (getDatabaseInfo(&database))
        debugPrint(s_database, database.m_name, database.m_version, database.m_id);
    else
        debugPrint(s_noDatabase);
    debugPrint(s_gpsVersion, gpsVersion());
    traceVersionInfo(s_mainVersion);
    for (int i = 0;; i++) {
        char *to = line;
        const char *text = versionText(i, &size);
        if (!text)
            break;
        while (size && *text && *text != '\n') {
            *to++ = *text++;
            size--;
            if (to >= line + sizeof line - 1) {
                line[sizeof line - 1] = 0;
                debugPrint(s_text, line);
                to = line;
            }
        }
        *to = 0;
        debugPrint(s_line, line);
    }
}

void runNavDebugger()
{
    char command[160];
    debugPrint(s_debuggerStarted);
    registerCommands(s_commandGroup, handleNavCommand);
    printNavVersions();
    for (;;) {
        debugPrint(s_prompt);
        short key = readKey(1);
        switch (key) {
        case 'Q':
            debugPrint(s_quit);
            return;
        case '?':
        case 'H':
        case 'h':
            debugPrint(s_help);
            debugPrint(s_funnyKeys);
            debugPrint(s_versions);
            printNavVersions();
            break;
        case 'x':
            debugPrint(s_execute);
            readLine(command, sizeof command);
            debugPrint(s_returnCode, executeCommand(command));
            break;
        default:
            if (key > ' ' && key < 128)
                debugPrint(s_invalidKey, key, key);
            break;
        }
    }
}
