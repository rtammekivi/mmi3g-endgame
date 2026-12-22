/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevZipCodeExpanderSM.h"

extern const char s_element[] __asm__("s_09848eec");
extern const char s_format[] __asm__("s_09848f04");
extern const char s_isUniqueReturnsS[] __asm__("s_09848f08");
extern const char s_expandZipCodeReturnsMLD[] __asm__("s_09848f88");
extern const char s_townIsUniqueMTown[] __asm__("s_09848f24");
extern const char s_requestStreetListLd[] __asm__("s_09848f40");
extern const char s_streetAlreadyInLDOrLIMNotUsedLd[] __asm__("s_09848f5c");
extern const char s_townIsNotUnique[] __asm__("s_09848fb4");
extern const char s_townUniqueButStreetAlreadyInLDOrLIMNotUsedLd[] __asm__("s_09848fc8");
extern const char s_streetIsUniqueMStreet[] __asm__("s_09849004");
extern const char s_streetIsNotUnique[] __asm__("s_09849024");
extern const char s_receivedProcessValueListGetInInvalidState[] __asm__("s_0984903c");
extern const CHBTraceInfo traceNavigationTopicZipCodeExpander __asm__("d_09d0f7d0");
extern const CHBTraceInfo traceTopicZipCodeExpanderIsUnique __asm__("d_09d0f7c4");

int CGNavDevZipCodeExpanderSM::isUnique(const CGNavDevValueList *values, CHBString &text)
{
    CHBTrace trace(&traceTopicZipCodeExpanderIsUnique);
    int isUnique = 0;
    int index = 0;
    int i;
    for (i = 0; i < values->m_texts.count(); i++) {
        if (trace.isEnabled(64)) {
            const int count = values->m_texts.size();
            const char *element = values->m_texts.at(i).c_str();
            const int attribute = values->m_attributes.at(i);
            trace.debug(s_element, i, count, element, attribute);
        }
    }
    const int hasPrevious = (values->m_flags & 0x40) > 0;
    const int hasNext = (values->m_flags & 0x20) > 0;
    if (values->m_texts.count() == 1) {
        index = 0;
        isUnique = 1;
    } else {
        int matches = 0;
        for (i = 0; i < values->m_texts.count(); i++) {
            if (values->m_texts.at(i).find(s_format) == values->m_texts.at(i).end()) {
                matches++;
                if (matches == 1)
                    index = i;
            }
        }
        isUnique = 0;
        if (matches == 1) {
            if (!hasPrevious) {
                if (!hasNext)
                    isUnique = 1;
            }
        }
    }
    if (isUnique)
        text = values->m_texts.at(index);
    if (trace.isEnabled(64))
        trace.debug(s_isUniqueReturnsS, isUnique, text.c_str());
    return isUnique;
}

inline void CGNavDevZipCodeExpanderSM::reportResult(CHBTrace &trace)
{
    if (trace.isEnabled(64))
        trace.debug(s_expandZipCodeReturnsMLD, m_location.toString().c_str(), m_isNavigable, m_isStreetUnique ^ 1, m_isTownUnique ^ 1);
    controller()->responseLI_ExpandZipCodeResult(0, m_location, m_isNavigable, m_isStreetUnique ^ 1, m_isTownUnique ^ 1);
    setState(STATE_IDLE);
}

void CGNavDevZipCodeExpanderSM::processValueListGet(CGNavDevValueListGet *command)
{
    CHBTrace trace(&traceNavigationTopicZipCodeExpander);
    if (state() == STATE_GETTING_TOWN_LIST) {
        if (isUnique(command->result(), m_town)) {
            if (trace.isEnabled(64))
                trace.debug(s_townIsUniqueMTown, m_town.c_str());
            m_isTownUnique = 1;
            m_location.setTown(m_town);
            m_isNavigable = (command->result()->m_attributes.at(0) & 0x80) > 0;
            CNavLocation reduced(m_location);
            if (!reduced.containsId(NAV_LD_STREET) && m_usesStreets == 1) {
                reduced.setStreet(CHBString());
                if (trace.isEnabled(64))
                    trace.debug(s_requestStreetListLd, reduced.toString().c_str());
                m_valueListGet.set(reduced, 1, 1, 20);
                controller()->enqueueCommand(m_valueListGet, 0);
                setState(STATE_GETTING_STREET_LIST);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_streetAlreadyInLDOrLIMNotUsedLd, reduced.toString().c_str());
                m_isStreetUnique = 1;
                reportResult(trace);
            }
        } else {
            CNavLocation reduced(m_location);
            if (!reduced.containsId(NAV_LD_STREET) && m_usesStreets == 1) {
                if (trace.isEnabled(64))
                    trace.debug(s_townIsNotUnique);
                m_isTownUnique = 0;
                reduced.setStreet(CHBString());
                m_valueListGet.set(reduced, 1, 1, 20);
                if (trace.isEnabled(64))
                    trace.debug(s_requestStreetListLd, reduced.toString().c_str());
                controller()->enqueueCommand(m_valueListGet, 0);
                setState(STATE_GETTING_STREET_LIST);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_townUniqueButStreetAlreadyInLDOrLIMNotUsedLd, reduced.toString().c_str());
                m_isStreetUnique = 1;
                reportResult(trace);
            }
        }
        return;
    }
    if (state() == STATE_GETTING_STREET_LIST) {
        if (isUnique(command->result(), m_street)) {
            if (trace.isEnabled(64))
                trace.debug(s_streetIsUniqueMStreet, m_street.c_str());
            m_isStreetUnique = 1;
            m_location.setStreet(m_street);
            m_isNavigable = (command->result()->m_attributes.at(0) & 0x80) > 0;
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_streetIsNotUnique);
            m_isStreetUnique = 0;
        }
        reportResult(trace);
        return;
    }
    trace.error(s_receivedProcessValueListGetInInvalidState);
}
