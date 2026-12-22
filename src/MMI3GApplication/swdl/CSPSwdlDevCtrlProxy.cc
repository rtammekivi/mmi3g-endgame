/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
/* asmtree-syms: */
#include "CSPSwdlDevCtrlProxy.h"

extern const CSPSwdlReplyMap s_replyMap __asm__("d_09ce51c0");

void CSPSwdlDevCtrlProxy::handleMessage(const CSPSwdlDevCtrlNotification &message)
{
    unsigned id = message.m_id;
    unsigned request = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_state = message.state();
                break;
            case 0xc0000003:
                m_mode = message.mode();
                break;
            case 0xc0000004:
                m_source = message.source();
                break;
            case 0xc0000002:
                m_progress = message.progress();
                break;
            case 0xc0000001:
                m_devices = message.data().m_devices;
                break;
            case 0xc0000005:
                m_modules = message.data().m_modules;
                break;
            case 0xc0000007:
                m_step = message.step();
                break;
            case 0xc0000006:
                m_error = message.error();
                break;
            case 0xc0000008:
                m_media = message.media();
                break;
            case 0xc0000009:
                m_result = message.result();
                break;
            case 0xc000000a:
                m_phase = message.phase();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_names = message.data().m_names;
                break;
            case 0x80000001:
                m_types = message.data().m_types;
                m_flags = message.data().m_flags;
                m_number = message.data().m_number;
                break;
            case 0x80000002:
                m_blockSize = message.data().blockSize();
                m_number = message.data().m_number;
                m_isLame = message.data().m_isLame;
                break;
            case 0x80000003:
                m_moduleVersions = message.data().m_moduleVersions;
                m_number = message.data().m_number;
                m_isLame = message.data().m_isLame;
                break;
            case 0x80000004:
                m_moduleNames = message.data().m_moduleNames;
                m_number = message.data().m_number;
                m_isLame = message.data().m_isLame;
                break;
            case 0x80000005:
                m_code = message.data().m_code;
                break;
            case 0x80000006:
                m_kind = message.data().m_kind;
                break;
            case 0x80000007:
                m_name = message.data().m_name;
                break;
            case 0x80000008:
                m_code = message.data().m_code;
                break;
            case 0x80000009:
                m_action = message.data().m_action;
                break;
            case 0x8000000a:
                m_path = message.data().m_path;
                break;
            case 0x8000000b: {
                const CSwdlDevCtrlData &data = message.data();
                m_position = data.position();
                m_size = data.size();
                m_types = data.m_types;
                m_moduleSizes = data.m_moduleSizes;
                m_moduleChecksums = data.m_moduleChecksums;
                break;
            }
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = s_replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}
