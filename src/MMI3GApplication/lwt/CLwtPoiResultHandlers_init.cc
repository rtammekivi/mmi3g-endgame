/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: atexit=0x0804bfac __tcf_0=0x08f1c97c __tcf_1=0x08f1c998 __tcf_2=0x08f1c9b4 __tcf_3=0x08f1c9d0 _ZGVZ24initLwtPoiResultHandlersvE10listResult=0x09d5e8a4 _ZGVZ24initLwtPoiResultHandlersvE11spellResult=0x09d5e89c _ZGVZ24initLwtPoiResultHandlersvE12amountResult=0x09d5e88c _ZGVZ24initLwtPoiResultHandlersvE12detailResult=0x09d5e894 _ZN18CLwtPoiSpellResultC1Ev=0x08f25614 _ZN18CLwtPoiSpellResultD1Ev=0x08f2563c _ZN19CLwtPoiAmountResultC1Ev=0x08f254a4 _ZN19CLwtPoiAmountResultD1Ev=0x08f254cc _ZN19CLwtPoiDetailResultC1Ev=0x08f2504c _ZN19CLwtPoiDetailResultD1Ev=0x08f25090 _ZN23CLwtPoiSearchListResultC1Ev=0x08f25a9c _ZN23CLwtPoiSearchListResultD1Ev=0x08f25af4 _ZZ24initLwtPoiResultHandlersvE10listResult=0x09d5e8ac _ZZ24initLwtPoiResultHandlersvE11spellResult=0x09d60bc4 _ZZ24initLwtPoiResultHandlersvE12amountResult=0x09d651e8 _ZZ24initLwtPoiResultHandlersvE12detailResult=0x09d62370 */
#include "CLwtPoiResultHandlers.h"
#include "CLwtPoiDetailResult.h"
#include "CLwtPoiSearchListResult.h"
#include "CLwtPoiSpellResult.h"

void initLwtPoiResultHandlers() __asm__("FUN_08f1c9ec");

void initLwtPoiResultHandlers()
{
    static CLwtPoiSearchListResult listResult;
    static CLwtPoiSpellResult spellResult;
    static CLwtPoiDetailResult detailResult;
    static CLwtPoiAmountResult amountResult;
    CLwtPoiResultHandlers *handlers = getLwtPoiResultHandlers();
    handlers->setHandler(0, &listResult);
    handlers->setHandler(1, &spellResult);
    handlers->setHandler(2, &amountResult);
    handlers->setHandler(3, &detailResult);
}
