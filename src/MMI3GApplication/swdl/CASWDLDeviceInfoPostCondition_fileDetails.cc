/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoCondition.h"


void CASWDLDeviceInfoPostCondition::requestGetFileDetails(const unsigned short &file)
{
    int result = 0;
    unsigned installed = 0;
    unsigned available = 0;
    unsigned target = 0;
    int updated = 0;
    int languageError = 0;
    CHBString fileName;
    CHBString path;
    m_file->selectDetails(file == 0);
    m_file->fileDetails(result, installed, available, target, updated, languageError, fileName, path);
    m_info->m_stub.responseGetFileDetails(result, installed, available, target, updated, languageError, fileName, path);
}
