#ifndef CRBDIAGBLOCK_H
#define CRBDIAGBLOCK_H

#pragma interface

class CDiagParameters;

class CRBDiagExecInfo {
public:
    CRBDiagExecInfo() __asm__("FUN_093b657c");
    virtual ~CRBDiagExecInfo();
    virtual CRBDiagExecInfo *clone() const;
    virtual int isCancelled();

    void copy(CRBDiagExecInfo *source) __asm__("FUN_093aa838");

private:
    int m_4[65];
};

class CRBDiagValues {
public:
    virtual ~CRBDiagValues();
    virtual CRBDiagValues *clone() const;
    virtual const char *getText() const;
};

class CRBDiagBlock {
public:
    CRBDiagBlock(const char *name, int kind, const char *processor);
    virtual ~CRBDiagBlock();
    virtual int dispatch(CRBDiagExecInfo *execInfo, CRBDiagValues *values);
    virtual void unused3();
    virtual const char *getOutputName(int output) const;
    virtual const char *getName() const;
    virtual const char *getInputName(int input) const;
    virtual void unused7();
    virtual void addOutput(int output);

    void sendOutput(int output, CRBDiagExecInfo *target, CRBDiagExecInfo *source, CRBDiagValues *values)
        __asm__("FUN_093a661c");

protected:
    CRBDiagBlock();

private:
    int m_4[9];
};

#endif
