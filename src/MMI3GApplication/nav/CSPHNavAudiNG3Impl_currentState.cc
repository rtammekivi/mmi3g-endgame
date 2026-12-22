/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationD1Ev=0x080ff20c _ZN23CSelectionCriterionListC1Ev=0x08073e7c _ZN23CSelectionCriterionListD1Ev=0x0804d504 _ZN22CTransformDescriptionsC1Ev=0x085cfef0 _ZN22CTransformDescriptionsD1Ev=0x0855e270 _ZN17CHmiCriterionListC1Ev=0x08099b5c _ZN17CHmiCriterionListD1Ev=0x080728e0 */
#include "CSPHNavAudiNG3Impl.h"

int completeLocation(CLocation &location, const CLocation &detail) __asm__("FUN_085a1420");
void prependLocation(CLocation &location, const CLocation &source) __asm__("FUN_085a148c");
void convertLocation(const CLocation &from, CTransformDescription &to) __asm__("FUN_085ce040");
void convertCriteria(const CSelectionCriterionList &from, CHmiCriterionList &to) __asm__("FUN_085cd71c");

extern const CHBTraceInfo traceCurrentState __asm__("d_09ce0a08");
extern const char sSeparator[] __asm__("d_0956645c");
extern const char sCriterion[] __asm__("d_09566460");
extern const char sResponseLiCurrentState[] __asm__("s_09566464");
extern const char sLocation[] __asm__("s_09565748");
extern const char sDetail[] __asm__("s_09565750");
extern const char sGuidable[] __asm__("s_09565758");

enum { LispSpeller = 0, PoiSpeller = 1 };

enum {
    LocationStreet = 1,
    LocationTownRefinement = 2,
    LocationTown = 6,
    LocationNavID = 121,
    LocationTownCenter = 263
};

void CSPHNavAudiNG3Impl::sendLiState(int speller, int isChanged, const CHBString &town, int isInitial,
                                     const CLocation &initialDetail, const CLocation &initialLocation,
                                     const CLocation &guidable)
{
    int isValid = 1;
    int isRefinementRequired = 0;
    CLocation location;
    CLocation detail;
    int isValidDestination = 0;
    int isStreetListAvailable = 0;
    int isTownListAvailable = 0;
    CSelectionCriterionList criteria;
    int returnCode = 0;
    CTransformDescriptions descriptions;
    CHmiCriterionList hmiCriteria;
    switch (speller) {
    case LispSpeller:
        if (!(m_device->getRefinementRequired(isRefinementRequired) && isValid))
            isValid = 0;
        if (m_device->getLocation(location))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getValidDestination(isValidDestination))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getStreetListAvailable(isStreetListAvailable))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getTownListAvailable(isTownListAvailable))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getCriteria(criteria))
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
        if (!(m_device->getPoiContext(location) && isValid))
            isValid = 0;
        if (m_device->getPoiDetail(detail))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getPoiValidDestination(isValidDestination))
            isValid &= 1;
        else
            isValid = 0;
        if (m_device->getPoiReturnCode(returnCode))
            isValid &= 1;
        else
            isValid = 0;
        break;
    }
    if (isValid) {
        if (isInitial) {
            detail = initialDetail;
            prependLocation(location, initialLocation);
        }
        if (!completeLocation(location, detail))
            completeLocation(location, guidable);
        if (town.length() != 0 && !location.contains(LocationTownRefinement)) {
            int index = location.indexOf(LocationTown);
            if (index <= -1)
                index = location.indexOf(LocationTownCenter);
            if (index <= -1)
                index = location.indexOf(LocationStreet);
            if (index >= 0)
                location.insert(index + 1, LocationTownRefinement, town);
        }
        if (detail.has(LocationNavID))
            m_detail = detail;
        if (isValidDestination) if (isChanged)
            setUpdateLiCurrentState(1);
        if (m_speller)
            m_speller->setGuidable(guidable);
        m_currentDescription = descriptions;
        convertLocation(location, descriptions.m_location);
        convertLocation(detail, descriptions.m_detail);
        convertLocation(guidable, descriptions.m_guidable);
        convertCriteria(criteria, hmiCriteria);
        updateLiCurrentState(isRefinementRequired, descriptions, isValidDestination, isStreetListAvailable,
                             isTownListAvailable, hmiCriteria, returnCode);
        CHBTrace trace(&traceCurrentState);
        if (trace.isEnabled(8)) {
            short count = criteria.count();
            CHBString list;
            CHBString item;
            CHBString separator(sSeparator);
            for (short i = 0; i < count; i++) {
                if (i != 0)
                    list.append(separator);
                item.format(sCriterion, criteria.at(i));
                list.append(item);
            }
            if (trace.isEnabled(64))
                trace.debug(sResponseLiCurrentState, isRefinementRequired, isValidDestination, isStreetListAvailable,
                            isTownListAvailable, list.c_str(), returnCode);
            if (trace.isEnabled(64))
                trace.debug(sLocation, location.toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(sDetail, detail.toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(sGuidable, guidable.toString().c_str());
        }
    }
}
