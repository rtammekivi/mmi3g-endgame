/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 */
#include "CHBMOSTBlockReply.h"

extern const unsigned char s_invalidFunction __asm__("d_093d74f9");
extern const unsigned char s_invalidLength __asm__("d_093d74f8");

void CHBMOSTVersionBlock::replyVersion(const CHBMOSTRequest &request)
{
    bool isGet = request.m_data.m_header.operation() == OPERATION_GET;
    bool isEmpty = false;
    if (request.m_data.m_header.length() == 0 && request.m_data.m_stream.size() == 0)
        isEmpty = true;
    CHBMOSTRequest *reply = CHBMOSTRequest::create(request.m_data);
    reply->m_data.resetTransfer();
    reply->m_data.m_stream.clear();
    if (isGet && isEmpty) {
        if (m_ownVersion[0]) {
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(m_ownVersion[0]);
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(m_ownVersion[1]);
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(m_ownVersion[2]);
        } else {
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(m_version[0]);
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(m_version[1]);
            static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(m_version[2]);
        }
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
            ->write(s_invalidFunction)
            .write(reply->m_data.m_header.operation());
        reply->m_data.m_header.setOperation(operation);
    } else {
        reply->m_data.m_header.setOperation(OPERATION_ERROR);
        reply->m_data.m_header.setLength(1);
        static_cast<CHBMOSTBlockOutput *>(&reply->m_data.m_stream)->write(s_invalidLength);
    }
    reply->m_data.m_header.setInstanceId(m_instanceId);
    reply->m_data.m_header.setFblockId(m_fblockId);
    reply->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(request.senderQueue(), 0));
}
