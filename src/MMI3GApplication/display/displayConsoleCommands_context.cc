/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CContextElementsDefinitionListC1Ev=0x085e7224 _ZN30CContextElementsDefinitionListD1Ev=0x085e7244 _ZN26CContextElementsDefinitionC1Ev=0x085e720c _ZN16CContextElementsD1Ev=0x085e71e4 */
#include "CDisplayable.h"
#include "CHBTrace.h"

struct CConsoleCommand;
struct CConsoleArg;
void getArgInt(const CConsoleCommand *command, const CConsoleArg *argument, int *value) __asm__("FUN_0807c07c");

enum { LAST_RESERVED_CONTEXT = 100 };

class CContextElements {
public:
    ~CContextElements();
    void append(const DisplayableID &id) __asm__("FUN_085e7904");

private:
    int m_0[4];
};

struct CContextElementsDefinition {
    CContextElementsDefinition();

    int m_id;
    CContextElements m_elements;
};

class CContextElementsDefinitionList {
public:
    CContextElementsDefinitionList();
    ~CContextElementsDefinitionList();
    void append(const CContextElementsDefinition &definition) __asm__("FUN_085ec7b0");

private:
    int m_0[8];
};

class CSPHDisplayManagementProxy {
public:
    void requestDeclareContexts(const CContextElementsDefinitionList &definitions) __asm__("FUN_085f6044");
};

CSPHDisplayManagementProxy *getDisplayManagement() __asm__("FUN_085e6bc4");
int testDeclareContext() __asm__("FUN_085ec7cc");

extern const CConsoleCommand commandDeclare __asm__("d_09ce2060");
extern const CConsoleArg argumentContext __asm__("d_09ce2050");
extern const CConsoleArg argumentElement1 __asm__("d_09ce2040");
extern const CConsoleArg argumentElement2 __asm__("d_09ce2030");
extern const CConsoleArg argumentElement3 __asm__("d_09ce2020");
extern const CConsoleArg argumentElement4 __asm__("d_09ce2010");
extern const CHBTraceInfo traceTestDeclareContext __asm__("d_09ce22d4");
extern const char sAddingDisplayable[] __asm__("s_0959710c");
extern const char sDefiningContext[] __asm__("s_09597130");
extern const char sCannotDefine[] __asm__("s_09597144");
extern const char sReserved[] __asm__("s_09597190");

int testDeclareContext()
{
    CHBTrace trace(&traceTestDeclareContext);
    CSPHDisplayManagementProxy *proxy = getDisplayManagement();
    int context = LAST_RESERVED_CONTEXT + 1;
    int element1 = -1;
    int element2 = -1;
    int element3 = -1;
    int element4 = -1;
    getArgInt(&commandDeclare, &argumentContext, &context);
    getArgInt(&commandDeclare, &argumentElement1, &element1);
    getArgInt(&commandDeclare, &argumentElement2, &element2);
    getArgInt(&commandDeclare, &argumentElement3, &element3);
    getArgInt(&commandDeclare, &argumentElement4, &element4);
    if (context > LAST_RESERVED_CONTEXT) {
        bool hasElements = false;
        CContextElementsDefinitionList definitions;
        CContextElementsDefinition definition;
        definition.m_id = context;
        if ((unsigned)element1 < DISPLAYABLE_LAST_ELEMENT) {
            definition.m_elements.append(DisplayableID(element1));
            hasElements = true;
            trace.info(sAddingDisplayable, element1);
        }
        if ((unsigned)element2 < DISPLAYABLE_LAST_ELEMENT) {
            definition.m_elements.append(DisplayableID(element2));
            hasElements = true;
            trace.info(sAddingDisplayable, element2);
        }
        if ((unsigned)element3 < DISPLAYABLE_LAST_ELEMENT) {
            definition.m_elements.append(DisplayableID(element3));
            hasElements = true;
            trace.info(sAddingDisplayable, element3);
        }
        if ((unsigned)element4 < DISPLAYABLE_LAST_ELEMENT) {
            definition.m_elements.append(DisplayableID(element4));
            hasElements = true;
            trace.info(sAddingDisplayable, element4);
        }
        definitions.append(definition);
        if (proxy && hasElements) {
            trace.info(sDefiningContext, context);
            proxy->requestDeclareContexts(definitions);
            return 0;
        }
        trace.error(sCannotDefine, context);
    } else {
        trace.error(sReserved);
    }
    return -1;
}
