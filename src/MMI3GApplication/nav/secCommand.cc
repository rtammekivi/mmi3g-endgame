/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: strncmp=0x0804b0cc strcmp=0x0804bcd4 _ZN15CManeuverResultC1Ev=0x0828b9c8 _ZN15CManeuverResultD1Ev=0x082c4844 _ZN8CSecTextC1Ev=0x08e7cad4 _ZGVZ17executeSecCommandPKcE6answer=0x09cd88e8 _ZZ17executeSecCommandPKcE6answer=0x09cd88f0 */
#include "CManeuverResult.h"
#include "CSecDriver.h"

extern const char noDriver[] __asm__("s_0947d88c");
extern const char noCommand[] __asm__("s_0947d8a4");
extern const char commandName[] __asm__("s_0947d8b8");
extern const char foreignCommand[] __asm__("s_0947d8bc");
extern const char unknownParameter[] __asm__("s_0947d8e0");
extern const char phonemeTableLoaded[] __asm__("s_0947d8f4");
extern const char speakImmediateAnswer[] __asm__("s_0947d908");
extern const char speakAnswer[] __asm__("s_0947d924");
extern const char testRoundabout[] __asm__("s_0947d934");
extern const char testMotorway[] __asm__("s_0947d970");
extern const char testTurn[] __asm__("s_0947d9c4");
extern const char testFollow[] __asm__("s_0947da18");
extern const char testUturn[] __asm__("s_0947da70");
extern const char testEnd[] __asm__("s_0947dabc");
extern const char testAnswer[] __asm__("s_0947daec");
extern const char cancelAll[] __asm__("s_0947db00");
extern const char allCancelled[] __asm__("s_0947db04");
extern const char jobCancelled[] __asm__("s_0947db14");
extern const char slotAnswer[] __asm__("s_0947db28");
extern const char notUsed[] __asm__("s_0947db48");
extern const char noCountry[] __asm__("s_0947db54");
extern const char noNameKind[] __asm__("s_0947db74");
extern const char wrongNameKind[] __asm__("s_0947dba4");
extern const char noName[] __asm__("s_0947dbd8");
extern const char noDirection[] __asm__("s_0947dc04");
extern const char noAnyCase[] __asm__("s_0947dc2c");
extern const char followCalled[] __asm__("s_0947dc5c");
extern const char earlyCalled[] __asm__("s_0947dc74");
extern const char mainCalled[] __asm__("s_0947dc8c");
extern const char nowCalled[] __asm__("s_0947dca0");
extern const char calculationCalled[] __asm__("s_0947dcb4");
extern const char anyCalled[] __asm__("s_0947dcd8");
extern const char languageAnswer[] __asm__("s_0947dcec");

CSecDriver *secDriver() __asm__("FUN_082f6938");
void speakImmediately(const char *words) __asm__("FUN_082f69d0");
int speakWords(const char *words) __asm__("FUN_082f6a04");
const char *executeSecCommand(const char *command) __asm__("FUN_082f6b14");

const char *executeSecCommand(const char *command)
{
    static CSecText answer;
    answer.reset();
    CSecDriver *driver = secDriver();
    if (!driver)
        return noDriver;
    if (!command)
        return noCommand;
    if (strncmp(command, commandName, 3))
        return foreignCommand;
    switch (command[3]) {
    case '0':
        command += 4;
        switch (*command) {
        case 'C':
            driver->clearJobs();
            break;
        case 'E':
            driver->setTraced(1);
            break;
        case 'N':
            driver->setTraced(0);
            break;
        case 'X':
            driver->cancelSpeech(1);
            break;
        case 'A':
            driver->cancelSpeech(-1);
            break;
        case 'P':
            driver->abortCurrentSpeech();
            break;
        case 'T':
            driver->reloadPhonemeTable();
            return phonemeTableLoaded;
        }
        return driver->status();
    case '1':
        speakImmediately(command + 4);
        answer.set(speakImmediateAnswer);
        answer.print(command + 4);
        answer.print(')');
        return secTextContent(&answer);
    case '2':
        speakWords(command + 4);
        answer.set(speakAnswer);
        answer.print(command + 4);
        answer.print(')');
        return secTextContent(&answer);
    case '3':
        speakWords(testRoundabout);
        speakWords(testMotorway);
        speakWords(testTurn);
        speakWords(testFollow);
        speakWords(testUturn);
        speakWords(testEnd);
        return testAnswer;
    case '4':
        if (!strcmp(cancelAll, command + 4)) {
            driver->cancelSpeech(-1);
            return allCancelled;
        }
        driver->cancelSpeech(command[4] - '0');
        return jobCancelled;
    case '5': {
        int index = 0;
        int slot = 0;
        answer.set(slotAnswer);
        while (command[index + 4] >= '0' && command[index + 4] <= '9')
            slot = slot * 10 + command[index++ + 4] - '0';
        answer.print(slot);
        if (command[index + 4] == ' ') {
            index++;
            while (command[index + 4] >= '0' && command[index + 4] <= '9')
                index++;
        }
        answer.print(',');
        answer.print(slot);
        answer.print(')');
        return secTextContent(&answer);
    }
    case '6':
        return notUsed;
    case '7': {
        const char *parameter = command + 4;
        unsigned short country = 0;
        int isCity = 0;
        int isPhoneme = 0;
        if (!*parameter)
            return noCountry;
        while (*parameter >= '0' && *parameter <= '9') {
            country *= 10;
            country += *parameter++ - '0';
        }
        const char *kind;
        if (!*parameter || !*(kind = parameter + 1))
            return noNameKind;
        if (*kind == '0') {
            isCity = 1;
            parameter = kind + 1;
        } else if (*kind == '1') {
            isCity = 0;
            parameter = kind + 1;
        } else if (*kind == '2') {
            isPhoneme = 1;
            parameter = kind + 1;
        } else {
            return wrongNameKind;
        }
        if (!*parameter || !parameter[1])
            return noName;
        if (isPhoneme)
            driver->retrievePhoneme(parameter + 1, answer);
        else
            driver->retrieveNamePhoneme(answer, parameter + 1, isCity, country, 0);
        return secTextContent(&answer);
    }
    case '8': {
        command += 4;
        int kind = *command - '0';
        int direction = 0;
        int isAnyCase = 0;
        CManeuverResult maneuver;
        CManeuverResult next;
        const char *parameter = command + 2;
        if (!*parameter)
            return noDirection;
        while (*parameter >= '0' && *parameter <= '9')
            direction = direction * 10 + (unsigned short)(*parameter++ - '0');
        parameter++;
        if (!*parameter)
            return noAnyCase;
        while (*parameter >= '0' && *parameter <= '9')
            isAnyCase = isAnyCase * 10 + (unsigned short)(*parameter++ - '0');
        switch (kind) {
        case 0:
            followRoute(direction, isAnyCase, 100, &maneuver);
            return followCalled;
        case 1:
            announceEarly(direction, isAnyCase, &maneuver, &next);
            return earlyCalled;
        case 2:
            announceMain(direction, isAnyCase, &maneuver, &next);
            return mainCalled;
        case 3:
            announceNow(direction, &maneuver, &next);
            return nowCalled;
        case 4:
            announceRouteCalculation(0);
            return calculationCalled;
        }
        return anyCalled;
    }
    case '9':
        answer.reset();
        command += 4;
        driver->changeModuleLanguage(command);
        answer.print(languageAnswer);
        answer.print(command);
        return secTextContent(&answer);
    }
    return unknownParameter;
}
