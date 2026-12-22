/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostFunctionMapC1Ev=0x0808f360 _ZN16CMostFunctionMapD1Ev=0x0808f138 _ZN19CMostFunctionIdListC1Ei=0x0806b5d4 _ZN19CMostFunctionIdListD1Ev=0x080624a4 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 */
#include "CHBMOSTBlockReply.h"

extern const unsigned short s_functionIdsKey __asm__("d_093d74fe");
extern const unsigned short s_notificationKey __asm__("d_093d74fc");
extern const unsigned short s_versionKey __asm__("d_093d74fa");
extern const unsigned char s_invalidOperation __asm__("d_093d74f9");
extern const unsigned char s_invalidSize __asm__("d_093d74f8");

class CMostFunction;

struct CMostFunctionEntry {
    unsigned short m_key;
    CMostFunction *m_function;
};

class CMostFunctionMap {
public:
    CMostFunctionMap();
    ~CMostFunctionMap();
    CMostFunctionMap &operator=(const CMostFunctionMap &other) __asm__("FUN_08091600");

    int count() const { return m_count; }

    int find(const unsigned short &key) const __asm__("FUN_0808ffc0");
    int insert(const unsigned short &key, CMostFunction *const &function) __asm__("FUN_080914c4");
    const CMostFunctionEntry &operator[](int index) const __asm__("FUN_0808ef18");

private:
    int m_count;
    int m_4[6];
};

class CMostFunctionIdList {
public:
    CMostFunctionIdList(int size);
    ~CMostFunctionIdList();

    int count() const { return m_count; }

    void append(const unsigned short &id) __asm__("FUN_08064768");
    const unsigned short &operator[](int index) const __asm__("FUN_0806b67c");

private:
    int m_count;
    int m_4[3];
};

class CHBMOSTFunctionListBlock {
public:
    void replyFunctions(const CHBMOSTRequest &request) __asm__("FUN_08091630");

private:
    int m_0;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    int m_8[6];
    CMostFunctionMap m_functions;
    int m_60[23];
    int m_hidesBlockFunctions;
    int m_156[3];
    int m_hasVersion;
};

void CHBMOSTFunctionListBlock::replyFunctions(const CHBMOSTRequest &request)
{
    bool isGet = request.m_data.m_header.operation() == OPERATION_GET;
    bool isEmpty = false;
    if (request.m_data.m_header.length() == 0 && request.m_data.m_stream.size() == 0)
        isEmpty = true;
    CHBMOSTRequest *reply = CHBMOSTRequest::create(request.m_data);
    reply->m_data.resetTransfer();
    CHBMOSTBlockStream *data = &reply->m_data.m_stream;
    data->clear();
    if (isGet && isEmpty) {
        int i;
        int last = 0;
        CMostFunctionMap functions;
        functions = m_functions;
        if (functions.find(s_functionIdsKey) == -1 && !m_hidesBlockFunctions)
            functions.insert(s_functionIdsKey, 0);
        if (functions.find(s_notificationKey) == -1 && !m_hidesBlockFunctions)
            functions.insert(s_notificationKey, 0);
        if (functions.find(s_versionKey) == -1 && m_hasVersion)
            functions.insert(s_versionKey, 0);
        CMostFunctionIdList ids(functions.count() * 2);
        for (i = 0; i < functions.count(); i++) {
            if (functions[i].m_key == last + 1) {
                last = functions[i].m_key;
            } else {
                ids.append(last + 1);
                ids.append(functions[i].m_key);
                last = functions[i].m_key;
            }
        }
        if (last != 4095)
            ids.append(last + 1);
        unsigned char rest = 0;
        int isAligned = 1;
        data->reserve(ids.count() * 2);
        for (i = 0; i < ids.count(); i++) {
            if (isAligned) {
                static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(ids[i] >> 4);
                rest = ids[i] << 4;
                isAligned = 0;
            } else {
                static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(rest | (ids[i] >> 8 & 15));
                static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(ids[i]);
                isAligned = 1;
            }
        }
        if (!isAligned)
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(rest);
        reply->m_data.m_header.setOperation(OPERATION_STATUS);
        reply->m_data.m_header.setLength(reply->m_data.m_stream.size());
    } else if (!isGet) {
        int operation = OPERATION_ERROR;
        switch (request.m_data.m_header.operation()) {
        case 6:
        case 7:
        case 8: {
            operation = OPERATION_ERRORACK;
            unsigned char high = 0xff;
            unsigned char low = 0xff;
            CHBMOSTBlockStream *input = const_cast<CHBMOSTBlockStream *>(&request.m_data.m_stream);
            input->rewind();
            input->readByte(high);
            input->readByte(low);
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(high);
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(low);
            break;
        }
        }
        if (operation == OPERATION_ERROR)
            reply->m_data.m_header.setLength(2);
        else
            reply->m_data.m_header.setLength(4);
        static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)
            ->write(s_invalidOperation)
            .write(reply->m_data.m_header.operation());
        reply->m_data.m_header.setOperation(operation);
    } else {
        reply->m_data.m_header.setOperation(OPERATION_ERROR);
        reply->m_data.m_header.setLength(1);
        static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(s_invalidSize);
    }
    reply->m_data.m_header.setInstanceId(m_instanceId);
    reply->m_data.m_header.setFblockId(m_fblockId);
    reply->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(request.senderQueue(), 0));
}
