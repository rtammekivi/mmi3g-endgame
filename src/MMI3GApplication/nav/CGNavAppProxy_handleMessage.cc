/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGNavAppProxy13handleMessageERK20CGNavAppProxyMessage=0x08177da0 _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CGNavAppProxy.h"

extern const CHBProxyRequestMap requestMap __asm__("d_09a6dcfc");

void CGNavAppProxy::handleMessage(const CGNavAppProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned response = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000023:
                m_value0 = message.data().value0();
                break;
            case 0xc0000024:
                m_value4 = message.data().value4();
                break;
            case 0xc0000022:
                m_value8 = message.data().value8();
                break;
            case 0xc000002e:
                m_attribute12 = message.data().attribute12();
                break;
            case 0xc0000007:
                m_attribute36 = message.data().attribute36();
                break;
            case 0xc0000008:
                m_attribute60 = message.data().attribute60();
                break;
            case 0xc000001f:
                m_value72 = message.data().value72();
                break;
            case 0xc0000000:
                m_value76 = message.data().value76();
                break;
            case 0xc000002b:
                m_value80 = message.data().value80();
                break;
            case 0xc000002d:
                m_value84 = message.data().value84();
                break;
            case 0xc000002c:
                m_value88 = message.data().value88();
                break;
            case 0xc000002a:
                m_value92 = message.data().value92();
                break;
            case 0xc0000046:
                m_flag96 = message.data().flag96();
                break;
            case 0xc0000013:
                m_attribute100 = message.data().attribute100();
                break;
            case 0xc0000010:
                m_attribute116 = message.data().attribute116();
                break;
            case 0xc0000018:
                m_value148 = message.data().value148();
                break;
            case 0xc0000019:
                m_value152 = message.data().value152();
                break;
            case 0xc0000050:
                m_value156 = message.data().value156();
                break;
            case 0xc0000051:
                m_value160 = message.data().value160();
                break;
            case 0xc0000012:
                m_value164 = message.data().value164();
                break;
            case 0xc0000021:
                m_value168 = message.data().value168();
                break;
            case 0xc0000020:
                m_value172 = message.data().value172();
                break;
            case 0xc0000017:
                m_attribute176 = message.data().attribute176();
                break;
            case 0xc0000016:
                m_value180 = message.data().value180();
                break;
            case 0xc0000052:
                m_attribute184 = message.data().attribute184();
                break;
            case 0xc0000014:
                m_value192 = message.data().value192();
                break;
            case 0xc000001b:
                m_value196 = message.data().value196();
                break;
            case 0xc000001e:
                m_value200 = message.data().value200();
                break;
            case 0xc0000026:
                m_value204 = message.data().value204();
                break;
            case 0xc0000027:
                m_value208 = message.data().value208();
                break;
            case 0xc0000025:
                m_value212 = message.data().value212();
                break;
            case 0xc0000028:
                m_value216 = message.data().value216();
                break;
            case 0xc0000011:
                m_attribute220 = message.data().attribute220();
                break;
            case 0xc0000015:
                m_attribute224 = message.data().attribute224();
                break;
            case 0xc000001a:
                m_value312 = message.data().value312();
                break;
            case 0xc0000044:
                m_value316 = message.data().value316();
                break;
            case 0xc0000043:
                m_value320 = message.data().value320();
                break;
            case 0xc0000042:
                m_value324 = message.data().value324();
                break;
            case 0xc0000047:
                m_attribute328 = message.data().attribute328();
                break;
            case 0xc0000031:
                m_attribute464 = message.data().attribute464();
                break;
            case 0xc0000033:
                m_attribute468 = message.data().attribute468();
                break;
            case 0xc000003c:
                m_value500 = message.data().value500();
                break;
            case 0xc000003d:
                m_attribute504 = message.data().attribute504();
                break;
            case 0xc000002f:
                m_value536 = message.data().value536();
                break;
            case 0xc0000032:
                m_value540 = message.data().value540();
                break;
            case 0xc0000035:
                m_value544 = message.data().value544();
                break;
            case 0xc000003b:
                m_value548 = message.data().value548();
                break;
            case 0xc0000030:
                m_value552 = message.data().value552();
                break;
            case 0xc0000034:
                m_value556 = message.data().value556();
                break;
            case 0xc0000045:
                m_attribute560 = message.data().attribute560();
                break;
            case 0xc000003a:
                m_value660 = message.data().value660();
                break;
            case 0xc0000039:
                m_value664 = message.data().value664();
                break;
            case 0xc0000036:
                m_attribute668 = message.data().attribute668();
                break;
            case 0xc0000038:
                m_attribute672 = message.data().attribute672();
                break;
            case 0xc0000037:
                m_value760 = message.data().value760();
                break;
            case 0xc0000009:
                m_attribute764 = message.data().attribute764();
                break;
            case 0xc0000004:
                m_attribute900 = message.data().attribute900();
                break;
            case 0xc0000049:
                m_attribute904 = message.data().attribute904();
                break;
            case 0xc000005c:
                m_attribute928 = message.data().attribute928();
                break;
            case 0xc0000001:
                m_value1308 = message.data().value1308();
                break;
            case 0xc0000002:
                m_value1312 = message.data().value1312();
                break;
            case 0xc0000056:
                m_attribute1316 = message.data().attribute1316();
                break;
            case 0xc000000c:
                m_attribute1332 = message.data().attribute1332();
                break;
            case 0xc000005b:
                m_attribute1396 = message.data().attribute1396();
                break;
            case 0xc0000048:
                m_attribute1776 = message.data().attribute1776();
                break;
            case 0xc000005d:
                m_attribute1860 = message.data().attribute1860();
                break;
            case 0xc000000b:
                m_value2240 = message.data().value2240();
                break;
            case 0xc000000a:
                m_flag2244 = message.data().flag2244();
                break;
            case 0xc000000f:
                m_value2248 = message.data().value2248();
                break;
            case 0xc000000e:
                m_value2252 = message.data().value2252();
                break;
            case 0xc0000058:
                m_value2256 = message.data().value2256();
                break;
            case 0xc0000005:
                m_attribute2260 = message.data().attribute2260();
                break;
            case 0xc0000006:
                m_attribute2276 = message.data().attribute2276();
                break;
            case 0xc000004b:
                m_attribute2300 = message.data().attribute2300();
                break;
            case 0xc0000041:
                m_value2324 = message.data().value2324();
                break;
            case 0xc0000057:
                m_attribute2328 = message.data().attribute2328();
                break;
            case 0xc0000040:
                m_attribute2708 = message.data().attribute2708();
                break;
            case 0xc000005a:
                m_attribute2844 = message.data().attribute2844();
                break;
            case 0xc000004a:
                m_attribute3224 = message.data().attribute3224();
                break;
            case 0xc0000003:
                m_attribute3248 = message.data().attribute3248();
                break;
            case 0xc000000d:
                m_attribute3252 = message.data().attribute3252();
                break;
            case 0xc0000054:
                m_attribute3264 = message.data().attribute3264();
                break;
            case 0xc0000055:
                m_attribute3268 = message.data().attribute3268();
                break;
            case 0xc0000053:
                m_value3280 = message.data().value3280();
                break;
            case 0xc000003e:
                m_attribute3284 = message.data().attribute3284();
                break;
            case 0xc000003f:
                m_attribute3384 = message.data().attribute3384();
                break;
            case 0xc000004f:
                m_value3396 = message.data().value3396();
                break;
            case 0xc000004d:
                m_value3400 = message.data().value3400();
                break;
            case 0xc000004c:
                m_value3404 = message.data().value3404();
                break;
            case 0xc000004e:
                m_attribute3408 = message.data().attribute3408();
                break;
            case 0xc000001c:
                m_attribute3956 = message.data().attribute3956();
                break;
            case 0xc0000059:
                m_attribute3976 = message.data().attribute3976();
                break;
            case 0xc000001d:
                m_attribute4004 = message.data().attribute4004();
                break;
            case 0xc0000029:
                m_attribute4036 = message.data().attribute4036();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x8000000c:
                m_value4208 = message.data().value4208();
                m_attribute4212 = message.data().attribute4212();
                break;
            case 0x80000005:
                m_value4208 = message.data().value4208();
                m_attribute4328 = message.data().attribute4328();
                break;
            case 0x8000000d:
                m_value4208 = message.data().value4208();
                m_attribute4428 = message.data().attribute4428();
                break;
            case 0x80000000:
                m_value4208 = message.data().value4208();
                m_attribute4580 = message.data().attribute4580();
                break;
            case 0x80000004:
                m_value4716 = message.data().value4716();
                m_value4208 = message.data().value4208();
                m_value4720 = message.data().value4720();
                break;
            case 0x8000000a:
                m_value4208 = message.data().value4208();
                m_attribute4724 = message.data().attribute4724();
                break;
            case 0x80000003:
                m_attribute4824 = message.data().attribute4824();
                break;
            case 0x80000002:
                m_attribute4828 = message.data().attribute4828();
                break;
            case 0x80000001:
                m_value4716 = message.data().value4716();
                m_value4852 = message.data().value4852();
                break;
            case 0x80000008:
                m_value4208 = message.data().value4208();
                m_attribute4724 = message.data().attribute4724();
                break;
            case 0x80000007:
                m_attribute4856 = message.data().attribute4856();
                break;
            case 0x80000006:
                m_value4716 = message.data().value4716();
                m_value4208 = message.data().value4208();
                break;
            case 0x80000009:
                m_value4716 = message.data().value4716();
                m_value4208 = message.data().value4208();
                break;
            case 0x8000000b:
                m_value4716 = message.data().value4716();
                m_value4208 = message.data().value4208();
                m_value4880 = message.data().value4880();
                m_value4884 = message.data().value4884();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
