/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
struct STraceChannel;

struct SNavDatabaseInfo {
    char m_version[16];
    char m_id[16];
    char m_name[84];
};

struct SGpsStatus {
    char m_0[36];
    long m_version;
    char m_40[16];
};

struct SVoiceStatus {
    int m_state;
    char m_4[8];
    char m_fileName[20];
    char m_voice[20];
    char m_title[80];
    char m_language[20];
    char m_dialect[28];
};

extern STraceChannel controllerTrace __asm__("d_09a5b6a4");
extern char menuText[] __asm__("d_09a5c3d4");
extern short s_page __asm__("d_09a5c418");
extern const char s_unknownKey[] __asm__("s_0992aaa0");
extern const char s_text[] __asm__("s_0992aab4");
extern const char s_gpsVersion[] __asm__("s_0992aabc");
extern const char s_noGps[] __asm__("s_0992aac0");
extern const char s_voiceError[] __asm__("s_0992aacc");
extern const char s_voiceErrorText[] __asm__("s_0992ab50");
extern const char s_voiceText[] __asm__("s_0992ab5c");
extern const char s_databaseText[] __asm__("s_0992ac2c");
extern const char s_noDatabase[] __asm__("s_0992ac3c");
extern const char s_buildType[] __asm__("s_0992ac48");
extern const char s_navCd[] __asm__("s_0992acb8");
extern const char s_currentCd[] __asm__("s_0992acc4");
extern const char s_unknownPage[] __asm__("s_0992ad0c");
extern const char s_xacText[] __asm__("s_0992ab78");
extern const char s_icbText[] __asm__("s_0992ab8c");
extern const char s_kdvText[] __asm__("s_0992aba0");
extern const char s_dbmText[] __asm__("s_0992abb4");
extern const char s_mmiText[] __asm__("s_0992abc8");
extern const char s_scoutText[] __asm__("s_0992abdc");
extern const char s_splitterText[] __asm__("s_0992abf0");
extern const char s_sobText[] __asm__("s_0992ac04");
extern const char s_sensorText[] __asm__("s_0992ac18");
extern const char s_basicText[] __asm__("s_0992ac54");
extern const char s_standardText[] __asm__("s_0992ac68");
extern const char s_tmcText[] __asm__("s_0992ac7c");
extern const char s_libraryText[] __asm__("s_0992ac90");
extern const char s_cdmText[] __asm__("s_0992aca4");
extern const char s_sotText[] __asm__("s_0992acd0");
extern const char s_mmiLibraryText[] __asm__("s_0992ace4");
extern const char s_grmText[] __asm__("s_0992acf8");

enum { FirstPage = 12, LastPage = 59, TextSize = 64 };

void debugPrint(const char *format, ...) __asm__("FUN_08e830f0");
void controllerLog(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int formatText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
const char *externalCdLabel() __asm__("FUN_08e99e7c");
const char *internalCdLabel() __asm__("FUN_08e99dcc");
int getNavCdTitle(int isNavCd, char *text, int size) __asm__("FUN_08e99644");
int getDatabaseInfo(SNavDatabaseInfo *info) __asm__("FUN_08ec0e5c");
int readGpsStatus(SGpsStatus *status) __asm__("FUN_08ef0a98");
int getActiveVoice(SVoiceStatus *status) __asm__("FUN_082f1cf4");
const char *buildType() __asm__("FUN_08f4bd2c");
const char *xacVersion() __asm__("FUN_093a47e0");
const char *xacDate() __asm__("FUN_093a47f4");
const char *icbVersion() __asm__("FUN_08ecad74");
const char *icbDate() __asm__("FUN_08ecad88");
const char *kdvVersion() __asm__("FUN_09389708");
const char *kdvDate() __asm__("FUN_0938971c");
const char *dbmVersion() __asm__("FUN_08ec53c4");
const char *dbmDate() __asm__("FUN_08ec53d8");
const char *mmiVersion() __asm__("FUN_093927e0");
const char *mmiDate() __asm__("FUN_093927f4");
const char *scoutVersion() __asm__("FUN_08238490");
const char *scoutDate() __asm__("FUN_082384a4");
const char *splitterVersion() __asm__("FUN_082e69b8");
const char *splitterDate() __asm__("FUN_082e69cc");
const char *sobVersion() __asm__("FUN_08ee931c");
const char *sobDate() __asm__("FUN_08ee9330");
const char *sensorVersion() __asm__("FUN_0937a3fc");
const char *sensorDate() __asm__("FUN_0937a410");
const char *basicVersion() __asm__("FUN_09389148");
const char *basicDate() __asm__("FUN_0938915c");
const char *standardVersion() __asm__("FUN_093892e4");
const char *standardDate() __asm__("FUN_093892f8");
const char *tmcVersion() __asm__("FUN_082617cc");
const char *tmcDate() __asm__("FUN_082617e0");
const char *libraryVersion() __asm__("FUN_093892bc");
const char *libraryDate() __asm__("FUN_093892d0");
const char *cdmVersion() __asm__("FUN_08e94f48");
const char *cdmDate() __asm__("FUN_08e94f5c");
const char *sotVersion() __asm__("FUN_08f456b4");
const char *sotDate() __asm__("FUN_08f456c8");
const char *mmiLibraryVersion() __asm__("FUN_0938c7e4");
const char *mmiLibraryDate() __asm__("FUN_0938c7f8");
const char *grmVersion() __asm__("FUN_0822826c");
const char *grmDate() __asm__("FUN_08228280");

const char *versionMenu(int key) __asm__("FUN_08f4c0a4");

const char *versionMenu(int key)
{
    char title[64];
    switch (key) {
    case 0:
        return 0;
    case '+':
    case '1':
        s_page++;
        if (s_page > LastPage)
            s_page = FirstPage;
        break;
    case '-':
    case '2':
        s_page--;
        if (s_page < FirstPage)
            s_page = LastPage;
        break;
    case '3':
        s_page = 12;
        break;
    case '4':
        s_page = 18;
        break;
    case '5':
        s_page = 21;
        break;
    case '6':
        s_page = 24;
        break;
    case '7':
        s_page = 27;
        break;
    case '8':
        s_page = 11;
        break;
    case '9':
        s_page = 14;
        break;
    case '0':
        s_page = 19;
        break;
    default:
        debugPrint(s_unknownKey, key, key);
        return 0;
    }
    int page = s_page;
    switch (page) {
    case 12:
        formatText(menuText, TextSize, s_text, page, externalCdLabel());
        break;
    case 13:
        formatText(menuText, TextSize, s_text, page, internalCdLabel());
        break;
    case 24: {
        SGpsStatus status;
        if (!readGpsStatus(&status))
            formatText(menuText, TextSize, s_gpsVersion, status.m_version);
        else
            formatText(menuText, TextSize, s_noGps, page);
        break;
    }
    case 27:
    case 28: {
        SVoiceStatus status;
        int error = getActiveVoice(&status);
        if (error) {
            controllerLog(&controllerTrace, s_voiceError, error, 164);
            formatText(menuText, TextSize, s_voiceErrorText, page);
        } else if (page == 27) {
            formatText(menuText, TextSize, s_text, page, status.m_voice);
        } else {
            formatText(menuText, TextSize, s_voiceText, page, status.m_fileName, status.m_language, status.m_dialect, status.m_title);
        }
        break;
    }
    case 30:
        formatText(menuText, TextSize, s_xacText, page, xacVersion(), xacDate());
        break;
    case 31:
        formatText(menuText, TextSize, s_icbText, page, icbVersion(), icbDate());
        break;
    case 32:
        formatText(menuText, TextSize, s_kdvText, page, kdvVersion(), kdvDate());
        break;
    case 33:
        formatText(menuText, TextSize, s_dbmText, page, dbmVersion(), dbmDate());
        break;
    case 34:
        formatText(menuText, TextSize, s_mmiText, page, mmiVersion(), mmiDate());
        break;
    case 36:
        formatText(menuText, TextSize, s_scoutText, page, scoutVersion(), scoutDate());
        break;
    case 37:
        formatText(menuText, TextSize, s_splitterText, page, splitterVersion(), splitterDate());
        break;
    case 38:
        formatText(menuText, TextSize, s_sobText, page, sobVersion(), sobDate());
        break;
    case 39:
        formatText(menuText, TextSize, s_sensorText, page, sensorVersion(), sensorDate());
        break;
    case 40: {
        SNavDatabaseInfo database;
        if (getDatabaseInfo(&database))
            formatText(menuText, TextSize, s_databaseText, page, database.m_name, database.m_id);
        else
            formatText(menuText, TextSize, s_noDatabase, page);
        break;
    }
    case 42:
        formatText(menuText, TextSize, s_buildType, page, buildType());
        break;
    case 44:
        formatText(menuText, TextSize, s_basicText, page, basicVersion(), basicDate());
        break;
    case 45:
        formatText(menuText, TextSize, s_standardText, page, standardVersion(), standardDate());
        break;
    case 46:
        formatText(menuText, TextSize, s_tmcText, page, tmcVersion(), tmcDate());
        break;
    case 49:
        formatText(menuText, TextSize, s_libraryText, page, libraryVersion(), libraryDate());
        break;
    case 50:
        formatText(menuText, TextSize, s_cdmText, page, cdmVersion(), cdmDate());
        break;
    case 51:
        getNavCdTitle(1, title, sizeof title);
        formatText(menuText, TextSize, s_navCd, page, title);
        break;
    case 52:
        getNavCdTitle(0, title, sizeof title);
        formatText(menuText, TextSize, s_currentCd, page, title);
        break;
    case 54:
        formatText(menuText, TextSize, s_sotText, page, sotVersion(), sotDate());
        break;
    case 58:
        formatText(menuText, TextSize, s_mmiLibraryText, page, mmiLibraryVersion(), mmiLibraryDate());
        break;
    case 59:
        formatText(menuText, TextSize, s_grmText, page, grmVersion(), grmDate());
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 29:
    case 56:
        break;
    default:
        formatText(menuText, TextSize, s_unknownPage, page);
        break;
    }
    return menuText;
}
