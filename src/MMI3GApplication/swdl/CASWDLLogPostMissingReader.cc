/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 */
#include "CASWDLLogPostMissingReader.h"
#include "CSWFile.h"

bool compareText(const CSWString &left, const CSWString &right, int mode) __asm__("FUN_086e36d8");

extern const char s_empty[] __asm__("d_095be4c4");
extern const char s_error[] __asm__("s_095be4c8");
extern const char s_space[] __asm__("s_095be4dc");

void CASWDLLogPostMissingReader::read(const CSWString &path)
{
    if (compareText(path, m_path, 1)) {
        m_text = CSWString(s_empty);
        CSWFileReader reader;
        unsigned char version = 0;
        CSWString release;
        if (!reader.open(path, 0, true) || !reader.read(version) || !reader.read(release) || !reader.read(m_user)
            || !reader.close())
            m_text = CSWString(s_error) + path;
        else
            m_text = release + CSWString(s_space) + m_user;
    }
}
