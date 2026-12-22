/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CSpeechAnnouncementC1Ev=0x082f1968 memset=0x0804b7cc strlen=0x0804cc08 strncmp=0x0804b0cc */
#include "CSecDriver.h"
#include "CSpeechAnnouncement.h"

extern const char nullCommand[] __asm__("s_09484d04");
extern const char speakPrefix[] __asm__("s_09484d28");
extern const char speakCommand[] __asm__("s_09484d2c");
extern const char languagePrefix[] __asm__("s_09484d4c");
extern const char shortParameter[] __asm__("s_09484d50");
extern const char illegalToken[] __asm__("s_09484d88");
extern const char languageCommand[] __asm__("s_09484dbc");
extern const char optionPrefix[] __asm__("s_09484de0");
extern const char greetingPrefix[] __asm__("s_09484de4");
extern const char announcementPrefix[] __asm__("s_09484de8");
extern const char allowedFormats[] __asm__("s_09484dec");

extern "C" void *fillMemory(void *memory, int value, unsigned size) __asm__("memset");
const char *parseNumber(int &value, const char *text) __asm__("FUN_083014d8");
const char *parseUnit(char *unit, const char *text) __asm__("FUN_08301584");
const char *skipParameter(const char *text) __asm__("FUN_08301564");

int CSecDriver::parseManeuverAction(const char *command)
{
    if (!command) {
        secWarning.print(nullCommand);
        return 0;
    }
    const char *parameter;
    if (!strncmp(command, speakPrefix, 3)) {
        parameter = command + 3;
        speakWords(parameter, 0);
        secInfo.print(speakCommand, parameter);
        return 1;
    }
    if (!strncmp(command, languagePrefix, 3)) {
        parameter = command + 3;
        if (strlen(parameter) < 7) {
            secInfo.print(shortParameter, parameter);
            return 0;
        }
        int result;
        switch (*parameter) {
        case '1':
            secLanguage.prepareChange();
            secLanguage.setName(parameter + 2);
            result = setNavigationLanguage();
            secLanguage.clearRequest();
            secLanguage.acceptRequest();
            break;
        case '2':
            result = setLanguage(parameter + 2);
            break;
        case '3':
            secLanguage.prepareChange();
            secLanguage.setName(parameter + 2);
            result = setNavigationLanguage();
            if (result)
                result = setLanguage(parameter + 2);
            break;
        case '4':
            secLanguage.prepareChange();
            secLanguage.setName(parameter + 2);
            result = setNavigationLanguage();
            secLanguage.request(parameter + 2);
            secLanguage.acceptRequest();
            break;
        default:
            secInfo.print(illegalToken, *parameter);
            result = 0;
            break;
        }
        secInfo.print(languageCommand, parameter);
        return result;
    }
    if (!strncmp(command, optionPrefix, 3)) {
        parseOption(command + 3);
        return 1;
    }
    if (!strncmp(command, greetingPrefix, 3)) {
        speakGreeting(command + 3);
        return 1;
    }
    if (strncmp(command, announcementPrefix, 3)) {
        secInfo.print(allowedFormats);
        return 0;
    }
    CSpeechAnnouncement announcement;
    char unit[4];
    int value;
    parameter = command + 3;
    int hasValue;
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.addManeuver(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.addStatus(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setManeuver(value, 1);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.addStatus(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setDirection(value, 0);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setDirection(value, 1);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setDistance(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setDistanceUnit(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setDestination(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setTurnCount(value, 0);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setExit(value, 0);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setRoad(value, 0);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        parameter = parseNumber(value, parameter);
        announcement.setStreetNumber(value);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        fillMemory(unit, 0, sizeof(unit));
        parameter = parseUnit(unit, parameter);
        announcement.setNumberPrefix(unit);
    } else {
        parameter = skipParameter(parameter);
    }
    hasValue = (*parameter != 0) & (*parameter != ',');
    if (hasValue) {
        fillMemory(unit, 0, sizeof(unit));
        announcement.setNumberSuffix(unit);
    }
    announce(announcement);
    return 1;
}
