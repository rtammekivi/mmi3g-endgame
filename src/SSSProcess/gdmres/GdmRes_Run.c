/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_Run(struct GdmRes *res) __asm__("FUN_080a5c1c");
int GdmRes_FetchOp(struct GdmRes *res, unsigned long *op) __asm__("FUN_080a4e98");
void GdmRes_NewCall(struct GdmRes *res) __asm__("FUN_080a5aa0");
struct GdmResValue *GdmRes_NewInts(struct GdmRes *res, int len) __asm__("FUN_080a70d8");
struct GdmResValue *GdmRes_TopRef(struct GdmRes *res, int no) __asm__("FUN_080a7ace");

static inline int isActive(struct GdmRes *res, int id)
{
    struct GdmResCall *call;

    for (call = res->calls; call != 0; call = call->next)
        if (call->id == id)
            return 1;
    return 0;
}

int GdmRes_Run(struct GdmRes *res)
{
    unsigned long op;
    union GdmResSlot b;
    int n;
    int offset;
    struct GdmResValue *item;

    if (res->pc == 0)
        return 1;
    for (;;) {
        if (res->error != 0)
            return 0;
        if (res->runState != 0) {
            switch ((unsigned int)GdmRes_FetchOp(res, &op)) {
            case 1:
                return 2;
            case 0:
                return 3;
            case 2:
                return 0;
            }
        } else {
            op = GdmRes_ReadUInt8(res);
        }
        switch (op) {
        case 0:
            res->pc = 0;
            res->entry = 0;
            return 1;
        case 2:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n + b.value);
            break;
        case 3:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n - b.value);
            break;
        case 4:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n * b.value);
            break;
        case 5:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            if (b.value == 0) {
                res->error = 8;
                return 0;
            }
            GdmRes_PushInt(res, n / b.value);
            break;
        case 6:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            if (b.value == 0) {
                res->error = 8;
                return 0;
            }
            GdmRes_PushInt(res, n % b.value);
            break;
        case 7:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n & b.value);
            break;
        case 8:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n | b.value);
            break;
        case 9:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n ^ b.value);
            break;
        case 10:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n << b.value);
            break;
        case 11:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, (unsigned int)n >> b.value);
            break;
        case 12:
            GdmRes_PushInt(res, ~GdmRes_PopInt(res));
            break;
        case 13:
            GdmRes_PushInt(res, -GdmRes_PopInt(res));
            break;
        case 14:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n == b.value);
            break;
        case 15:
            GdmRes_PushInt(res, GdmRes_PopInt(res) == 1);
            break;
        case 16:
            GdmRes_PushInt(res, GdmRes_PopInt(res) == 0);
            break;
        case 17:
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n == GdmRes_ReadInt8(res));
            break;
        case 18:
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n == GdmRes_ReadInt16(res));
            break;
        case 19:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n > b.value);
            break;
        case 20:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n >= b.value);
            break;
        case 21:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n < b.value);
            break;
        case 22:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n <= b.value);
            break;
        case 23:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n != b.value);
            break;
        case 24:
            GdmRes_PushInt(res, GdmRes_ReadInt8(res));
            break;
        case 25:
            GdmRes_PushInt(res, GdmRes_ReadInt16(res));
            break;
        case 26:
            GdmRes_PushInt(res, GdmRes_ReadInt32(res));
            break;
        case 27:
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n);
            GdmRes_PushInt(res, n);
            break;
        case 28:
            GdmRes_Unwind(res, res->sp - 1);
            if (res->error != 0)
                return 0;
            break;
        case 29:
            GdmRes_Unwind(res, res->sp - 2);
            if (res->error != 0)
                return 0;
            break;
        case 30:
            n = GdmRes_ReadUInt8(res);
            GdmRes_Unwind(res, res->sp - n);
            if (res->error != 0)
                return 0;
            break;
        case 31:
            n = GdmRes_ReadUInt16(res);
            GdmRes_Unwind(res, res->sp - n);
            if (res->error != 0)
                return 0;
            break;
        case 32:
            GdmRes_PushInt(res, GdmRes_PopInt(res) + 1);
            break;
        case 33:
            GdmRes_PushInt(res, GdmRes_PopInt(res) - 1);
            break;
        case 34:
            b.ref = GdmRes_PopRef(res);
            GdmRes_PushRef(res, b.ref);
            GdmRes_PushRef(res, b.ref);
            if (res->error != 0)
                return 0;
            GdmRes_AddRef(b.ref);
            break;
        case 35:
            GdmRes_PushInt(res, 0);
            break;
        case 36:
            GdmRes_PushInt(res, 1);
            break;
        case 37:
            GdmRes_PushRef(res, res->empty);
            break;
        case 38:
            n = GdmRes_ReadUInt8(res);
            while (n-- != 0) {
                if (res->error != 0)
                    return 0;
                GdmRes_PushInt(res, 0);
            }
            break;
        case 39:
            n = GdmRes_ReadUInt8(res);
            while (n-- != 0) {
                if (res->error != 0)
                    return 0;
                GdmRes_PushInt(res, 1);
            }
            break;
        case 40:
            n = GdmRes_ReadUInt8(res);
            while (n-- != 0) {
                if (res->error != 0)
                    return 0;
                GdmRes_PushRef(res, res->empty);
            }
            break;
        case 41:
            GdmRes_OpPushInt(res, 0);
            break;
        case 42:
            GdmRes_OpPushInt(res, 1);
            break;
        case 43:
            GdmRes_OpPushInt(res, 2);
            break;
        case 44:
            GdmRes_OpPushInt(res, 3);
            break;
        case 45:
            GdmRes_OpPushInt(res, 4);
            break;
        case 46:
            GdmRes_OpPopInt(res, 0);
            break;
        case 47:
            GdmRes_OpPopInt(res, 1);
            break;
        case 48:
            GdmRes_OpPopInt(res, 2);
            break;
        case 49:
            GdmRes_OpPopInt(res, 3);
            break;
        case 50:
            GdmRes_OpPopInt(res, 4);
            break;
        case 51:
            GdmRes_OpPushRef(res, 0);
            break;
        case 52:
            GdmRes_OpPushRef(res, 1);
            break;
        case 53:
            GdmRes_OpPushRef(res, 2);
            break;
        case 54:
            GdmRes_OpPushRef(res, 3);
            break;
        case 55:
            GdmRes_OpPushRef(res, 4);
            break;
        case 56:
            GdmRes_OpPopRef(res, 0);
            break;
        case 57:
            GdmRes_OpPopRef(res, 1);
            break;
        case 58:
            GdmRes_OpPopRef(res, 2);
            break;
        case 59:
            GdmRes_OpPopRef(res, 3);
            break;
        case 60:
            GdmRes_OpPopRef(res, 4);
            break;
        case 61:
            GdmRes_OpPushInt(res, 16);
            break;
        case 62:
            GdmRes_OpPushInt(res, 17);
            break;
        case 63:
            GdmRes_OpPushInt(res, 18);
            break;
        case 64:
            GdmRes_OpPushInt(res, 19);
            break;
        case 65:
            GdmRes_OpPushInt(res, 20);
            break;
        case 66:
            GdmRes_OpPopInt(res, 16);
            break;
        case 67:
            GdmRes_OpPopInt(res, 17);
            break;
        case 68:
            GdmRes_OpPopInt(res, 18);
            break;
        case 69:
            GdmRes_OpPopInt(res, 19);
            break;
        case 70:
            GdmRes_OpPopInt(res, 20);
            break;
        case 71:
            GdmRes_OpPushRef(res, 16);
            break;
        case 72:
            GdmRes_OpPushRef(res, 17);
            break;
        case 73:
            GdmRes_OpPushRef(res, 18);
            break;
        case 74:
            GdmRes_OpPushRef(res, 19);
            break;
        case 75:
            GdmRes_OpPushRef(res, 20);
            break;
        case 76:
            GdmRes_OpPopRef(res, 16);
            break;
        case 77:
            GdmRes_OpPopRef(res, 17);
            break;
        case 78:
            GdmRes_OpPopRef(res, 18);
            break;
        case 79:
            GdmRes_OpPopRef(res, 19);
            break;
        case 80:
            GdmRes_OpPopRef(res, 20);
            break;
        case 81:
            GdmRes_OpFieldNumber(res);
            break;
        case 82:
            GdmRes_OpFieldText(res);
            break;
        case 83:
            GdmRes_OpFieldNumbers(res);
            break;
        case 84:
            GdmRes_OpFieldList(res);
            break;
        case 85:
            GdmRes_OpFieldConfidence(res);
            break;
        case 86:
            GdmRes_OpFieldRange(res);
            break;
        case 87:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, (n != 0) & (b.value != 0));
            break;
        case 88:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, (n | b.value) != 0);
            break;
        case 89:
            GdmRes_PushInt(res, GdmRes_PopInt(res) == 0);
            break;
        case 90:
            b.value = GdmRes_PopInt(res);
            n = GdmRes_PopInt(res);
            GdmRes_PushInt(res, n ^ b.value);
            break;
        case 91:
            GdmRes_OpConcat(res);
            break;
        case 92:
            GdmRes_OpSubString(res);
            break;
        case 93:
            n = GdmRes_PopInt(res);
            if (res->error != 0)
                return 0;
            GdmRes_PushRef(res, GdmRes_IntToString(res, n));
            break;
        case 94:
            GdmRes_OpToNumber(res);
            break;
        case 95:
            GdmRes_OpSplit(res);
            break;
        case 96:
            GdmRes_OpJoin(res);
            break;
        case 97:
        case 98:
            GdmRes_OpCompare(res, op);
            break;
        case 99:
            GdmRes_OpPushString(res, GdmRes_ReadUInt8(res));
            break;
        case 100:
            GdmRes_OpPushString(res, GdmRes_ReadUInt16(res));
            break;
        case 101:
            GdmRes_OpPushString(res, GdmRes_ReadUInt32(res));
            break;
        case 102:
            GdmRes_OpSetIntElement(res, 0);
            break;
        case 103:
            GdmRes_OpSetIntElement(res, 1);
            break;
        case 104:
            GdmRes_OpSetIntElement(res, 2);
            break;
        case 105:
            GdmRes_OpSetIntElement(res, 3);
            break;
        case 106:
            GdmRes_OpSetIntElement(res, 4);
            break;
        case 107:
            GdmRes_OpPushIntElement(res, 0);
            break;
        case 108:
            GdmRes_OpPushIntElement(res, 1);
            break;
        case 109:
            GdmRes_OpPushIntElement(res, 2);
            break;
        case 110:
            GdmRes_OpPushIntElement(res, 3);
            break;
        case 111:
            GdmRes_OpPushIntElement(res, 4);
            break;
        case 112:
            GdmRes_OpSetRefElement(res, 0);
            break;
        case 113:
            GdmRes_OpSetRefElement(res, 1);
            break;
        case 114:
            GdmRes_OpSetRefElement(res, 2);
            break;
        case 115:
            GdmRes_OpSetRefElement(res, 3);
            break;
        case 116:
            GdmRes_OpSetRefElement(res, 4);
            break;
        case 117:
            GdmRes_OpPushRefElement(res, 0);
            break;
        case 118:
            GdmRes_OpPushRefElement(res, 1);
            break;
        case 119:
            GdmRes_OpPushRefElement(res, 2);
            break;
        case 120:
            GdmRes_OpPushRefElement(res, 3);
            break;
        case 121:
            GdmRes_OpPushRefElement(res, 4);
            break;
        case 122:
            GdmRes_OpSetIntElement(res, 16);
            break;
        case 123:
            GdmRes_OpSetIntElement(res, 17);
            break;
        case 124:
            GdmRes_OpSetIntElement(res, 18);
            break;
        case 125:
            GdmRes_OpSetIntElement(res, 19);
            break;
        case 126:
            GdmRes_OpSetIntElement(res, 20);
            break;
        case 127:
            GdmRes_OpPushIntElement(res, 16);
            break;
        case 128:
            GdmRes_OpPushIntElement(res, 17);
            break;
        case 129:
            GdmRes_OpPushIntElement(res, 18);
            break;
        case 130:
            GdmRes_OpPushIntElement(res, 19);
            break;
        case 131:
            GdmRes_OpPushIntElement(res, 20);
            break;
        case 132:
            GdmRes_OpSetRefElement(res, 16);
            break;
        case 133:
            GdmRes_OpSetRefElement(res, 17);
            break;
        case 134:
            GdmRes_OpSetRefElement(res, 18);
            break;
        case 135:
            GdmRes_OpSetRefElement(res, 19);
            break;
        case 136:
            GdmRes_OpSetRefElement(res, 20);
            break;
        case 137:
            GdmRes_OpPushRefElement(res, 16);
            break;
        case 138:
            GdmRes_OpPushRefElement(res, 17);
            break;
        case 139:
            GdmRes_OpPushRefElement(res, 18);
            break;
        case 140:
            GdmRes_OpPushRefElement(res, 19);
            break;
        case 141:
            GdmRes_OpPushRefElement(res, 20);
            break;
        case 142:
            res->f192[3] = GdmRes_ReadUInt8(res);
            res->f192[4] = (int)(res->stack + (res->sp - res->f192[3]));
            return 2;
        case 143:
            n = GdmRes_ReadInt8(res);
            res->pc += n;
            break;
        case 144:
            n = GdmRes_ReadInt16(res);
            res->pc += n;
            break;
        case 145:
            n = GdmRes_ReadInt32(res);
            res->pc += n;
            break;
        case 146:
            offset = GdmRes_ReadInt8(res);
            if (GdmRes_PopInt(res) == 0)
                res->pc += offset;
            break;
        case 147:
            offset = GdmRes_ReadInt32(res);
            if (GdmRes_PopInt(res) == 0)
                res->pc += offset;
            break;
        case 148:
            offset = GdmRes_ReadInt8(res);
            if (GdmRes_PopInt(res) != 0)
                res->pc += offset;
            break;
        case 149:
            offset = GdmRes_ReadInt32(res);
            if (GdmRes_PopInt(res) != 0)
                res->pc += offset;
            break;
        case 150:
            GdmRes_OpLoopEnd(res, GdmRes_ReadInt8(res));
            break;
        case 151:
            GdmRes_OpLoopEnd(res, GdmRes_ReadInt32(res));
            break;
        case 152:
            GdmRes_OpJumpNotEqual(res, 0);
            break;
        case 153:
            GdmRes_OpJumpNotEqual(res, 16);
            break;
        case 154:
            GdmRes_OpJumpNotEqual(res, 32);
            break;
        case 155:
            GdmRes_OpJumpNotEqual(res, 128);
            break;
        case 156:
            GdmRes_OpJumpNotEqual(res, 144);
            break;
        case 157:
            GdmRes_OpJumpNotEqual(res, 160);
            break;
        case 158:
            res->f192[2] = GdmRes_ReadUInt8(res);
            return 9;
        case 159:
            res->f192[2] = GdmRes_ReadUInt8(res);
            return 10;
        case 160:
        case 161:
            res->event = op == 160 ? GdmRes_ReadUInt8(res) : GdmRes_ReadUInt16(res);
            offset = res->code->externs[res->event].f0;
            GdmRes_NewCall(res);
            if (res->error != 0)
                return 0;
            res->unwindTo = res->stack + (res->sp - offset);
            return 3;
        case 162:
            n = GdmRes_PopInt(res);
            if (res->error != 0)
                return 0;
            if (isActive(res, n)) {
                res->pc--;
                GdmRes_PushInt(res, n);
                return 2;
            }
            break;
        case 163:
            n = GdmRes_ReadUInt8(res);
            res->target = n;
            return 4;
        case 164:
            n = GdmRes_ReadUInt16(res);
            res->target = n;
            return 4;
        case 165:
            if (GdmRes_OpCase(res, 0) != 0)
                return 4;
            break;
        case 166:
            if (GdmRes_OpCase(res, 16) != 0)
                return 4;
            break;
        case 167:
            if (GdmRes_OpCase(res, 32) != 0)
                return 4;
            break;
        case 168:
            if (GdmRes_OpCase(res, 64) != 0)
                return 4;
            break;
        case 169:
            if (GdmRes_OpCase(res, 80) != 0)
                return 4;
            break;
        case 170:
            if (GdmRes_OpCase(res, 96) != 0)
                return 4;
            break;
        case 171:
            res->target = res->f132[2];
            return 4;
        case 172:
            return 1;
        case 173:
            res->f120[0] = GdmRes_ReadUInt16(res);
            res->f120[1] = GdmRes_ReadUInt16(res);
            GdmRes_AbortCalls(res, -1);
            res->result = -1;
            res->f132[0] = 6;
            return 5;
        case 174:
            res->event = GdmRes_ReadUInt8(res);
            return 8;
        case 175:
            res->event = GdmRes_ReadUInt16(res);
            return 8;
        case 176:
            res->event = GdmRes_ReadUInt8(res);
            return 6;
        case 177:
            res->event = GdmRes_ReadUInt16(res);
            return 6;
        case 178:
            n = GdmRes_PopInt(res);
            if (res->error != 0)
                return 0;
            res->error = GdmRes_SetEvent(res, n);
            return res->error == 0 ? 7 : 0;
        case 179:
            n = GdmRes_ReadUInt8(res);
            res->error = GdmRes_SetEvent(res, n);
            return res->error == 0 ? 7 : 0;
        case 180:
            n = GdmRes_ReadUInt16(res);
            res->error = GdmRes_SetEvent(res, n);
            return res->error == 0 ? 7 : 0;
        case 181:
            n = GdmRes_PopInt(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_NewInts(res, n);
            if (res->error != 0)
                return 0;
            GdmRes_PushRef(res, b.ref);
            break;
        case 182:
            n = GdmRes_PopInt(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_InsertList(res, b.ref, 0, 1, 0);
            if (res->error != 0)
                return 0;
            b.ref->u.ints[0] = n;
            GdmRes_PushRef(res, b.ref);
            break;
        case 183:
            item = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_InsertList(res, b.ref, 0, 1, 1);
            if (res->error != 0)
                return 0;
            b.ref->u.values[0] = item;
            GdmRes_PushRef(res, b.ref);
            break;
        case 184:
            b.ref = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_RemoveList(res, b.ref, 0, 1);
            if (res->error != 0)
                return 0;
            GdmRes_PushRef(res, b.ref);
            break;
        case 185:
            n = GdmRes_PopInt(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_InsertList(res, b.ref, b.ref != 0 ? b.ref->len : 0, 1, 0);
            if (res->error != 0)
                return 0;
            b.ref->u.ints[b.ref->len - 1] = n;
            GdmRes_PushRef(res, b.ref);
            break;
        case 186:
            item = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_InsertList(res, b.ref, b.ref != 0 ? b.ref->len : 0, 1, 1);
            if (res->error != 0)
                return 0;
            b.ref->u.values[b.ref->len - 1] = item;
            GdmRes_PushRef(res, b.ref);
            break;
        case 187:
            b.ref = GdmRes_PopRef(res);
            if (res->error != 0)
                return 0;
            b.ref = GdmRes_RemoveList(res, b.ref, b.ref->len - 1, 1);
            if (res->error != 0)
                return 0;
            GdmRes_PushRef(res, b.ref);
            break;
        case 188:
            GdmRes_OpAppendList(res);
            break;
        case 189:
            GdmRes_OpSubList(res);
            break;
        case 190:
            GdmRes_OpRemove(res);
            break;
        case 191:
        case 192:
            GdmRes_OpInsert(res, op);
            break;
        case 193:
            GdmRes_OpLength(res);
            break;
        case 194:
            n = GdmRes_PopInt(res);
            if (n <= 0) {
                GdmRes_PushInt(res, 0);
                break;
            }
            res->f192[6] = res->f192[6] * 513 + 0x5bcc9a9;
            GdmRes_PushInt(res, (res->f192[6] < 0 ? -res->f192[6] : res->f192[6]) % n);
            break;
        case 195:
            GdmRes_PushInt(res, GdmRes_TopInt(res, GdmRes_ReadInt8(res)));
            break;
        case 196:
            b.ref = GdmRes_TopRef(res, GdmRes_ReadInt8(res));
            GdmRes_AddRef(b.ref);
            GdmRes_PushRef(res, b.ref);
            break;
        case 197:
            n = GdmRes_ReadInt8(res);
            GdmRes_PushInt(res, (int)(res->stack + (res->sp - n)));
            break;
        case 198:
            n = GdmRes_ReadInt32(res);
            GdmRes_PushInt(res, (int)(res->stack + (res->sp - n)));
            break;
        case 199:
            GdmRes_OpSwap(res);
            break;
        case 200:
            n = GdmRes_ReadInt16(res);
            if (n == 0) {
                GdmRes_AbortCalls(res, -1);
            } else {
                while (n-- != 0)
                    GdmRes_AbortCalls(res, GdmRes_PopInt(res));
            }
            res->f132[0] = res->state;
            return 5;
        case 201:
            GdmRes_AbortCalls(res, -1);
            res->result = -1;
            res->f132[0] = 9;
            return 5;
        case 204:
            return GdmRes_StartDebug(res);
        default:
            res->error = 9;
            return 0;
        }
    }
}
