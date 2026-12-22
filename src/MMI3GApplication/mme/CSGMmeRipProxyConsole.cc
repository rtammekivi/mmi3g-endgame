/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 _ZN12CRipMetadataC1Ev=0x083e0748 _ZN16CRipMetadataListC1Ev=0x083e0760 _ZN16CRipMetadataListD1Ev=0x083e0958 */
#include "CGMmeRipMetadata.h"

struct CConsoleCommand;
struct CConsoleArg;

extern CConsoleCommand destinationByIdCommand __asm__("d_09cda6dc");
extern CConsoleArg destinationByIdFolder __asm__("d_09cda6cc");
extern CConsoleArg destinationByIdMode __asm__("d_09cda6bc");
extern CConsoleCommand destinationByNameCommand __asm__("d_09cda6a0");
extern CConsoleArg destinationByNameMedium __asm__("d_09cda690");
extern CConsoleArg destinationByNameFolder __asm__("d_09cda680");
extern CConsoleArg destinationByNameMode __asm__("d_09cda670");
extern CConsoleCommand ripSingleFileCommand __asm__("d_09cda654");
extern CConsoleArg ripSingleFileSource __asm__("d_09cda644");
extern CConsoleArg ripSingleFileName __asm__("d_09cda634");
extern CConsoleArg ripSingleFileStartMode __asm__("d_09cda624");
extern CConsoleCommand moveFileCommand __asm__("d_09cda520");
extern CConsoleArg moveFileId __asm__("d_09cda510");
extern CConsoleArg moveFilePath __asm__("d_09cda500");
extern CConsoleCommand deleteFolderCommand __asm__("d_09cda47c");
extern CConsoleArg deleteFolderId __asm__("d_09cda46c");
extern CConsoleArg deleteFolderRecursive __asm__("d_09cda45c");
extern CConsoleArg deleteFolderDeleteMode __asm__("d_09cda44c");
extern CConsoleArg deleteFolderSyncMode __asm__("d_09cda43c");
extern CConsoleCommand setMetadataCommand __asm__("d_09cda3b8");
extern CConsoleArg setMetadataFile __asm__("d_09cda3a8");
extern CConsoleArg setMetadataTitle __asm__("d_09cda398");
extern CConsoleArg setMetadataArtist __asm__("d_09cda388");
extern CConsoleArg setMetadataTrack __asm__("d_09cda378");
extern CConsoleCommand abortTestCommand __asm__("d_09cda314");
extern CConsoleArg abortTestMedium __asm__("d_09cda304");
extern CConsoleArg abortTestSleep __asm__("d_09cda2f4");
extern CConsoleArg abortTestFile __asm__("d_09cda2e4");
extern CConsoleArg abortTestStatement __asm__("d_09cda2d4");

extern const CHBString deviceName __asm__("d_09cda2d0");
extern const char sTestFolder[] __asm__("s_094fcb34");
extern const char sNoStatement[] __asm__("d_094fcb90");
extern const char sSelectFiles[] __asm__("s_094fcb94");
extern const char sComposer[] __asm__("s_094fcca0");
extern const char sComment[] __asm__("s_094fccac");

void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, unsigned *out) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");
void sleepMilliseconds(int milliseconds) __asm__("FUN_08080784");

enum { METADATA_TITLE = 0, METADATA_ARTIST = 1, METADATA_COMPOSER = 2, METADATA_COMMENT = 5, METADATA_DATE = 6, METADATA_TRACK = 7 };

class CSGMmeRipProxy {
public:
    void setDestinationById(const long long &folder, const int &mode) __asm__("FUN_0845bf28");
    void setDestinationByName(const long long &medium, const CHBString &folder, const int &mode) __asm__("FUN_0845bec4");
    void ripSingleFile(const long long &file, const CHBString &name, const int &startMode) __asm__("FUN_0845bfa8");
    void ripMultipleFiles(const CHBString &statement, const int &startMode) __asm__("FUN_0845c00c");
    void abortRipFile(const long long &file) __asm__("FUN_0845c060");
    void abortRipAllFiles() __asm__("FUN_0845c09c");
    void abortRipMultipleFiles(const CHBString &statement) __asm__("FUN_0845c0c4");
    void moveFile(const long long &file, const CHBString &destination) __asm__("FUN_0845c1ac");
    void deleteFolder(const long long &folder, int recursive, const int &deleteMode, const int &syncMode)
        __asm__("FUN_0845c28c");
    void setMetadata(const long long &file, const CRipMetadataList &metadata) __asm__("FUN_0845ca3c");
};

CSGMmeRipProxy *lookupRipProxy(const char *name) __asm__("FUN_0845bd9c");
void releaseRipProxy(CSGMmeRipProxy *proxy) __asm__("FUN_0845bdc8");

int setDestinationByIdConsole() __asm__("FUN_083dff88");
int setDestinationByNameConsole() __asm__("FUN_083e0014");
int ripSingleFileConsole() __asm__("FUN_083e00e8");
int moveFileConsole() __asm__("FUN_083e03f8");
int deleteFolderConsole() __asm__("FUN_083e058c");
int ripMultipleWithAbortConsole() __asm__("FUN_083e0824");
int setMetadataConsole() __asm__("FUN_083e0d3c");

int setDestinationByIdConsole()
{
    int folder = 0;
    getArgInt(&destinationByIdCommand, &destinationByIdFolder, &folder);
    unsigned mode = 0;
    getArgInt(&destinationByIdCommand, &destinationByIdMode, &mode);
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        proxy->setDestinationById(folder, mode);
        releaseRipProxy(proxy);
    }
    return 0;
}

int setDestinationByNameConsole()
{
    int medium = 0;
    getArgInt(&destinationByNameCommand, &destinationByNameMedium, &medium);
    if (!medium)
        medium = 1;
    CHBString folder;
    getArgString(&destinationByNameCommand, &destinationByNameFolder, &folder);
    if (!folder.length())
        folder = sTestFolder;
    unsigned mode = 0;
    getArgInt(&destinationByNameCommand, &destinationByNameMode, &mode);
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        proxy->setDestinationByName(medium, folder, mode);
        releaseRipProxy(proxy);
    }
    return 0;
}

int ripSingleFileConsole()
{
    int file = 0;
    CHBString name;
    unsigned startMode = 0;
    getArgInt(&ripSingleFileCommand, &ripSingleFileSource, &file);
    getArgString(&ripSingleFileCommand, &ripSingleFileName, &name);
    getArgInt(&ripSingleFileCommand, &ripSingleFileStartMode, &startMode);
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        proxy->ripSingleFile(file, name, startMode);
        releaseRipProxy(proxy);
    }
    return 0;
}

int moveFileConsole()
{
    CHBString destination;
    int file = 0;
    getArgInt(&moveFileCommand, &moveFileId, &file);
    getArgString(&moveFileCommand, &moveFilePath, &destination);
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        proxy->moveFile(file, destination);
        releaseRipProxy(proxy);
    }
    return 0;
}

int deleteFolderConsole()
{
    int isRecursive = 0;
    int folder = 0;
    getArgInt(&deleteFolderCommand, &deleteFolderId, &folder);
    int recursive = 0;
    getArgInt(&deleteFolderCommand, &deleteFolderRecursive, &recursive);
    int deleteMode = 0;
    getArgInt(&deleteFolderCommand, &deleteFolderDeleteMode, &deleteMode);
    unsigned syncMode;
    getArgInt(&deleteFolderCommand, &deleteFolderSyncMode, &syncMode);
    int mode = 0;
    isRecursive = recursive == 1;
    if (isRecursive)
        mode = deleteMode;
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        proxy->deleteFolder(folder, isRecursive, mode, syncMode);
        releaseRipProxy(proxy);
    }
    return 0;
}

int ripMultipleWithAbortConsole()
{
    int medium = 2;
    getArgInt(&abortTestCommand, &abortTestMedium, &medium);
    int milliseconds = 100;
    getArgInt(&abortTestCommand, &abortTestSleep, &milliseconds);
    int file = 0;
    getArgInt(&abortTestCommand, &abortTestFile, &file);
    CHBString statement(sNoStatement);
    getArgString(&abortTestCommand, &abortTestStatement, &statement);
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        CHBString files;
        files.format(sSelectFiles, medium);
        proxy->ripMultipleFiles(files, 0);
        sleepMilliseconds(milliseconds);
        if (!file && !statement.length())
            proxy->abortRipAllFiles();
        else if (file)
            proxy->abortRipFile(file);
        else
            proxy->abortRipMultipleFiles(statement);
        releaseRipProxy(proxy);
    }
    return 0;
}

int setMetadataConsole()
{
    int file = 0;
    getArgInt(&setMetadataCommand, &setMetadataFile, &file);
    CHBString title;
    getArgString(&setMetadataCommand, &setMetadataTitle, &title);
    CHBString artist;
    getArgString(&setMetadataCommand, &setMetadataArtist, &artist);
    int track;
    getArgInt(&setMetadataCommand, &setMetadataTrack, &track);
    CRipMetadataList metadata;
    CRipMetadata entry;
    entry.m_type = METADATA_TITLE;
    entry.m_text = title;
    metadata.append(entry);
    entry.m_type = METADATA_ARTIST;
    entry.m_text = artist;
    metadata.append(entry);
    entry.m_type = METADATA_COMPOSER;
    entry.m_text = CHBString(sComposer) + artist;
    metadata.append(entry);
    entry.m_type = METADATA_DATE;
    entry.m_date.m_year = 1970;
    entry.m_date.m_month = 13;
    entry.m_date.m_day = 33;
    metadata.append(entry);
    entry.m_type = METADATA_COMMENT;
    entry.m_text = sComment;
    metadata.append(entry);
    entry.m_type = METADATA_TRACK;
    entry.m_number = track;
    metadata.append(entry);
    CSGMmeRipProxy *proxy = lookupRipProxy(deviceName.c_str());
    if (proxy) {
        proxy->setMetadata(file, metadata);
        releaseRipProxy(proxy);
    }
    return 0;
}
