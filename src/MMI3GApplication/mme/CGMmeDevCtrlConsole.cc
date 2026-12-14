/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 d_09a31390=0x09a31390 */
#include "CHBString.h"

struct CConsoleCommand;
struct CConsoleArg;

extern CConsoleCommand cmdMode __asm__("d_09cdb33c");
extern CConsoleArg argMode __asm__("d_09cdb32c");
extern CConsoleCommand cmdSpeed __asm__("d_09cdb2bc");
extern CConsoleArg argSpeed __asm__("d_09cdb2ac");
extern CConsoleCommand cmdSkip __asm__("d_09cdb290");
extern CConsoleArg argSkipDir __asm__("d_09cdb280");
extern CConsoleArg argSkipForce __asm__("d_09cdb270");
extern CConsoleCommand cmdPlayPos __asm__("d_09cdb254");
extern CConsoleArg argPlayPosFile __asm__("d_09cdb244");
extern CConsoleArg argPlayPosTime __asm__("d_09cdb234");
extern CConsoleArg argPlayPosUse __asm__("d_09cdb224");
extern CConsoleCommand cmdTrackPos __asm__("d_09cdb208");
extern CConsoleArg argTrackPosTrack __asm__("d_09cdb1f8");
extern CConsoleArg argTrackPosTime __asm__("d_09cdb1e8");
extern CConsoleArg argTrackPosUse __asm__("d_09cdb1d8");
extern CConsoleCommand cmdFilePos __asm__("d_09cdb1bc");
extern CConsoleArg argFilePosMsid __asm__("d_09cdb1ac");
extern CConsoleArg argFilePosPath __asm__("d_09cdb19c");
extern CConsoleArg argFilePosTime __asm__("d_09cdb18c");
extern CConsoleArg argFilePosUse __asm__("d_09cdb17c");
extern CConsoleCommand cmdFlag __asm__("d_09cdb160");
extern CConsoleArg argFlag __asm__("d_09cdb150");
extern CConsoleCommand cmdQuery __asm__("d_09cdb118");
extern CConsoleArg argQuery __asm__("d_09cdb108");
extern CConsoleCommand cmdId1 __asm__("d_09cdb0d0");
extern CConsoleArg argId1 __asm__("d_09cdb0c0");
extern CConsoleCommand cmdId2 __asm__("d_09cdb0a4");
extern CConsoleArg argId2 __asm__("d_09cdb094");
extern CConsoleCommand cmdPath __asm__("d_09cdb078");
extern CConsoleArg argPath __asm__("d_09cdb068");
extern CConsoleCommand cmdId3 __asm__("d_09cdb04c");
extern CConsoleArg argId3 __asm__("d_09cdb03c");
extern CConsoleCommand cmdCount __asm__("d_09cdb020");
extern CConsoleArg argCount __asm__("d_09cdb010");
extern CConsoleCommand cmdSel1 __asm__("d_09cdaff4");
extern CConsoleArg argSel1 __asm__("d_09cdafe4");
extern CConsoleCommand cmdSel2 __asm__("d_09cdafc8");
extern CConsoleArg argSel2 __asm__("d_09cdafb8");
extern CConsoleCommand cmdRange __asm__("d_09cdaf80");
extern CConsoleArg argRangeStart __asm__("d_09cdaf70");
extern CConsoleArg argRangeLength __asm__("d_09cdaf60");
extern CConsoleCommand cmdList __asm__("d_09cdaf44");
extern CConsoleArg argListStart __asm__("d_09cdaf34");
extern CConsoleArg argListLength __asm__("d_09cdaf24");
extern CConsoleArg argListMeta __asm__("d_09cdaf14");
extern CConsoleCommand cmdVerbose __asm__("d_09cdaef8");
extern CConsoleArg argVerbose __asm__("d_09cdaee8");

extern CConsoleCommand cmdDvd1 __asm__("d_09cdad84");
extern CConsoleArg argDvd1 __asm__("d_09cdad74");
extern CConsoleCommand cmdDvd2 __asm__("d_09cdad58");
extern CConsoleArg argDvd2 __asm__("d_09cdad48");
extern CConsoleCommand cmdDvd3 __asm__("d_09cdad2c");
extern CConsoleArg argDvd3 __asm__("d_09cdad1c");
extern CConsoleCommand cmdDvdRegion __asm__("d_09cdacf0");
extern CConsoleArg argDvdRegion __asm__("d_09cdace0");
extern CConsoleCommand cmdBrowseStart __asm__("d_09cdae24");
extern CConsoleArg argBrowseStart __asm__("d_09cdae14");
extern CConsoleCommand cmdBrowseEnter __asm__("d_09cdadf8");
extern CConsoleArg argBrowseEnter __asm__("d_09cdade8");
extern CConsoleCommand cmdExploreStart __asm__("d_09cdac9c");
extern CConsoleArg argExploreStart __asm__("d_09cdac8c");
extern CConsoleCommand cmdExploreEnter __asm__("d_09cdac70");
extern CConsoleArg argExploreEnterSession __asm__("d_09cdac60");
extern CConsoleArg argExploreEnterPath __asm__("d_09cdac50");
extern CConsoleArg argExploreEnterIndex __asm__("d_09cdac40");
extern CConsoleCommand cmdExploreGet __asm__("d_09cdac24");
extern CConsoleArg argExploreGetSession __asm__("d_09cdac14");
extern CConsoleArg argExploreGetStart __asm__("d_09cdac04");
extern CConsoleArg argExploreGetLength __asm__("d_09cdabf4");
extern CConsoleArg argExploreGetMeta __asm__("d_09cdabe4");
extern const CHBString dvdSource __asm__("d_09cdad0c");
extern const CHBString exploreSource __asm__("d_09cdacb8");
extern const CHBString emptyPath __asm__("d_09a6b4c0");
extern const char emptyText[] __asm__("s_09501f84");

extern const CHBString zoneName __asm__("d_09cdaba8");
extern const CHBString consoleSource __asm__("d_09cdb358");
extern const char defaultQuery[] __asm__("s_09504b68");
extern int consoleVerbose __asm__("d_09a37774");

void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");
unsigned absValue(int value) __asm__("FUN_0804cdac");

class CGMmeZone {
public:
    void setMode(const int &mode) __asm__("FUN_08462078");
    void fast(const int &backward, int speed) __asm__("FUN_08462124");
    void slow(const int &backward, int speed) __asm__("FUN_08462164");
    void skip(const int &backward, int force) __asm__("FUN_084621a4");
    void setPlayPos(const unsigned long long &file, const int &time, int useTime) __asm__("FUN_084621e4");
    void setTrackPos(int track, const int &time, int useTime) __asm__("FUN_08462234");
    void setFilePos(const unsigned long long &msid, const CHBString &path, const int &time, int useTime) __asm__("FUN_0846227c");
    void setFlag(int on) __asm__("FUN_08462354");
    int query(const CHBString &source, const CHBString &query, int mode) __asm__("FUN_084623b4");
    void select1(const unsigned long long &id) __asm__("FUN_08462450");
    void select2(const unsigned long long &id) __asm__("FUN_084624c8");
    int openPath(const CHBString &source, const CHBString &path) __asm__("FUN_084625ec");
    void select3(const unsigned long long &id) __asm__("FUN_08462654");
    void setCount(const unsigned &count) __asm__("FUN_08462504");
    void setSel1(const int &sel) __asm__("FUN_084622e4");
    void setSel2(const int &sel) __asm__("FUN_0846231c");
    int range(const CHBString &source, int start, int length) __asm__("FUN_084626b8");
    int list(const CHBString &source, int start, int length, const unsigned &meta) __asm__("FUN_08462800");
};

CGMmeZone *lookupZone(const char *name) __asm__("FUN_08461f58");
void releaseZone(CGMmeZone *zone) __asm__("FUN_08461f9c");

class CGMmeDvdZone {
public:
    void set1(int value) __asm__("FUN_08459004");
    void set2(int value) __asm__("FUN_08459038");
    void set3(int value) __asm__("FUN_08459070");
    int getRegionCode(const CHBString &source, const unsigned long long &msid) __asm__("FUN_08459164");
};

class CGMmeBrowseZone {
public:
    void start(const unsigned long long &msid) __asm__("FUN_0845ebd0");
    void stop() __asm__("FUN_0845ec08");
    void enter(const CHBString &path) __asm__("FUN_0845ec30");
};

class CGMmeExploreZone {
public:
    int start(const CHBString &source, const unsigned long long &msid, const CHBString &path, int mode) __asm__("FUN_0845422c");
    int end(const CHBString &source, const char *text) __asm__("FUN_084542ac");
    int enterFolder(const CHBString &source, const unsigned &session, const CHBString &path, int mode) __asm__("FUN_08454304");
    int enterSubFolder(const CHBString &source, const unsigned &session, int index, int mode) __asm__("FUN_08454380");
    int getEntries(const CHBString &source, const unsigned &session, int start, int length, const unsigned &meta) __asm__("FUN_084543e4");
};

CGMmeDvdZone *lookupDvdZone(const char *name) __asm__("FUN_08458ec4");
void releaseDvdZone(CGMmeDvdZone *zone) __asm__("FUN_08458f08");
CGMmeBrowseZone *lookupBrowseZone(const char *name) __asm__("FUN_0845eb0c");
void releaseBrowseZone(CGMmeBrowseZone *zone) __asm__("FUN_0845eb38");
CGMmeExploreZone *lookupExploreZone(const char *name) __asm__("FUN_08454168");
void releaseExploreZone(CGMmeExploreZone *zone) __asm__("FUN_08454194");

int consoleDvd1() __asm__("FUN_083f4f38");
int consoleDvd2() __asm__("FUN_083f4f98");
int consoleDvd3() __asm__("FUN_083f4ff8");
int consoleDvdRegion() __asm__("FUN_083f50d8");
int consoleBrowseStart() __asm__("FUN_083f625c");
int consoleBrowseEnter() __asm__("FUN_083f62d8");
int consoleExploreStart() __asm__("FUN_083f26b4");
int consoleExploreEnter() __asm__("FUN_083f274c");
int consoleExploreGet() __asm__("FUN_083f281c");
int consoleMode() __asm__("FUN_083fde08");
int consoleSpeed() __asm__("FUN_083fdf64");
int consoleSkip() __asm__("FUN_083fdff4");
int consolePlayPos() __asm__("FUN_083fe07c");
int consoleTrackPos() __asm__("FUN_083fe118");
int consoleFilePos() __asm__("FUN_083fe1a8");
int consoleFlag() __asm__("FUN_083fe270");
int consoleQuery() __asm__("FUN_083fe318");
int consoleSelect1() __asm__("FUN_083fe3e8");
int consoleSelect2() __asm__("FUN_083fe450");
int consoleOpenPath() __asm__("FUN_083fe4b8");
int consoleSelect3() __asm__("FUN_083fe52c");
int consoleCount() __asm__("FUN_083fe594");
int consoleSel1() __asm__("FUN_083fe5fc");
int consoleSel2() __asm__("FUN_083fe6d4");
int consoleRange() __asm__("FUN_083fe7d8");
int consoleList() __asm__("FUN_083fe854");
int consoleVerboseCmd() __asm__("FUN_083fe8f0");

int consoleMode()
{
    int mode = 0;
    getArgInt(&cmdMode, &argMode, &mode);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        if (mode == 1)
            zone->setMode(0);
        if (mode == 2)
            zone->setMode(1);
        if (mode == 3)
            zone->setMode(2);
        releaseZone(zone);
    }
    return 0;
}

int consoleSpeed()
{
    int speed = 0;
    getArgInt(&cmdSpeed, &argSpeed, &speed);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        int backward = speed < 0;
        unsigned value = absValue(speed);
        if (value > 999)
            zone->fast(backward, value);
        else
            zone->slow(backward, value);
        releaseZone(zone);
    }
    return 0;
}

int consoleSkip()
{
    int dir = 0;
    getArgInt(&cmdSkip, &argSkipDir, &dir);
    int force = 0;
    getArgInt(&cmdSkip, &argSkipForce, &force);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->skip(dir < 0, force != 0);
        releaseZone(zone);
    }
    return 0;
}

int consolePlayPos()
{
    int file = 0;
    getArgInt(&cmdPlayPos, &argPlayPosFile, &file);
    int time = 0;
    getArgInt(&cmdPlayPos, &argPlayPosTime, &time);
    int useTime = 0;
    getArgInt(&cmdPlayPos, &argPlayPosUse, &useTime);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->setPlayPos((unsigned)file, time, useTime != 0);
        releaseZone(zone);
    }
    return 0;
}

int consoleTrackPos()
{
    int track = 0;
    getArgInt(&cmdTrackPos, &argTrackPosTrack, &track);
    int time = 0;
    getArgInt(&cmdTrackPos, &argTrackPosTime, &time);
    int useTime = 0;
    getArgInt(&cmdTrackPos, &argTrackPosUse, &useTime);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->setTrackPos(track, time, useTime != 0);
        releaseZone(zone);
    }
    return 0;
}

int consoleFilePos()
{
    int msid = 0;
    getArgInt(&cmdFilePos, &argFilePosMsid, &msid);
    CHBString path;
    getArgString(&cmdFilePos, &argFilePosPath, &path);
    int time = 0;
    getArgInt(&cmdFilePos, &argFilePosTime, &time);
    int useTime = 0;
    getArgInt(&cmdFilePos, &argFilePosUse, &useTime);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->setFilePos((unsigned)msid, path, time, useTime != 0);
        releaseZone(zone);
    }
    return 0;
}

int consoleFlag()
{
    int on = 0;
    getArgInt(&cmdFlag, &argFlag, &on);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->setFlag(on != 0);
        releaseZone(zone);
    }
    return 0;
}

int consoleQuery()
{
    CHBString query;
    getArgString(&cmdQuery, &argQuery, &query);
    if (query.isEmpty())
        query = defaultQuery;
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->query(consoleSource, query, 1);
        releaseZone(zone);
    }
    return 0;
}

int consoleSelect1()
{
    int id;
    getArgInt(&cmdId1, &argId1, &id);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->select1((unsigned)id);
        releaseZone(zone);
    }
    return 0;
}

int consoleSelect2()
{
    int id;
    getArgInt(&cmdId2, &argId2, &id);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->select2((unsigned)id);
        releaseZone(zone);
    }
    return 0;
}

int consoleOpenPath()
{
    CHBString path;
    getArgString(&cmdPath, &argPath, &path);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->openPath(consoleSource, path);
        releaseZone(zone);
    }
    return 0;
}

int consoleSelect3()
{
    int id;
    getArgInt(&cmdId3, &argId3, &id);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->select3((unsigned)id);
        releaseZone(zone);
    }
    return 0;
}

int consoleCount()
{
    int count = 0;
    getArgInt(&cmdCount, &argCount, &count);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->setCount(count);
        releaseZone(zone);
    }
    return 0;
}

int consoleSel1()
{
    int sel = 0;
    getArgInt(&cmdSel1, &argSel1, &sel);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        switch (sel) {
        case 2:
            zone->setSel1(1);
            break;
        case 3:
            zone->setSel1(100);
            break;
        case 4:
            zone->setSel1(101);
            break;
        case 5:
            zone->setSel1(102);
            break;
        case 6:
            zone->setSel1(103);
            break;
        default:
            zone->setSel1(0);
            break;
        }
        releaseZone(zone);
    }
    return 0;
}

int consoleSel2()
{
    int sel = 0;
    getArgInt(&cmdSel2, &argSel2, &sel);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        switch (sel) {
        case 2:
            zone->setSel2(1);
            break;
        case 3:
            zone->setSel2(2);
            break;
        case 4:
            zone->setSel2(100);
            break;
        case 5:
            zone->setSel2(101);
            break;
        default:
            zone->setSel2(0);
            break;
        }
        releaseZone(zone);
    }
    return 0;
}

int consoleRange()
{
    int start = 0;
    getArgInt(&cmdRange, &argRangeStart, &start);
    int length = 0;
    getArgInt(&cmdRange, &argRangeLength, &length);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->range(consoleSource, start, length);
        releaseZone(zone);
    }
    return 0;
}

int consoleList()
{
    int start = 0;
    getArgInt(&cmdList, &argListStart, &start);
    int length = 0;
    getArgInt(&cmdList, &argListLength, &length);
    int meta = 0;
    getArgInt(&cmdList, &argListMeta, &meta);
    CGMmeZone *zone = lookupZone(zoneName.c_str());
    if (zone) {
        zone->list(consoleSource, start, length, meta);
        releaseZone(zone);
    }
    return 0;
}

int consoleVerboseCmd()
{
    int on = 0;
    getArgInt(&cmdVerbose, &argVerbose, &on);
    consoleVerbose = on != 0;
    return 0;
}

int consoleDvd1()
{
    int value = 0;
    getArgInt(&cmdDvd1, &argDvd1, &value);
    CGMmeDvdZone *zone = lookupDvdZone(zoneName.c_str());
    if (zone) {
        zone->set1(value);
        releaseDvdZone(zone);
    }
    return 0;
}

int consoleDvd2()
{
    int value = 0;
    getArgInt(&cmdDvd2, &argDvd2, &value);
    CGMmeDvdZone *zone = lookupDvdZone(zoneName.c_str());
    if (zone) {
        zone->set2(value);
        releaseDvdZone(zone);
    }
    return 0;
}

int consoleDvd3()
{
    int value = 0;
    getArgInt(&cmdDvd3, &argDvd3, &value);
    CGMmeDvdZone *zone = lookupDvdZone(zoneName.c_str());
    if (zone) {
        zone->set3(value);
        releaseDvdZone(zone);
    }
    return 0;
}

int consoleDvdRegion()
{
    int msid = 0;
    getArgInt(&cmdDvdRegion, &argDvdRegion, &msid);
    CGMmeDvdZone *zone = lookupDvdZone(zoneName.c_str());
    if (zone) {
        zone->getRegionCode(dvdSource, (unsigned)msid);
        releaseDvdZone(zone);
    }
    return 0;
}

int consoleBrowseStart()
{
    int msid = 0;
    getArgInt(&cmdBrowseStart, &argBrowseStart, &msid);
    CGMmeBrowseZone *zone = lookupBrowseZone(zoneName.c_str());
    if (zone) {
        if (msid != -1)
            zone->start((unsigned)msid);
        else
            zone->stop();
        releaseBrowseZone(zone);
    }
    return 0;
}

int consoleBrowseEnter()
{
    CHBString path;
    getArgString(&cmdBrowseEnter, &argBrowseEnter, &path);
    CGMmeBrowseZone *zone = lookupBrowseZone(zoneName.c_str());
    if (zone) {
        zone->enter(path);
        releaseBrowseZone(zone);
    }
    return 0;
}

int consoleExploreStart()
{
    int msid = 0;
    getArgInt(&cmdExploreStart, &argExploreStart, &msid);
    CGMmeExploreZone *zone = lookupExploreZone(zoneName.c_str());
    if (zone) {
        if (msid != -1)
            zone->start(exploreSource, (unsigned)msid, emptyPath, 0);
        else
            zone->end(exploreSource, emptyText);
        releaseExploreZone(zone);
    }
    return 0;
}

int consoleExploreEnter()
{
    int session = 0;
    getArgInt(&cmdExploreEnter, &argExploreEnterSession, &session);
    CHBString path;
    getArgString(&cmdExploreEnter, &argExploreEnterPath, &path);
    int index = 0;
    getArgInt(&cmdExploreEnter, &argExploreEnterIndex, &index);
    CGMmeExploreZone *zone = lookupExploreZone(zoneName.c_str());
    if (zone) {
        if (index == 0)
            zone->enterFolder(exploreSource, session, path, index);
        else
            zone->enterSubFolder(exploreSource, session, index, 0);
        releaseExploreZone(zone);
    }
    return 0;
}

int consoleExploreGet()
{
    int session = 0;
    getArgInt(&cmdExploreGet, &argExploreGetSession, &session);
    int start = 0;
    getArgInt(&cmdExploreGet, &argExploreGetStart, &start);
    int length = 0;
    getArgInt(&cmdExploreGet, &argExploreGetLength, &length);
    int meta = 0;
    getArgInt(&cmdExploreGet, &argExploreGetMeta, &meta);
    CGMmeExploreZone *zone = lookupExploreZone(zoneName.c_str());
    if (zone) {
        zone->getEntries(exploreSource, session, start, length, meta);
        releaseExploreZone(zone);
    }
    return 0;
}
