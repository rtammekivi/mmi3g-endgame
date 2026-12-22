/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct ScoutErrorText {
    int m_code;
    const char *m_text;
};

extern const ScoutErrorText scoutErrorTexts[] __asm__("d_09426bdc");
extern const char s_unknownError[] __asm__("s_09426bb4");

const char *getScoutErrorText(int code) __asm__("FUN_0823908c");

const char *getScoutErrorText(int code)
{
    const ScoutErrorText *entry = scoutErrorTexts;
    while (entry->m_code != 9999) {
        if (entry->m_code == code)
            return entry->m_text;
        entry++;
    }
    return s_unknownError;
}
