#include "CContainer.h"
#include "CTrace.h"

class CConfigLogger {
public:
    static void print(const char *fmt, ...) __asm__("FUN_0806b034");
};

CContainer *rootObject() __asm__("FUN_08048abc");
extern CClassInfo errorObjectClass __asm__("d_0809ac8c");

class CCommandProcessor : public CIOSObject {
public:
    CCommandProcessor(int id);
    int processOperation(int *t) __asm__("FUN_08069b80");
};

class COperator : public CIOSObject {
public:
    COperator(int id, const char *name, const char *b, const char *c);
    virtual int addOperand(CIOSObject *o) __asm__("FUN_08088c38");
    virtual void addOperator(int op) __asm__("FUN_08088c20");
};

int CCommandProcessor::processOperation(int *t)
{
    CContainer *root = rootObject();
    COperator *op = (COperator *)root->member(t[1]);
    if (op->cast(&errorObjectClass) != 0) {
        CConfigLogger::print("ERROR ! processAddOperation: id: 0x%lx not found\n", t[1]);
        debugErr("CCommandProcessor: processAddOperation failed with unknown id (%08x)\n", t[1]);
        return -1;
    }
    for (int i = 0; i < t[3]; i++)
        op->addOperand(root->member(t[4 + i]));
    op->addOperator(t[2]);
    CConfigLogger::print("processAddOperation, operator: 0x%lx, Op-Type: 0x%lx, NumOperands: %d\n", t[1], t[2], t[3]);
    return -1;
}
