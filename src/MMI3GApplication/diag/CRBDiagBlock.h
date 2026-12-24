#ifndef CRBDIAGBLOCK_H
#define CRBDIAGBLOCK_H

#pragma interface

#include "CDiagParameters.h"
#include "CHBString.h"

class CRBDiagExecInfo;
class CRBDiagBlock;
class CRBDiagBlockFactory;

void diagError(int line, const char *text) __asm__("FUN_08fd45e0");
CDiagParameters *createParameters(const CDiagDataBlocks *blocks, int override) __asm__("FUN_08fd6fa4");

class CRBDiagLowerLayer {
public:
    virtual ~CRBDiagLowerLayer();
    virtual int submitResponse(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code);
    virtual int submitReady(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code);
    virtual int submitDenial(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code);
    virtual int submitError(CRBDiagExecInfo *execInfo);
};

class CRBDiagServiceKey {
public:
    CRBDiagServiceKey();
    CRBDiagServiceKey(const CRBDiagServiceKey &other);
    ~CRBDiagServiceKey();
    CRBDiagServiceKey &operator=(const CRBDiagServiceKey &other) __asm__("FUN_093aa7f8");
    void append(CRBDiagLowerLayer *const &layer) __asm__("FUN_08fd95b0");

private:
    int m_0[4];
};

class CRBDiagExecInfo {
public:
    enum { NoFunction = 255, NoCode = 254 };

    CRBDiagExecInfo();
    CRBDiagExecInfo(CDiagParameter target, const CRBDiagServiceKey &key, int function);
    CRBDiagExecInfo(const CRBDiagExecInfo &other);
    virtual ~CRBDiagExecInfo();
    virtual CRBDiagExecInfo *clone() const;
    virtual int isCancelled();

    int copy(CRBDiagExecInfo *source) __asm__("FUN_093aa838");
    CRBDiagLowerLayer *lowerLayer() __asm__("FUN_093b6630");
    CRBDiagLowerLayer *popLowerLayer() __asm__("FUN_093b0898");
    CDiagParameters head() const __asm__("FUN_093b0790");
    CDiagParameters tail() const __asm__("FUN_08fd9168");
    CRBDiagServiceKey key() const __asm__("FUN_093b0824");
    void setChannel(unsigned char channel) __asm__("FUN_093b0f8c");
    int function() const __asm__("FUN_093ae948");
    int code() const __asm__("FUN_093ae95e");
    const CDiagParameter &target() const { return m_target; }
    void setHead(CDiagParameters values) { m_head = values; }
    void setTail(CDiagParameters values) { m_tail = values; }

private:
    CDiagParameter m_target;
    CDiagParameters m_head;
    CDiagParameters m_tail;
    int m_140[5];
};

class CRBDiagConnection {
public:
    CRBDiagConnection(CRBDiagBlock *target, int input, int channel, CDiagParameters *values);
    ~CRBDiagConnection();
    CDiagParameters *values() const __asm__("FUN_093a5ec0");
    CRBDiagBlock *block() const __asm__("FUN_093a55a4");

private:
    int m_0[5];
};

class CRBDiagInput {
public:
    CRBDiagInput(CRBDiagExecInfo *execInfo, const CRBDiagConnection &connection, CDiagParameters *values);
    ~CRBDiagInput();
    unsigned short function() const { return functionId(); }
    int functionId() const __asm__("FUN_093a5eac");
    int channel() const __asm__("FUN_093aaa08");
    CRBDiagExecInfo *execInfo() const __asm__("FUN_093a55b4");
    CDiagParameters *values() const __asm__("FUN_093a55c4");

private:
    int m_0[7];
};

class CRBDiagInputRef {
public:
    CRBDiagInputRef(CRBDiagInput *input);
    CRBDiagInput *operator->() const { return m_input; }

    CRBDiagInput *m_input;
};

class CRBDiagConnectionList {
public:
    int count() const { return m_count; }
    const CRBDiagConnection &at(int index) const __asm__("FUN_093a6064");

private:
    int m_count;
};

class CRBDiagConnections {
public:
    CRBDiagConnections();
    const CRBDiagConnectionList &list() const __asm__("FUN_093a5ed0");
    int add(const CRBDiagConnection &connection) __asm__("FUN_093a6388");

private:
    int m_0[8];
};

class CRBDiagOutputs {
public:
    CRBDiagOutputs();
    enum { NotFound = 0xffff };

    struct Entry {
        unsigned char m_output;
        CRBDiagConnections *m_connections;
    };

    int find(const unsigned char &output) const __asm__("FUN_093a65d8");
    Entry &at(int index) __asm__("FUN_093a6050");
    int insert(const unsigned char &output, CRBDiagConnections *const &connections) __asm__("FUN_093a6b30");

private:
    int m_0[7];
};

class CRBDiagBlock {
public:
    enum { ResultNone, ResultOutput, ResultError };
    enum { NoOutput = 0xffff, OutputFailed = 0xfffe };

    CRBDiagBlock(const char *name, int kind, const char *processor);
    virtual ~CRBDiagBlock();
    virtual int inputId(const char *name) const;
    virtual int outputId(const char *name) const;
    virtual const char *functionName(int function) const;
    virtual const char *typeName() const;
    virtual int dispatch(CRBDiagInput *input, CDiagParameters **result);
    virtual void onConnect(int function, int channel, CDiagParameters *values);
    virtual void addOutput(int output);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    CHBString fullName() const __asm__("FUN_093a5ef0");
    const char *name() const __asm__("FUN_093b6658");
    int process(CRBDiagInput *input, CRBDiagBlockFactory *factory) __asm__("FUN_093a6788");
    int connect(int output, CRBDiagBlock *target, int function, int channel, CDiagParameters *connectionValues,
                CDiagParameters *values) __asm__("FUN_093a6b6c");
    void sendOutput(int output, CRBDiagBlockFactory *factory, CRBDiagExecInfo *execInfo, CDiagParameters *values)
        __asm__("FUN_093a661c");

protected:
    CRBDiagBlock();
    int error(int line, const char *text) const __asm__("FUN_093ac6a0");
    int noLowerLayer(int line, const char *text) const __asm__("FUN_093ac750");

private:
    CHBString m_name;
    CHBString m_processor;
    CRBDiagOutputs m_outputs;
};

#endif
