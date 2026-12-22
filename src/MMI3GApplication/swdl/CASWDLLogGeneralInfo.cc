/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN10CSWKeyListC1Eii=0x0860f3d4 _ZN10CSWKeyListD1Ev=0x0860c7a4 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN10CSWKeyListC1ERKS_=0x08698340 _ZN13CSWMetaDigestC1Ev=0x086a0550 _ZN13CSWMetaDigestD1Ev=0x086a0708 */
#include "CASWDLLogGeneralInfo.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"

class CASWDLLogPostConditionReader {
public:
    virtual ~CASWDLLogPostConditionReader();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void read(const CSWString &directory);
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual CSWString trainName();
};

class CSWMetaDigest {
public:
    CSWMetaDigest();
    ~CSWMetaDigest();
    bool compute(char *digest, const CHBString &file) __asm__("FUN_086a0ecc");

private:
    int m_0[7];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void appendGeneralInfoFile(CSWString &path) __asm__("FUN_08686554");
CASWDLLogPostConditionReader *createPostConditionReader(const CSWString &path) __asm__("FUN_0868d1f0");

extern const char s_skipCrc[] __asm__("s_095be430");
extern const char s_directory[] __asm__("d_095be498");
extern const char s_file[] __asm__("s_095be474");

void CASWDLLogGeneralInfoWriter::write()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileWriter writer;
    bool success = !container->updateError();
    int crc = container->metaInfoCrc();
    CSWIniFile *ini = container->iniFile();
    if (ini->isSet(CSWString(s_skipCrc)))
        crc = 0x73537353;
    int automatic = container->isUserDefined();
    automatic ^= 1;
    CSWKeyList digest(1, 1);
    CSWMetaDigest metaDigest;
    CHBString file;
    unsigned i;
    if (!metaDigest.compute(digest.data(), file)) {
        digest.clear();
        for (i = 0; i < 128; i++)
            digest.append(0);
    }
    CSWKeyList signature = container->signature();
    if (signature.count() != 128) {
        signature.clear();
        for (i = 0; i < 128; i++)
            signature.append(0);
    }
    if (!writer.open(container->blockInfoFile(), 0) || !writer.write((unsigned char)1) || !writer.write((unsigned char)success)
        || !writer.write(container->release()) || !writer.write((unsigned char)container->sourceDevice())
        || !writer.write(container->user()) || !writer.write(crc) || !writer.write((unsigned char)automatic)
        || !writer.write(digest) || !writer.write(signature)) {
    }
}

bool CASWDLLogGeneralInfoData::readTrainName()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CASWDLLogPostConditionReader *reader = createPostConditionReader(container->postFile(CSWString(s_directory)));
    if (!reader) {
        hbAssertFailed(226, s_file);
        return false;
    }
    reader->read(CSWString(s_directory));
    m_trainName = reader->trainName();
    delete reader;
    return true;
}

bool CASWDLLogGeneralInfoData::read()
{
    bool success = true;
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileReader reader;
    CSWString path = container->infoFile();
    appendGeneralInfoFile(path);
    if (reader.open(path, 0, true)) {
        unsigned char version;
        if (reader.read(version)) {
            if (version != 1)
                hbAssertFailed(87, s_file);
            if (!readUpdateError(reader) || !readRelease(reader) || !readSourceDevice(reader) || !readUser(reader)
                || !readCrc(reader) || !readUserDefined(reader) || !readDigest(reader) || !readSignature(reader)
                || !reader.close() || !readTrainName())
                return false;
        } else {
            success = false;
        }
    } else {
        success = false;
    }
    return success;
}
