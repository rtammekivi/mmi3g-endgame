/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN12CHBParaUByteC1EiPKv=0x0809ca50 _ZN13CHBParaUShortC1EiPKv=0x0809cc98 */
typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

class CHBParameter {
    int m_0[6];
};

class CHBParaUByte : public CHBParameter {
public:
    CHBParaUByte(int value, const void *range);
};

class CHBParaUShort : public CHBParameter {
public:
    CHBParaUShort(int value, const void *range);
};

class CHBParameterList {
public:
    void append(CHBParameter *parameter) __asm__("FUN_0809e178");

private:
    int m_0[5];
};

struct CHBMethodSession {
    int m_0;
    CHBParameterList m_parameters;
    CHBParameterList m_resultParameters;
    CHBParameterList m_statusParameters;
};

class CHBMessageStream;

class CHBFunctionDynArrayDel {
public:
    void createParameters(CHBMethodSession *session) __asm__("FUN_0923f440");
    void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_092415b0");

private:
    void setError(long long handle, int error) __asm__("FUN_080ad630");
    void setErrorInfo(long long handle, const CHBMessageStream &info) __asm__("FUN_080ad5a8");
    void endSession(long long handle) __asm__("FUN_080ae940");
};

extern const char ushortRange[] __asm__("d_09a6b9f8");
extern const char positionRange[] __asm__("d_09a6b9a8");

void CHBFunctionDynArrayDel::createParameters(CHBMethodSession *session)
{
    if (session) {
        CHBParaUShort *sender = new CHBParaUShort(0, ushortRange);
        session->m_parameters.append(sender);
        CHBParaUShort *function = new CHBParaUShort(0, ushortRange);
        session->m_parameters.append(function);
        CHBParaUShort *tag = new CHBParaUShort(0, ushortRange);
        session->m_parameters.append(tag);
        CHBParaUByte *count = new CHBParaUByte(0, positionRange);
        session->m_parameters.append(count);
        session->m_statusParameters.append(tag);
        session->m_statusParameters.append(count);
        session->m_statusParameters.append(function);
        session->m_statusParameters.append(sender);
        session->m_resultParameters.append(tag);
        session->m_resultParameters.append(count);
        session->m_resultParameters.append(function);
        session->m_resultParameters.append(sender);
    }
}

void CHBFunctionDynArrayDel::sendErrorAck(long long handle, int code, const CHBMessageStream &info)
{
    setError(handle, code);
    setErrorInfo(handle, info);
    endSession(handle);
}
