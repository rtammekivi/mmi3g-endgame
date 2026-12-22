/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CPoiValueListC1Ev=0x08574c50 _ZN13CPoiValueListD1Ev=0x08574bf8 */
#include "CSPHNavAudiNG3Impl.h"

int getPoiIconCategory(const int &category) __asm__("FUN_085a12ac");
void getCategoryOrder(const CLocation &location, int &order, CHBString &format, int alphabetic) __asm__("FUN_085a11b4");

extern const CHBTraceInfo traceValueList __asm__("d_09ce0a08");
extern const char sResponseLiValueList[] __asm__("s_095668e8");
extern const char sValue[] __asm__("s_09565fac");

enum { LispSpeller = 0, PoiSpeller = 1 };

void CSPHNavAudiNG3Impl::sendLispValueList(int speller)
{
    CPoiValueList values;
    int isValid = 1;
    int count = 0;
    switch (speller) {
    case LispSpeller: {
        int returnCode;
        if (!(m_device->getLispReturnCode(returnCode) && isValid))
            isValid = 0;
        const CSpellerValueList &list = m_device->lispValues();
        if (m_device->lispValuesStatus() == 2)
            isValid &= 1;
        else
            isValid = 0;
        int status = m_device->lispCountStatus();
        count = m_device->lispCount();
        if (status == 2)
            isValid &= 1;
        else
            isValid = 0;
        list.read(values);
        if (int isReset = (status != 2) | (returnCode != 0)) {
            isValid = 1;
            count = 0;
            values = CPoiValueList();
        }
        break;
    }
    case PoiSpeller: {
        int returnCode;
        isValid = m_device->getPoiReturnCode(returnCode);
        const CSpellerValueList &list = m_device->poiValues();
        if (m_device->poiValuesStatus() == 2)
            isValid &= 1;
        else
            isValid = 0;
        int status = m_device->poiCountStatus();
        count = m_device->poiCount();
        if (status == 2)
            isValid &= 1;
        else
            isValid = 0;
        list.read(values);
        if (isValid && returnCode) {
            count = 0;
            values = CPoiValueList();
            isValid = 1;
        }
        int contextStatus = m_device->poiContextStatus();
        const CLocation &context = m_device->poiContext();
        int category = 0;
        CHBString format(0);
        if (contextStatus == 2)
            getCategoryOrder(context, category, format, 0);
        for (unsigned short i = 0; i < values.count(); i++) {
            if (category > 0) {
                values.at(i).m_category = category;
            } else {
                int icon = getPoiIconCategory(values.at(i).m_category);
                if (icon > 0)
                    values.at(i).m_category = icon;
            }
        }
        break;
    }
    }
    if (isValid) {
        updateLispValues(values, count);
        if (speller == PoiSpeller)
            m_poiNotifier.onValueList();
        CHBTrace trace(&traceValueList);
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sResponseLiValueList, count);
            for (unsigned short i = 0; i < values.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sValue, i + 1, values.count(), values.at(i).toString().c_str());
            }
        }
    }
}
