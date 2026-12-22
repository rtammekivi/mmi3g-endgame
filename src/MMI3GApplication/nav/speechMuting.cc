/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SSpeechData {
    int m_0[66];
    int m_kind;
    int m_268[8];
    int m_flags;
};

int markMuted(SSpeechData *data) __asm__("FUN_082ac988");

int markMuted(SSpeechData *data)
{
    data->m_flags |= 0x400000;
    return data->m_kind == 5 || data->m_kind == 6 || data->m_kind == 2;
}
