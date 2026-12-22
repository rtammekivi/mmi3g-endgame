/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 d_09a31390=0x09a31390 */
#include "CHBString.h"

struct CConsoleCommand;
struct CConsoleArg;

extern CConsoleCommand syncMediaStoreCommand __asm__("d_09cdaa18");
extern CConsoleArg syncMediaStoreMedium __asm__("d_09cdaa08");
extern CConsoleArg syncMediaStoreOptions __asm__("d_09cda9f8");
extern CConsoleArg syncMediaStoreFolder __asm__("d_09cda9e8");
extern CConsoleCommand createPlayListCommand __asm__("d_09cda948");
extern CConsoleArg createPlayListName __asm__("d_09cda938");
extern CConsoleArg createPlayListMedium __asm__("d_09cda928");
extern CConsoleCommand setPlayListStatementCommand __asm__("d_09cda90c");
extern CConsoleArg setPlayListStatementId __asm__("d_09cda8fc");
extern CConsoleArg setPlayListStatementText __asm__("d_09cda8ec");
extern CConsoleCommand deletePlayListCommand __asm__("d_09cda8d0");
extern CConsoleArg deletePlayListId __asm__("d_09cda8c0");
extern CConsoleCommand syncDirectedCommand __asm__("d_09cda8a4");
extern CConsoleArg syncDirectedMedium __asm__("d_09cda894");
extern CConsoleArg syncDirectedPath __asm__("d_09cda884");
extern CConsoleArg syncDirectedOptions __asm__("d_09cda874");
extern CConsoleCommand syncFileCommand __asm__("d_09cda7e4");
extern CConsoleArg syncFileOldId __asm__("d_09cda7d4");
extern CConsoleArg syncFileNewMedium __asm__("d_09cda7c4");
extern CConsoleArg syncFileNewName __asm__("d_09cda7b4");

extern const CHBString deviceName __asm__("d_09cda7b0");
extern const char consoleOwner[] __asm__("d_09cdaa60");

void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, unsigned *out) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");

class CSGMmeProxy {
public:
    void syncMediaStore(const long long &medium, unsigned options, const long long &folder) __asm__("FUN_08465c48");
    int createUserPlayList(const void *owner, const CHBString &name, const long long &medium) __asm__("FUN_08465d18");
    void setUserPlayListSelectStatement(const long long &playList, const CHBString &statement) __asm__("FUN_08465d94");
    void deleteUserPlayList(const long long &playList) __asm__("FUN_08465dec");
    void syncDirected(const long long &medium, const CHBString &path, unsigned options) __asm__("FUN_08465e28");
    int syncFile(const void *owner, const long long &oldFile, const long long &newMedium, const CHBString &newName)
        __asm__("FUN_08465f24");
};

CSGMmeProxy *lookupMmeProxy(const char *name) __asm__("FUN_08465ab4");
void releaseMmeProxy(CSGMmeProxy *proxy) __asm__("FUN_08465af8");

int syncMediaStoreConsole() __asm__("FUN_083e6508");
int createUserPlayListConsole() __asm__("FUN_083e66dc");
int setUserPlayListSelectStatementConsole() __asm__("FUN_083e6770");
int deleteUserPlayListConsole() __asm__("FUN_083e6800");
int syncDirectedConsole() __asm__("FUN_083e6868");
int syncFileConsole() __asm__("FUN_083e6a10");

int syncMediaStoreConsole()
{
    unsigned medium = 0;
    getArgInt(&syncMediaStoreCommand, &syncMediaStoreMedium, &medium);
    unsigned options = 0;
    getArgInt(&syncMediaStoreCommand, &syncMediaStoreOptions, &options);
    unsigned folder = 0;
    getArgInt(&syncMediaStoreCommand, &syncMediaStoreFolder, &folder);
    CSGMmeProxy *proxy = lookupMmeProxy(deviceName.c_str());
    if (proxy) {
        proxy->syncMediaStore(medium, options, folder);
        releaseMmeProxy(proxy);
    }
    return 0;
}

int createUserPlayListConsole()
{
    unsigned medium;
    getArgInt(&createPlayListCommand, &createPlayListMedium, &medium);
    CHBString name;
    getArgString(&createPlayListCommand, &createPlayListName, &name);
    CSGMmeProxy *proxy = lookupMmeProxy(deviceName.c_str());
    if (proxy) {
        proxy->createUserPlayList(consoleOwner, name, medium);
        releaseMmeProxy(proxy);
    }
    return 0;
}

int setUserPlayListSelectStatementConsole()
{
    unsigned playList;
    getArgInt(&setPlayListStatementCommand, &setPlayListStatementId, &playList);
    CHBString statement;
    getArgString(&setPlayListStatementCommand, &setPlayListStatementText, &statement);
    CSGMmeProxy *proxy = lookupMmeProxy(deviceName.c_str());
    if (proxy) {
        proxy->setUserPlayListSelectStatement(playList, statement);
        releaseMmeProxy(proxy);
    }
    return 0;
}

int deleteUserPlayListConsole()
{
    unsigned playList;
    getArgInt(&deletePlayListCommand, &deletePlayListId, &playList);
    CSGMmeProxy *proxy = lookupMmeProxy(deviceName.c_str());
    if (proxy) {
        proxy->deleteUserPlayList(playList);
        releaseMmeProxy(proxy);
    }
    return 0;
}

int syncDirectedConsole()
{
    unsigned medium;
    getArgInt(&syncDirectedCommand, &syncDirectedMedium, &medium);
    CHBString path;
    getArgString(&syncDirectedCommand, &syncDirectedPath, &path);
    unsigned options;
    getArgInt(&syncDirectedCommand, &syncDirectedOptions, &options);
    CSGMmeProxy *proxy = lookupMmeProxy(deviceName.c_str());
    if (proxy) {
        proxy->syncDirected(medium, path, options);
        releaseMmeProxy(proxy);
    }
    return 0;
}

int syncFileConsole()
{
    int oldFile;
    getArgInt(&syncFileCommand, &syncFileOldId, &oldFile);
    int newMedium;
    getArgInt(&syncFileCommand, &syncFileNewMedium, &newMedium);
    CHBString newName;
    getArgString(&syncFileCommand, &syncFileNewName, &newName);
    CSGMmeProxy *proxy = lookupMmeProxy(deviceName.c_str());
    if (proxy) {
        proxy->syncFile(consoleOwner, oldFile, newMedium, newName);
        releaseMmeProxy(proxy);
    }
    return 0;
}
