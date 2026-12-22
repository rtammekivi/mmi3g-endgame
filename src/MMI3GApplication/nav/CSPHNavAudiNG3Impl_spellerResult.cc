/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSPHNavAudiNG3Impl.h"

void convertCriterion(const int &from, int &to) __asm__("FUN_085cce90");

extern const CHBTraceInfo traceSpellerResult __asm__("d_09ce09f0");
extern const char sEmpty[] __asm__("s_09564c30");
extern const char sResponseSpellerResult[] __asm__("s_09564c34");
extern const char sSpellerResult[] __asm__("s_09564c6c");
extern const char sSpellerError[] __asm__("s_09564d10");

enum { LispSpeller = 0, PoiSpeller = 1 };

void CSPHNavAudiNG3Impl::sendLispState(int speller)
{
    int isValid = 1;
    CHBString input(sEmpty);
    int criterion = 0;
    int isFullMatch = 0;
    int isUndoAvailable = 0;
    CHBString validCharacters(sEmpty);
    int firstCriterion = 0;
    int secondCriterion = 0;
    int isActive = 0;
    int isAmbiguous = 0;
    int returnCode = 0;
    switch (speller) {
    case LispSpeller:
        if (!(m_device->getLispInput(input) && isValid))
            isValid = 0;
        if (m_device->getCriterion(criterion))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getLispFullMatch(isFullMatch))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getLispUndoAvailable(isUndoAvailable))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getLispValidCharacters(validCharacters))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getLispFirstCriterion(firstCriterion))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getLispSecondCriterion(secondCriterion))
            isValid &= 1;
        else
            isValid = 0;
        int activeStatus = m_device->lispActiveStatus();
        isActive = m_device->isLispActive();
        if (activeStatus != 2)
            isActive = 0;
        if (m_device->getLispAmbiguous(isAmbiguous))
            isValid &= 1;
        else
            isValid = 0;
        if (m_hasReturnCode)
            if (m_device->getLispReturnCode(returnCode))
                isValid &= 1;
            else
                isValid = 0;
        break;
    case PoiSpeller:
        if (!(m_device->getPoiInput(input) && isValid))
            isValid = 0;
        if (m_device->getPoiCriterion(criterion))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getPoiFullMatch(isFullMatch))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getPoiUndoAvailable(isUndoAvailable))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getPoiValidCharacters(validCharacters))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getPoiReturnCode(returnCode))
            isValid &= 1;
        else
            isValid = 0;
        break;
    }
    if (isValid && returnCode == 0) {
        int hmiCriterion;
        convertCriterion(criterion, hmiCriterion);
        int hmiFirstCriterion;
        convertCriterion(firstCriterion, hmiFirstCriterion);
        int hmiSecondCriterion;
        convertCriterion(secondCriterion, hmiSecondCriterion);
        updateLispSpeller(input, hmiCriterion, isFullMatch, isUndoAvailable, validCharacters, hmiFirstCriterion,
                          hmiSecondCriterion, isActive, isAmbiguous, returnCode);
        CHBTrace trace(&traceSpellerResult);
        if (trace.isEnabled(64))
            trace.debug(sResponseSpellerResult);
        if (trace.isEnabled(64))
            trace.debug(sSpellerResult, input.c_str(), criterion, isFullMatch, isUndoAvailable, validCharacters.c_str(),
                        firstCriterion, secondCriterion, isActive, isAmbiguous, returnCode);
    } else {
        int requested = m_selectionCriterion;
        int hmiCriterion;
        convertCriterion(requested, hmiCriterion);
        updateLispSpeller(CHBString(sEmpty), hmiCriterion, 0, 0, CHBString(sEmpty), 0, 0, 0, 0, 0);
        CHBTrace trace(&traceSpellerResult);
        if (trace.isEnabled(64))
            trace.debug(sSpellerError, m_selectionCriterion, criterion);
    }
}
