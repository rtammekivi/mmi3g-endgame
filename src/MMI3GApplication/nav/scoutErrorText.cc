/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strncpy=0x0804b1ac strncat=0x0804b52c */
extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" char *strncat(char *to, const char *from, unsigned int size);

struct CScoutErrorText {
    int m_error;
    const char *m_text;
};

extern const CScoutErrorText scoutErrorTexts[] __asm__("d_09426bdc");
extern const char s_unknownError[] __asm__("s_09426bb4");

const char *getScoutErrorText(int error) __asm__("FUN_0823908c");
const char *getScoutErrorText(int error)
{
    for (const CScoutErrorText *entry = scoutErrorTexts; entry->m_error != 9999; entry++) {
        if (entry->m_error == error)
            return entry->m_text;
    }
    return s_unknownError;
}

extern int scoutError __asm__("d_09c4528c");
extern int scoutSystemError __asm__("d_09c45288");
extern char scoutName[] __asm__("d_09c45290");
extern unsigned short scoutOptions __asm__("d_09c43e6a");
extern unsigned char scoutShowsWays __asm__("d_09c43e7b");
extern char scoutShowsTree __asm__("d_09c43e7d");
extern char scoutShowsLinks __asm__("d_09c43e7a");
extern char scoutShowsTarget __asm__("d_09c43e79");
extern char scoutShowsStart __asm__("d_09c43e78");
extern char scoutShowsNodes __asm__("d_09c43e7e");
extern char scoutShowsTimes __asm__("d_09c43e77");
extern const char s_errorNumber[] __asm__("s_09426bc4");
extern const char s_separator[] __asm__("s_09426bd8");

int formatScout(char *text, const char *format, ...) __asm__("FUN_08e85900");
void updateScoutName() __asm__("FUN_082390c8");

void updateScoutName()
{
    const CScoutErrorText *entry;
    formatScout(scoutName, s_errorNumber, scoutError);
    for (entry = scoutErrorTexts; entry->m_error != 9999; entry++) {
        if (entry->m_error == scoutError) {
            strncpy(scoutName, entry->m_text, 40);
            break;
        }
    }
    if (scoutError == 54) {
        for (entry = scoutErrorTexts; entry->m_error != 9999; entry++) {
            if (entry->m_error == scoutSystemError) {
                strncat(scoutName, s_separator, 27);
                strncat(scoutName, entry->m_text, 26);
                break;
            }
        }
    }
    scoutOptions = scoutShowsWays << 12;
    if (scoutShowsTree)
        scoutOptions += 1;
    if (scoutShowsLinks)
        scoutOptions += 128;
    if (scoutShowsTarget)
        scoutOptions += 64;
    if (scoutShowsStart)
        scoutOptions += 32;
    if (scoutShowsNodes)
        scoutOptions += 8;
    if (scoutShowsTimes)
        scoutOptions += 4;
}
