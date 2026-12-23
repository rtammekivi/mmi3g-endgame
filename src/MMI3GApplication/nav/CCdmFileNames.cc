/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "CCdmDatabaseFiles.h"

struct SCdmConfig {
    int m_0[7];
    const char *m_iniFile;
};

extern int isImageSupported __asm__("d_09d1d7c4");
extern const SCdmConfig *const cdmConfig __asm__("d_09874968");

void CCdmDatabaseFiles::setIniFile(const char *iniFile)
{
    if (iniFile)
        m_iniFile = iniFile;
    else if (isImageSupported)
        m_iniFile = cdmConfig->m_iniFile;
    else
        m_iniFile = 0;
}

const char *CCdmDatabaseFiles::getName(long index)
{
    if (__builtin_expect(!m_count || index < 0, 0) || m_count <= index)
        return 0;
    return m_files[index].m_name;
}

int CCdmDatabaseFiles::getSize(long index)
{
    if (__builtin_expect(!m_count || index < 0, 0) || m_count <= index)
        return -1;
    return m_files[index].m_size;
}
