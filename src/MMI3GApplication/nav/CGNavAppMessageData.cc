/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CGNavAppAttributeAC1Ev=0x0814d510 _ZN18CGNavAppAttributeAD1Ev=0x0814d5a4 _ZN18CGNavAppAttributeBC1Ev=0x0833d098 _ZN18CGNavAppAttributeBD1Ev=0x0833d48c _ZN18CGNavAppAttributeCC1Ev=0x08073e7c _ZN18CGNavAppAttributeCD1Ev=0x0804d504 _ZN18CGNavAppAttributeDC1Ev=0x08343ed8 _ZN18CGNavAppAttributeDD1Ev=0x080ff20c _ZN18CGNavAppAttributeFC1Ev=0x08146ebc _ZN18CGNavAppAttributeFD1Ev=0x08146fc4 _ZN18CGNavAppAttributeGC1Ev=0x08141658 _ZN18CGNavAppAttributeGD1Ev=0x08100ca8 _ZN18CGNavAppAttributeHC1Ev=0x0833eed4 _ZN18CGNavAppAttributeHD1Ev=0x0833edd4 _ZN18CGNavAppAttributeIC1Ev=0x08345418 _ZN18CGNavAppAttributeID1Ev=0x08112304 _ZN18CGNavAppAttributeJC1Ev=0x08340e70 _ZN18CGNavAppAttributeJD1Ev=0x08052a70 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN18CGNavAppAttributeLC1Ev=0x08335684 _ZN18CGNavAppAttributeMC1Ev=0x080c1658 _ZN18CGNavAppAttributeMD1Ev=0x080bbe80 _ZN18CGNavAppAttributeNC1Ev=0x0816d8e4 _ZN18CGNavAppAttributeND1Ev=0x0816d88c _ZN18CGNavAppAttributeOC1Ev=0x08345548 _ZN18CGNavAppAttributeOD1Ev=0x0834557e _ZN18CGNavAppAttributePC1Ev=0x0833fb94 _ZN18CGNavAppAttributePD1Ev=0x0833fb48 _ZN18CGNavAppAttributeQC1Ev=0x08339182 _ZN18CGNavAppAttributeQD1Ev=0x08339198 _ZN18CGNavAppAttributeRC1Ev=0x0833922a _ZN18CGNavAppAttributeRD1Ev=0x08339242 _ZN18CGNavAppAttributeSC1Ev=0x0813bdbc _ZN18CGNavAppAttributeSD1Ev=0x0813b55c _ZN18CGNavAppAttributeTC1Ev=0x0833c870 _ZN18CGNavAppAttributeTD1Ev=0x0834043a _ZN18CGNavAppAttributeUC1Ev=0x0833c740 _ZN18CGNavAppAttributeVC1Ev=0x08339e40 _ZN18CGNavAppAttributeVD1Ev=0x08339df4 _ZN18CGNavAppAttributeWC1Ev=0x08131134 _ZN18CGNavAppAttributeWD1Ev=0x081310c0 _ZN18CGNavAppAttributeXC1Ev=0x08132e50 _ZN18CGNavAppAttributeXD1Ev=0x08131060 _ZN18CGNavAppAttributeYC1Ev=0x0807dd08 _ZN18CGNavAppAttributeYD1Ev=0x0807d524 _ZN9CHBStringD1Ev=0x08077774 _ZN19CGNavAppMessageDataC1ER14CHBInputStream=0x0817aaec _ZN19CGNavAppMessageDataC1ERKS_=0x0817ae30 _ZN19CGNavAppMessageDataD1Ev=0x08179114 */
#include "CGNavAppStub.h"

CGNavAppMessageData::CGNavAppMessageData(CHBInputStream &stream)
{
    stream >> *this;
}

CGNavAppMessageData::CGNavAppMessageData(const CGNavAppMessageData &other)
{
    m_value0 = other.m_value0;
    m_value4 = other.m_value4;
    m_value8 = other.m_value8;
    m_attribute12 = other.m_attribute12;
    m_attribute36 = other.m_attribute36;
    m_attribute60 = other.m_attribute60;
    m_value72 = other.m_value72;
    m_value76 = other.m_value76;
    m_value80 = other.m_value80;
    m_value84 = other.m_value84;
    m_value88 = other.m_value88;
    m_value92 = other.m_value92;
    m_flag96 = other.m_flag96;
    m_attribute100 = other.m_attribute100;
    m_attribute116 = other.m_attribute116;
    m_value148 = other.m_value148;
    m_value152 = other.m_value152;
    m_value156 = other.m_value156;
    m_value160 = other.m_value160;
    m_value164 = other.m_value164;
    m_value168 = other.m_value168;
    m_value172 = other.m_value172;
    m_attribute176 = other.m_attribute176;
    m_value180 = other.m_value180;
    m_attribute184 = other.m_attribute184;
    m_value192 = other.m_value192;
    m_value196 = other.m_value196;
    m_value200 = other.m_value200;
    m_value204 = other.m_value204;
    m_value208 = other.m_value208;
    m_value212 = other.m_value212;
    m_value216 = other.m_value216;
    m_attribute220 = other.m_attribute220;
    m_attribute224 = other.m_attribute224;
    m_value312 = other.m_value312;
    m_value316 = other.m_value316;
    m_value320 = other.m_value320;
    m_value324 = other.m_value324;
    m_attribute328 = other.m_attribute328;
    m_attribute464 = other.m_attribute464;
    m_attribute468 = other.m_attribute468;
    m_value500 = other.m_value500;
    m_attribute504 = other.m_attribute504;
    m_value536 = other.m_value536;
    m_value540 = other.m_value540;
    m_value544 = other.m_value544;
    m_value548 = other.m_value548;
    m_value552 = other.m_value552;
    m_value556 = other.m_value556;
    m_attribute560 = other.m_attribute560;
    m_value660 = other.m_value660;
    m_value664 = other.m_value664;
    m_attribute668 = other.m_attribute668;
    m_attribute672 = other.m_attribute672;
    m_value760 = other.m_value760;
    m_attribute764 = other.m_attribute764;
    m_attribute900 = other.m_attribute900;
    m_attribute904 = other.m_attribute904;
    m_attribute928 = other.m_attribute928;
    m_value1308 = other.m_value1308;
    m_value1312 = other.m_value1312;
    m_attribute1316 = other.m_attribute1316;
    m_attribute1332 = other.m_attribute1332;
    m_attribute1396 = other.m_attribute1396;
    m_attribute1776 = other.m_attribute1776;
    m_attribute1860 = other.m_attribute1860;
    m_value2240 = other.m_value2240;
    m_flag2244 = other.m_flag2244;
    m_value2248 = other.m_value2248;
    m_value2252 = other.m_value2252;
    m_value2256 = other.m_value2256;
    m_attribute2260 = other.m_attribute2260;
    m_attribute2276 = other.m_attribute2276;
    m_attribute2300 = other.m_attribute2300;
    m_value2324 = other.m_value2324;
    m_attribute2328 = other.m_attribute2328;
    m_attribute2708 = other.m_attribute2708;
    m_attribute2844 = other.m_attribute2844;
    m_attribute3224 = other.m_attribute3224;
    m_attribute3248 = other.m_attribute3248;
    m_attribute3252 = other.m_attribute3252;
    m_attribute3264 = other.m_attribute3264;
    m_attribute3268 = other.m_attribute3268;
    m_value3280 = other.m_value3280;
    m_attribute3284 = other.m_attribute3284;
    m_attribute3384 = other.m_attribute3384;
    m_value3396 = other.m_value3396;
    m_value3400 = other.m_value3400;
    m_value3404 = other.m_value3404;
    m_attribute3408 = other.m_attribute3408;
    m_attribute3956 = other.m_attribute3956;
    m_attribute3976 = other.m_attribute3976;
    m_attribute4004 = other.m_attribute4004;
    m_attribute4036 = other.m_attribute4036;
    m_value4208 = other.m_value4208;
    m_attribute4212 = other.m_attribute4212;
    m_attribute4328 = other.m_attribute4328;
    m_attribute4428 = other.m_attribute4428;
    m_attribute4580 = other.m_attribute4580;
    m_value4716 = other.m_value4716;
    m_value4720 = other.m_value4720;
    m_attribute4724 = other.m_attribute4724;
    m_attribute4824 = other.m_attribute4824;
    m_attribute4828 = other.m_attribute4828;
    m_value4852 = other.m_value4852;
    m_attribute4856 = other.m_attribute4856;
    m_value4880 = other.m_value4880;
    m_value4884 = other.m_value4884;
}

CGNavAppMessageData::~CGNavAppMessageData()
{
}
