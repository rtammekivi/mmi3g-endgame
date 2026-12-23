/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
enum { TextSize = 100, LastFixedEntry = 220 };

typedef struct {
    char m_disablesCrcCheck;
    char m_checksFullKdvWeg;
    unsigned short m_ffsSoBase;
    unsigned short m_ffsSysBase;
    short m_logPort;
    int m_localization;
    int m_cdmMost;
    unsigned long m_nobssMemorySize;
    unsigned long m_driverActiveMask;
    const char *m_logFileName;
    const char *m_databaseIni;
    const char *m_swapSuffix;
} SStartConfiguration;

typedef struct {
    char m_emulatesVdoError;
    char m_startsImmediately;
    char m_tollOptionUsesMaut;
    char m_tollOptionIgnoresVignette;
    char m_hasDynamicShortRoute;
    char m_avoidsUturnStrongly;
    char m_usesLongFrc1Search;
    char m_suppressesNowOnRoundabout;
    char m_changesBifurcationLeave;
    char m_refersBargraphToManpoint;
    char m_refersLanesToManpoint;
    char m_speaksSideOfDestination;
    char m_speaksDestinationArea;
    char m_speaksShownDirection;
    char m_keepsLimitedVectors;
    char m_stripsUturns;
    unsigned short m_flashSearchTimeout1;
    unsigned short m_flashSearchTimeout2;
    unsigned short m_flashSearchDistance;
    unsigned short m_demoUpdatePeriod;
    short m_maximumFrc;
    int m_reducedExtentMode;
    int m_exactManpointMode;
    int m_directionSuffixMode;
    int m_unchangedRcciMode;
} SRunConfiguration;

extern SRunConfiguration g_runConfiguration __asm__("d_09a5b274");
extern SStartConfiguration g_startConfiguration __asm__("d_09a5b2a4");
extern const char *const g_fixedEntries[] __asm__("d_09a5b2cc");
extern char g_text[] __asm__("d_09d119e8");
extern const char g_ece[] __asm__("s_098742d4");
extern const char g_usa[] __asm__("s_098742d8");
extern const char g_localizationName[] __asm__("s_098742dc");
extern const char g_startupTime[] __asm__("s_098742f8");
extern const char g_afterCdm[] __asm__("s_09874304");
extern const char g_afterDbm[] __asm__("s_09874310");
extern const char g_afterNdl[] __asm__("s_0987431c");
extern const char g_onIdle[] __asm__("s_09874328");
extern const char g_cdmMostName[] __asm__("s_09874330");
extern const char g_nobssMemorySizeName[] __asm__("s_09874348");
extern const char g_disablesCrcCheckName[] __asm__("s_0987436c");
extern const char g_checksFullKdvWegName[] __asm__("s_09874390");
extern const char g_driverActiveMaskName[] __asm__("s_098743b4");
extern const char g_ffsSoBaseName[] __asm__("s_098743d4");
extern const char g_ffsSysBaseName[] __asm__("s_098743f4");
extern const char g_logFileNameName[] __asm__("s_09874414");
extern const char g_logPortName[] __asm__("s_09874434");
extern const char g_databaseIniName[] __asm__("s_09874450");
extern const char g_swapSuffixName[] __asm__("s_0987446c");
extern const char g_emulatesVdoErrorName[] __asm__("s_09874490");
extern const char g_runTime[] __asm__("s_098744b4");
extern const char g_startsImmediatelyName[] __asm__("s_098744bc");
extern const char g_maximumFrcName[] __asm__("s_098744e4");
extern const char g_flashSearchTimeout1Name[] __asm__("s_09874500");
extern const char g_flashSearchTimeout2Name[] __asm__("s_0987452c");
extern const char g_flashSearchDistanceName[] __asm__("s_09874558");
extern const char g_demoUpdatePeriodName[] __asm__("s_09874584");
extern const char g_tollOptionUsesMautName[] __asm__("s_098745a8");
extern const char g_tollOptionIgnoresVignetteName[] __asm__("s_098745d0");
extern const char g_hasDynamicShortRouteName[] __asm__("s_09874600");
extern const char g_avoidsUturnStronglyName[] __asm__("s_09874628");
extern const char g_usesLongFrc1SearchName[] __asm__("s_09874650");
extern const char g_normal[] __asm__("s_09874684");
extern const char g_compact[] __asm__("s_0987468c");
extern const char g_quiet[] __asm__("s_09874694");
extern const char g_reducedExtentModeName[] __asm__("s_0987469c");
extern const char g_suppressesNowOnRoundaboutName[] __asm__("s_098746c4");
extern const char g_changesBifurcationLeaveName[] __asm__("s_098746fc");
extern const char g_refersBargraphToManpointName[] __asm__("s_09874730");
extern const char g_none[] __asm__("s_09874764");
extern const char g_simple[] __asm__("s_0987476c");
extern const char g_advanced[] __asm__("s_09874774");
extern const char g_exactManpointModeName[] __asm__("s_09874780");
extern const char g_refersLanesToManpointName[] __asm__("s_098747ac");
extern const char g_speaksSideOfDestinationName[] __asm__("s_098747dc");
extern const char g_speaksDestinationAreaName[] __asm__("s_09874808");
extern const char g_speaksShownDirectionName[] __asm__("s_0987483c");
extern const char g_never[] __asm__("s_09874880");
extern const char g_onlyEce[] __asm__("s_09874888");
extern const char g_always[] __asm__("s_09874894");
extern const char g_directionSuffixModeName[] __asm__("s_0987489c");
extern const char g_onlyUsa[] __asm__("s_098748c8");
extern const char g_unchangedRcciModeName[] __asm__("s_098748d4");
extern const char g_keepsLimitedVectorsName[] __asm__("s_098748f8");
extern const char g_stripsUturnsName[] __asm__("s_09874934");

char *addUnsignedEntry(char *text, unsigned size, const char *name, const char *rest, unsigned long value)
    __asm__("FUN_08e81710");
char *addSignedEntry(char *text, unsigned size, const char *name, const char *rest, long value) __asm__("FUN_08e81750");
char *addTextEntry(char *text, unsigned size, const char *name, const char *rest, const char *value) __asm__("FUN_08e81790");
char *addFlagEntry(char *text, unsigned size, const char *name, const char *rest, int value) __asm__("FUN_08e817d0");
const char *getConfigurationEntry(int index) __asm__("FUN_08e817f8");

static inline const char *getVariableEntry(int index)
{
    if (index-- == 0) {
        int mode = g_startConfiguration.m_localization;
        const char *value;
        switch (mode) {
        case 1:
            value = g_ece;
            break;
        case 2:
            value = g_usa;
            break;
        default:
            return addUnsignedEntry(g_text, TextSize, g_localizationName, g_startupTime, mode);
        }
        return addTextEntry(g_text, TextSize, g_localizationName, g_startupTime, value);
    }
    if (index-- == 0) {
        int mode = g_startConfiguration.m_cdmMost;
        const char *value;
        switch (mode) {
        case 1:
            value = g_afterCdm;
            break;
        case 2:
            value = g_afterDbm;
            break;
        case 3:
            value = g_afterNdl;
            break;
        case 4:
            value = g_onIdle;
            break;
        default:
            return addUnsignedEntry(g_text, TextSize, g_cdmMostName, g_startupTime, mode);
        }
        return addTextEntry(g_text, TextSize, g_cdmMostName, g_startupTime, value);
    }
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_nobssMemorySizeName, g_startupTime, g_startConfiguration.m_nobssMemorySize);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_disablesCrcCheckName, g_startupTime, g_startConfiguration.m_disablesCrcCheck != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_checksFullKdvWegName, g_startupTime, g_startConfiguration.m_checksFullKdvWeg != 0);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_driverActiveMaskName, g_startupTime, g_startConfiguration.m_driverActiveMask);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_ffsSoBaseName, g_startupTime, g_startConfiguration.m_ffsSoBase);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_ffsSysBaseName, g_startupTime, g_startConfiguration.m_ffsSysBase);
    if (index-- == 0)
        return addTextEntry(g_text, TextSize, g_logFileNameName, g_startupTime, g_startConfiguration.m_logFileName);
    if (index-- == 0)
        return addSignedEntry(g_text, TextSize, g_logPortName, g_startupTime, g_startConfiguration.m_logPort);
    if (index-- == 0)
        return addTextEntry(g_text, TextSize, g_databaseIniName, g_startupTime, g_startConfiguration.m_databaseIni);
    if (index-- == 0)
        return addTextEntry(g_text, TextSize, g_swapSuffixName, g_startupTime, g_startConfiguration.m_swapSuffix);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_emulatesVdoErrorName, g_runTime, g_runConfiguration.m_emulatesVdoError != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_startsImmediatelyName, g_runTime, g_runConfiguration.m_startsImmediately != 0);
    if (index-- == 0)
        return addSignedEntry(g_text, TextSize, g_maximumFrcName, g_runTime, g_runConfiguration.m_maximumFrc);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_flashSearchTimeout1Name, g_runTime, g_runConfiguration.m_flashSearchTimeout1);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_flashSearchTimeout2Name, g_runTime, g_runConfiguration.m_flashSearchTimeout2);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_flashSearchDistanceName, g_runTime, g_runConfiguration.m_flashSearchDistance);
    if (index-- == 0)
        return addUnsignedEntry(g_text, TextSize, g_demoUpdatePeriodName, g_runTime, g_runConfiguration.m_demoUpdatePeriod);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_tollOptionUsesMautName, g_runTime, g_runConfiguration.m_tollOptionUsesMaut != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_tollOptionIgnoresVignetteName, g_runTime, g_runConfiguration.m_tollOptionIgnoresVignette != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_hasDynamicShortRouteName, g_runTime, g_runConfiguration.m_hasDynamicShortRoute != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_avoidsUturnStronglyName, g_runTime, g_runConfiguration.m_avoidsUturnStrongly != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_usesLongFrc1SearchName, g_runTime, g_runConfiguration.m_usesLongFrc1Search != 0);
    if (index-- == 0) {
        int mode = g_runConfiguration.m_reducedExtentMode;
        const char *value;
        switch (mode) {
        case 1:
            value = g_normal;
            break;
        case 2:
            value = g_compact;
            break;
        case 3:
            value = g_quiet;
            break;
        default:
            return addUnsignedEntry(g_text, TextSize, g_reducedExtentModeName, g_runTime, mode);
        }
        return addTextEntry(g_text, TextSize, g_reducedExtentModeName, g_runTime, value);
    }
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_suppressesNowOnRoundaboutName, g_runTime, g_runConfiguration.m_suppressesNowOnRoundabout != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_changesBifurcationLeaveName, g_runTime, g_runConfiguration.m_changesBifurcationLeave != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_refersBargraphToManpointName, g_runTime, g_runConfiguration.m_refersBargraphToManpoint != 0);
    if (index-- == 0) {
        int mode = g_runConfiguration.m_exactManpointMode;
        const char *value;
        switch (mode) {
        case 1:
            value = g_none;
            break;
        case 2:
            value = g_simple;
            break;
        case 3:
            value = g_advanced;
            break;
        default:
            return addUnsignedEntry(g_text, TextSize, g_exactManpointModeName, g_runTime, mode);
        }
        return addTextEntry(g_text, TextSize, g_exactManpointModeName, g_runTime, value);
    }
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_refersLanesToManpointName, g_runTime, g_runConfiguration.m_refersLanesToManpoint != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_speaksSideOfDestinationName, g_runTime, g_runConfiguration.m_speaksSideOfDestination != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_speaksDestinationAreaName, g_runTime, g_runConfiguration.m_speaksDestinationArea != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_speaksShownDirectionName, g_runTime, g_runConfiguration.m_speaksShownDirection != 0);
    if (index-- == 0) {
        int mode = g_runConfiguration.m_directionSuffixMode;
        const char *value;
        switch (mode) {
        case 1:
            value = g_never;
            break;
        case 2:
            value = g_onlyEce;
            break;
        case 3:
            value = g_always;
            break;
        default:
            return addUnsignedEntry(g_text, TextSize, g_directionSuffixModeName, g_runTime, mode);
        }
        return addTextEntry(g_text, TextSize, g_directionSuffixModeName, g_runTime, value);
    }
    if (index-- == 0) {
        int mode = g_runConfiguration.m_unchangedRcciMode;
        const char *value;
        switch (mode) {
        case 1:
            value = g_never;
            break;
        case 2:
            value = g_onlyEce;
            break;
        case 3:
            value = g_onlyUsa;
            break;
        case 4:
            value = g_always;
            break;
        default:
            return addUnsignedEntry(g_text, TextSize, g_unchangedRcciModeName, g_runTime, mode);
        }
        return addTextEntry(g_text, TextSize, g_unchangedRcciModeName, g_runTime, value);
    }
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_keepsLimitedVectorsName, g_runTime, g_runConfiguration.m_keepsLimitedVectors != 0);
    if (index-- == 0)
        return addFlagEntry(g_text, TextSize, g_stripsUturnsName, g_runTime, g_runConfiguration.m_stripsUturns != 0);
    return 0;
}

const char *getConfigurationEntry(int index)
{
    const char *entry = 0;
    if (index >= 0) {
        if (index <= LastFixedEntry)
            entry = g_fixedEntries[index];
        else
            entry = getVariableEntry(index - LastFixedEntry - 1);
    }
    return entry;
}
