/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN28CASWDLLogGeneralInfoReaderV0C1Ev=0x08698bb8 _ZN29CASWDLLogPreConditionReaderV0C1Ev=0x0868f8b8 _ZN29CASWDLLogPreConditionReaderV1C1Ev=0x0868ddb4 _ZN30CASWDLLogPostConditionReaderV0C1Ev=0x08695df4 _ZN30CASWDLLogPostConditionReaderV1C1Ev=0x0869301c */
#include "CASWDLLogReaders.h"
#include "CSWFile.h"
#include "CSWString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void appendGeneralInfoFile(CSWString &path) __asm__("FUN_08686554");
CASWDLLogGeneralInfoReader *createGeneralInfoReader(const CSWString &directory) __asm__("FUN_0868d044");
CASWDLLogPreConditionReader *createPreConditionReader(const CSWString &path) __asm__("FUN_0868d124");
CASWDLLogPostConditionReader *createPostConditionReader(const CSWString &path) __asm__("FUN_0868d1f0");

extern const char s_file[] __asm__("s_095bdfb4");

CASWDLLogGeneralInfoReader *createGeneralInfoReader(const CSWString &directory)
{
    CSWFileReader reader;
    CSWString path(directory);
    appendGeneralInfoFile(path);
    if (!reader.open(path, 0, true))
        return 0;
    unsigned char version;
    if (!reader.read(version))
        return 0;
    if (version == 1)
        return new CASWDLLogGeneralInfoReaderV0;
    reader.close();
    return 0;
}

CASWDLLogPreConditionReader *createPreConditionReader(const CSWString &path)
{
    CSWFileReader reader;
    if (!reader.open(path, 0, true))
        return 0;
    unsigned char version;
    if (!reader.read(version))
        return 0;
    if (version == 1)
        return new CASWDLLogPreConditionReaderV0;
    if (version == 2)
        return new CASWDLLogPreConditionReaderV1;

    reader.close();
    return 0;
}

CASWDLLogPostConditionReader *createPostConditionReader(const CSWString &path)
{
    CSWFileReader reader;
    if (!reader.open(path, 0, true))
        return 0;
    unsigned char version;
    if (!reader.read(version))
        return 0;
    if (version == 1)
        return new CASWDLLogPostConditionReaderV0;
    if (version == 2)
        return new CASWDLLogPostConditionReaderV1;

    hbAssertFailed(229, s_file);
    reader.close();
    return 0;
}
