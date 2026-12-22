/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN18CHBLanguageSettingC1Ev=0x08e84c7c strcmp=0x0804bcd4 */
#include "CSecDriver.h"

extern const char defaultLanguage[] __asm__("s_09485400");
extern const char retrieved[] __asm__("s_09485484");
extern const char saved[] __asm__("s_094854dc");
extern const char noMapping[] __asm__("s_09485504");
extern const char noGrammar[] __asm__("s_09485538");
extern const char changeFailed[] __asm__("s_09485578");
extern const char changed[] __asm__("s_094855b0");
extern const char noLanguage[] __asm__("s_094855d8");
extern const char consistent[] __asm__("s_09485618");
extern const char inconsistent[] __asm__("s_09485658");
extern const char changeNlg[] __asm__("s_094856a0");
extern const char noGrammarStatus[] __asm__("s_094857d8");
extern const char fileNotFound[] __asm__("s_094857f8");
extern const char fileReadError[] __asm__("s_09485824");
extern const char buildFailed[] __asm__("s_09485850");
extern const char incomplete[] __asm__("s_09485870");
extern const char unificationFailed[] __asm__("s_09485890");
extern const char incompatible[] __asm__("s_094858b4");
extern const char noVersion[] __asm__("s_094858ec");
extern const char unknownStatus[] __asm__("s_09485910");

struct CHBLanguageSetting {
    CHBLanguageSetting();

    char m_0[24];
    char m_code[44];
};

struct CSecLanguageEntry {
    int m_id;
    const char *m_name;
    const char *m_code;
};

extern const CSecLanguageEntry languages[] __asm__("d_094856f4");
extern const char *settingPaths[] __asm__("d_09874a68");
extern void *grammar __asm__("d_09a334c8");
extern const char grammarName[] __asm__("d_09d113ac");

int readLanguageCode(char *code) __asm__("FUN_082abb38");
void saveLanguageCode(const char *code) __asm__("FUN_08e84bfc");
int grammarOptions() __asm__("FUN_082f9374");
int changeGrammar(void *grammar, const char *path, const char *name, int options) __asm__("FUN_08e5a7f8");

static inline void selectLanguage(const char *code)
{
    for (int i = 0; i <= 18; i++) {
        if (!strcmp(code, languages[i].m_code)) {
            secLanguage.setName(languages[i].m_name);
            return;
        }
    }
    secLanguage.setName(defaultLanguage);
}

void CSecDriver::retrieveCurrentLanguage()
{
    CHBLanguageSetting setting;
    readLanguageCode(setting.m_code);
    selectLanguage(setting.m_code);
    secInfo.print(retrieved, setting.m_code, secLanguage.name());
}

const char *CSecDriver::languageName(int id) const
{
    for (int i = 0; i <= 18; i++) {
        if (id == languages[i].m_id)
            return languages[i].m_name;
    }
    return 0;
}

void CSecDriver::saveCurrentLanguage()
{
    const char *name = secLanguage.name();
    for (int i = 0; i <= 18; i++) {
        if (!strcmp(name, languages[i].m_name)) {
            saveLanguageCode(languages[i].m_code);
            secInfo.print(saved, name, languages[i].m_code);
            return;
        }
    }
    secWarning.print(noMapping, name);
}

int CSecDriver::setNavigationLanguage()
{
    if (secLanguage.isSet()) {
        secLanguage.prepareChange();
        cancelSpeech(1);
        if (_smp_xchg(&m_settings.m_isChangingLanguage, 1) == 1) {
            secError.print(noGrammar);
            secLanguage.invalidate();
            return 0;
        }
        const char *path = settingPaths[15];
        const char *name = secLanguage.name();
        int isChanged = changeGrammar(grammar, path, name, grammarOptions());
        _smp_xchg(&m_settings.m_isChangingLanguage, 0);
        if (!isChanged) {
            secInfo.print(changeFailed);
            secLanguage.invalidate();
            return 0;
        }
        secLanguage.acceptRequest();
        saveCurrentLanguage();
        secInfo.print(changed, secLanguage.name(), grammarName);
        return 1;
    }
    secError.print(noLanguage);
    return 0;
}

void CSecDriver::checkLanguageRequest()
{
    const char *name = secLanguage.name();
    const char *requested = secLanguage.requestedName();
    secLanguage.acceptRequest();
    if (secLanguage.isConsistent()) {
        secInfo.print(consistent, name, requested);
    } else {
        secInfo.print(inconsistent, name, requested);
        secLanguage.setName(requested);
        setNavigationLanguage();
        secInfo.print(changeNlg, name, secLanguage.name());
    }
    _smp_xchg(&m_settings.m_isLanguageChanged, 0);
}

void CSecDriver::reportStatus(int, int status)
{
    switch (status) {
    case 0:
        break;
    case 1:
        secError.print(noGrammarStatus, grammarName);
        break;
    case 2:
        secError.print(fileNotFound, grammarName);
        break;
    case 3:
        secError.print(fileReadError, grammarName);
        break;
    case 4:
        secError.print(buildFailed);
        break;
    case 5:
        secError.print(incomplete);
        break;
    case 6:
        secError.print(unificationFailed);
        break;
    case 7:
        secError.print(incompatible);
        break;
    case 9:
        secError.print(noVersion);
        break;
    default:
        secError.print(unknownStatus);
        break;
    }
}
