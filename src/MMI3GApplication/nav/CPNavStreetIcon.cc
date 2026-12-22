/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPNavStreetIcon.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStreetIcon __asm__("d_09ce1378");
extern const char s_calculate[] __asm__("s_09574980");
extern const char s_RU[] __asm__("s_09574938");
extern const char s_MKAD[] __asm__("s_095749e4");
extern const char s_russianMkad[] __asm__("s_095749f0");
extern const char s_result[] __asm__("s_09574a34");
extern const char s_CA[] __asm__("s_095747e4");
extern const char s_transCanadaHwy[] __asm__("s_0957496c");

int CPNavStreetIcon::iconOfFrame(const CHBString &name, unsigned frame, const CHBString &country, int form)
{
    if (CHBString(s_CA) == country) {
        if (name == s_transCanadaHwy)
            return 60;
    }
    switch (frame) {
    case 20:
        return 65;
    case 21:
        return 66;
    case 19:
        return 67;
    case 4:
        return 68;
    case 5:
        return 69;
    case 6:
        return 70;
    case 8:
        return 71;
    case 11:
        return 72;
    case 9:
        return 73;
    case 10:
        return 74;
    case 15:
        return 75;
    case 17:
        return 76;
    case 23:
        return 77;
    case 25:
        return 78;
    case 29:
        return 79;
    case 30:
        return 80;
    case 31:
        return 81;
    case 36:
        return 82;
    case 37:
        return 83;
    case 38:
        return 84;
    case 41:
        return 85;
    case 42:
        return 86;
    case 43:
        return 87;
    case 45:
        return 88;
    case 46:
        return 89;
    case 47:
        return 90;
    case 50:
        return 97;
    case 51:
        return 98;
    case 52:
        return 99;
    case 53:
        return 100;
    case 55:
        return 101;
    case 56:
        return 102;
    case 58:
        return 103;
    case 60:
        return 104;
    case 62:
        return 105;
    case 63:
        return 106;
    case 64:
        return 107;
    case 65:
        return 108;
    case 66:
        return 48;
    case 67:
        return 49;
    case 70:
        return 296;
    case 71:
        return 279;
    case 72:
        return 297;
    case 73:
        return 298;
    case 74:
        return 312;
    case 75:
        return 294;
    case 76:
        return 283;
    case 77:
        return 196;
    case 78:
        return 299;
    case 79:
        return 197;
    case 80:
        return 300;
    case 81:
        return 313;
    case 82:
        return 301;
    case 83:
        return 284;
    case 84:
        return 285;
    case 85:
        return 272;
    case 86:
        return 280;
    case 87:
        return 273;
    case 88:
        return 302;
    case 89:
        return 50;
    case 90:
        return 286;
    case 91:
        return 287;
    case 92:
        return 50;
    case 93:
        return 277;
    case 94:
        return 303;
    case 95:
        return 274;
    case 96:
        return 304;
    case 97:
        return 288;
    case 98:
        return 309;
    case 99:
        return 305;
    case 100:
        return 193;
    case 101:
        return 194;
    case 102:
        return 275;
    case 103:
        return 195;
    case 104:
        return 278;
    case 105:
        return 281;
    case 106:
        return 306;
    case 107:
        return 276;
    case 108:
        return 314;
    case 109:
        return 310;
    case 110:
        return 289;
    case 111:
        return 290;
    case 112:
        return 307;
    case 113:
        return 308;
    case 114:
        return 291;
    case 115:
        return 315;
    case 116:
        return 295;
    case 117:
        return 316;
    case 118:
        return 282;
    case 119:
        return 292;
    case 120:
        return 311;
    case 121:
        return 293;
    case 68:
    case 69:
        return 50;
    case 126:
        return 109;
    case 127:
        return 110;
    case 128:
        return 111;
    case 131:
        return 112;
    case 132:
        return 113;
    case 133:
        return 114;
    case 134:
        return 115;
    case 135:
        return 116;
    case 136:
        return 120;
    case 137:
        return 121;
    case 138:
        return 122;
    case 140:
        return 117;
    case 141:
        return 118;
    case 142:
        return 119;
    case 143:
        return 228;
    case 144:
        return 246;
    case 145:
        return 252;
    case 168:
        return 175;
    case 169:
        return 176;
    case 171:
        return 173;
    case 173:
        return 174;
    case 172:
        return 174;
    case 147:
        return 33;
    case 148:
        return 35;
    case 149:
        return 36;
    case 150:
        return 37;
    case 151:
        return 38;
    case 152:
        return 40;
    case 153:
        return 41;
    case 154:
        return 42;
    case 155:
        return 43;
    case 156:
        return 45;
    case 157:
        return 46;
    case 158:
        return 47;
    case 159:
        return 55;
    case 160:
        return 57;
    case 161:
        return 56;
    case 162:
        return 56;
    case 163:
        return 187;
    case 164:
        return 188;
    case 166:
        return 189;
    case 174:
        return 170;
    case 175:
        return 171;
    case 176:
        return 172;
    case 177:
        return 180;
    case 178:
        return 181;
    case 179:
        return 182;
    case 180:
        return 183;
    case 181:
        return 184;
    case 182:
        return 185;
    case 183:
        return 186;
    case 184:
        return 198;
    case 185:
        return 199;
    case 186:
        return 200;
    case 188:
        return 201;
    case 189:
        return 202;
    case 190:
        return 203;
    case 191:
        return 257;
    case 192:
        return form ? 258 : 261;
    case 193:
        return form ? 259 : 262;
    case 194:
        return form ? 260 : 263;
    case 195:
        return 1;
    case 196:
        return 2;
    case 197:
        return 3;
    case 198:
        return 6;
    case 199:
        return 8;
    case 200:
        return 9;
    case 201:
        return 14;
    case 202:
        return 15;
    case 203:
        return 16;
    case 204:
        return 17;
    case 205:
        return 18;
    case 206:
        return 19;
    case 207:
        return 20;
    case 208:
        return 23;
    case 209:
        return 24;
    case 210:
        return 26;
    case 211:
        return 27;
    case 212:
        return 28;
    case 213:
        return 29;
    case 222:
        return 337;
    case 223:
        return 336;
    case 224:
        return 338;
    case 227:
        return 339;
    case 226:
        return 339;
    case 228:
        return 322;
    case 229:
        return 341;
    case 230:
        return 343;
    case 231:
        return 343;
    case 232:
        return 343;
    case 233:
        return 340;
    }
    return 0;
}

int CPNavStreetIcon::calculateStreetIconId(const CHBString &name, const CHBString &country, CHBString &prefix,
                                           int roadType, int roadNumber, int form)
{
    CHBTrace trace(&traceStreetIcon);
    if (trace.isEnabled(64))
        trace.debug(s_calculate, name.c_str(), country.c_str(), prefix.c_str(), roadType, roadNumber, form);
    if (country.length() != 2)
        return 0;
    if (country == s_RU) {
        CHBString mkad(s_MKAD);
        if (mkad == name) {
            prefix = name;
            if (trace.isEnabled(64))
                trace.debug(s_russianMkad);
            return 258;
        }
    }
    int roadClass = 0;
    switch (roadType) {
    case 2:
        roadClass = 256;
        break;
    case 4:
        roadClass = 512;
        break;
    case 6:
        roadClass = 2;
        break;
    case 8:
        roadClass = 2048;
        break;
    case 10:
        roadClass = 1024;
        break;
    case 11:
        roadClass = 8;
        break;
    }
    int icon = 0;
    if (roadClass)
        icon = iconOfFrame(name, frameOf(country, prefix, roadClass, roadNumber, name), country, form);
    if (trace.isEnabled(64))
        trace.debug(s_result, icon);
    return icon;
}
