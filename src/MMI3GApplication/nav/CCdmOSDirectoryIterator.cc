/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: closedir=0x0804cee0 opendir=0x0804ba88 readdir=0x08049f4c strcat=0x0804a8ec strcmp=0x0804bcd4 strcpy=0x08048cd0 strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CCdmOSDirectoryIterator.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

struct dirent {
    char m_header[20];
    char d_name[1];
};

extern "C" DIR *opendir(const char *path);
extern "C" dirent *readdir(DIR *directory);
extern "C" int closedir(DIR *directory);

extern const char canTOpenDirectoryText[] __asm__("s_0987dde0");
extern const char noFilesInDirectoryFoundText[] __asm__("s_0987ddfc");
extern const char wrongStatusForCCdmOSDirectoryIteratorGetText[] __asm__("s_0987de20");
extern const char directoryIsNotOpenText[] __asm__("s_0987de60");
extern const char noMoreFilesInDirectoryText[] __asm__("s_0987de7c");

const char *CCdmOSDirectoryIterator::getFirstFileName()
{
    m_directory = opendir(m_path);
    if (!m_directory) {
        CDM_TRACE(cdmInfo, canTOpenDirectoryText, m_path);
        m_state = STATE_END;
    } else {
        m_entry = readdir(m_directory);
        if (!m_entry) {
            CDM_TRACE(cdmInfo, noFilesInDirectoryFoundText, m_path);
            closedir(m_directory);
            m_state = STATE_END;
        } else {
            strcpy(m_fileName, m_path);
            strcat(m_fileName, m_entry->d_name);
            m_state = STATE_FIRST;
        }
    }
    return m_fileName;
}

const char *CCdmOSDirectoryIterator::getNextFileName()
{
    if (m_state != STATE_FIRST && m_state != STATE_NEXT) {
        CDM_TRACE(cdmInfo, wrongStatusForCCdmOSDirectoryIteratorGetText);
        m_fileName[0] = 0;
        return m_fileName;
    }
    if (!m_directory) {
        CDM_TRACE(cdmInfo, directoryIsNotOpenText, m_path);
        m_state = STATE_END;
    } else {
        m_entry = readdir(m_directory);
        if (!m_entry) {
            CDM_TRACE(cdmInfo, noMoreFilesInDirectoryText, m_path);
            closedir(m_directory);
            m_state = STATE_END;
            m_fileName[0] = 0;
        } else {
            strcpy(m_fileName, m_path);
            strcat(m_fileName, m_entry->d_name);
            m_state = STATE_NEXT;
        }
    }
    return m_fileName;
}
