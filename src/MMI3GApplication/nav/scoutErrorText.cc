/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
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
