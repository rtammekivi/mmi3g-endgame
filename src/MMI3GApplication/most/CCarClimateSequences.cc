/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CMostSequencePropertyC2EP15CMostConnection=0x08186f54 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostTextFieldC1Ei=0x0809b8c0 _ZN22CCarClimateSequence405C1Ev=0x091d43c8 _ZTV22CCarClimateSequence405=0x099dc210 _ZN22CCarClimateSequence406C1Ev=0x091d5594 _ZTV22CCarClimateSequence406=0x099dc280 _ZN22CCarClimateSequence409C1Ev=0x091d6488 _ZTV22CCarClimateSequence409=0x099dc2f0 _ZN22CCarClimateSequence40aC1Ev=0x091d6c50 _ZTV22CCarClimateSequence40a=0x099dc360 _ZN22CCarClimateSequence40dC1Ev=0x091d73a4 _ZTV22CCarClimateSequence40d=0x099dc3d0 _ZN22CCarClimateSequence40eC1Ev=0x091d7770 _ZTV22CCarClimateSequence40e=0x099dc440 _ZN22CCarClimateSequence411C1Ev=0x091d7a9c _ZTV22CCarClimateSequence411=0x099dc4b0 _ZN22CCarClimateSequence412C1Ev=0x091d8460 _ZTV22CCarClimateSequence412=0x099dc520 _ZN22CCarClimateSequence417C1Ev=0x091d8ce0 _ZTV22CCarClimateSequence417=0x099dc6b8 _ZN22CCarClimateSequence418C1Ev=0x091d91dc _ZTV22CCarClimateSequence418=0x099dc728 _ZN22CCarClimateSequence419C1Ev=0x091d96a4 _ZTV22CCarClimateSequence419=0x099dc798 _ZN22CCarClimateSequence41aC1Ev=0x091d9a68 _ZTV22CCarClimateSequence41a=0x099dc808 _ZN22CCarClimateSequence41bC1Ev=0x091d9dc4 _ZTV22CCarClimateSequence41b=0x099dc878 _ZN22CCarClimateSequence41cC1Ev=0x091da494 _ZTV22CCarClimateSequence41c=0x099dc8e8 _ZN22CCarClimateSequence41dC1Ev=0x091da860 _ZTV22CCarClimateSequence41d=0x099dc958 _ZN22CCarClimateSequence41eC1Ev=0x091dac94 _ZTV22CCarClimateSequence41e=0x099dc9c8 _ZN22CCarClimateSequence443C1Ev=0x091db028 _ZTV22CCarClimateSequence443=0x099dca38 _ZN22CCarClimateSequence444C1Ev=0x091db45c _ZTV22CCarClimateSequence444=0x099dcaa8 _ZN22CCarClimateSequence41fC1Ev=0x091db7f0 _ZTV22CCarClimateSequence41f=0x099dcb18 _ZN22CCarClimateSequence420C1Ev=0x091dbbe0 _ZTV22CCarClimateSequence420=0x099dcb88 _ZN22CCarClimateSequence421C1Ev=0x091dbf68 _ZTV22CCarClimateSequence421=0x099dcbf8 _ZN22CCarClimateSequence422C1Ev=0x091dc54c _ZTV22CCarClimateSequence422=0x099dcc68 _ZN22CCarClimateSequence425C1Ev=0x091dca18 _ZTV22CCarClimateSequence425=0x099dccd8 _ZN22CCarClimateSequence426C1Ev=0x091dce0c _ZTV22CCarClimateSequence426=0x099dcd48 _ZN22CCarClimateSequence428C1Ev=0x091dd464 _ZTV22CCarClimateSequence428=0x099dce4c _ZN22CCarClimateSequence429C1Ev=0x091ddb10 _ZTV22CCarClimateSequence429=0x099dcebc _ZN22CCarClimateSequence42aC1Ev=0x091dded8 _ZTV22CCarClimateSequence42a=0x099dcf2c _ZN22CCarClimateSequence42bC1Ev=0x091de828 _ZTV22CCarClimateSequence42b=0x099dcf9c _ZN22CCarClimateSequence42cC1Ev=0x091df0c4 _ZTV22CCarClimateSequence42c=0x099dd00c _ZN22CCarClimateSequence42dC1Ev=0x091df560 _ZTV22CCarClimateSequence42d=0x099dd07c _ZN22CCarClimateSequence42fC1Ev=0x091dfa6c _ZTV22CCarClimateSequence42f=0x099dd180 _ZN22CCarClimateSequence430C1Ev=0x091dff1c _ZTV22CCarClimateSequence430=0x099dd1f0 */
#include "CCarClimateSequences.h"

extern const SMostByteRange sByteRange __asm__("d_09a6ba18");
extern const SMostByteRange s405Field9Range __asm__("d_09d82668");
extern const SMostByteRange s405Field10Range __asm__("d_09d82658");
extern const SMostByteRange s405Field12Range __asm__("d_09d82648");
extern const SMostByteRange s405Field13Range __asm__("d_09d82638");
extern const SMostByteRange s405Field16Range __asm__("d_09d82628");
extern const SMostByteRange s405Field17Range __asm__("d_09d82618");
extern const SMostByteRange s405Field18Range __asm__("d_09d82608");
extern const SMostByteRange s405Field19Range __asm__("d_09d825f8");
extern const SMostByteRange s405Field20Range __asm__("d_09d825e8");
extern const SMostByteRange s405Field21Range __asm__("d_09d825d8");
extern const SMostByteRange s405Field22Range __asm__("d_09d825c8");
extern const SMostByteRange s405Field23Range __asm__("d_09d825b8");
extern const SMostByteRange s405Field24Range __asm__("d_09d825a8");
extern const SMostByteRange s405Field25Range __asm__("d_09d82598");
extern const SMostByteRange s405Field26Range __asm__("d_09d82588");
extern const SMostByteRange s405Field28Range __asm__("d_09d82578");
extern const SMostByteRange s405Field35Range __asm__("d_09d82568");
extern const SMostByteRange s405Field38Range __asm__("d_09d82558");
extern const SMostByteRange s405Field48Range __asm__("d_09d82548");
extern const SMostByteRange s405Field50Range __asm__("d_09d82538");
extern const SMostByteRange s405Field52Range __asm__("d_09d82528");
extern const SMostByteRange s405Field54Range __asm__("d_09d82518");
extern const SMostByteRange s405Field56Range __asm__("d_09d82508");
extern const SMostByteRange s405Field60Range __asm__("d_09d824f8");
extern const SMostByteRange s405Field66Range __asm__("d_09d824e8");
extern const SMostByteRange s405Field67Range __asm__("d_09d824d8");
extern const SMostByteRange s406Field2Range __asm__("d_09d824c8");
extern const SMostByteRange s406Field3Range __asm__("d_09d824b8");
extern const SMostByteRange s406Field5Range __asm__("d_09d824a8");
extern const SMostByteRange s406Field6Range __asm__("d_09d82498");
extern const SMostByteRange s406Field9Range __asm__("d_09d82488");
extern const SMostByteRange s406Field10Range __asm__("d_09d82478");
extern const SMostByteRange s406Field11Range __asm__("d_09d82468");
extern const SMostByteRange s406Field12Range __asm__("d_09d82458");
extern const SMostByteRange s406Field13Range __asm__("d_09d82448");
extern const SMostByteRange s406Field14Range __asm__("d_09d82438");
extern const SMostByteRange s406Field15Range __asm__("d_09d82428");
extern const SMostByteRange s406Field16Range __asm__("d_09d82418");
extern const SMostByteRange s406Field17Range __asm__("d_09d82408");
extern const SMostByteRange s406Field18Range __asm__("d_09d823f8");
extern const SMostByteRange s406Field20Range __asm__("d_09d823e8");
extern const SMostByteRange s406Field27Range __asm__("d_09d823d8");
extern const SMostByteRange s406Field30Range __asm__("d_09d823c8");
extern const SMostByteRange s406Field40Range __asm__("d_09d823b8");
extern const SMostByteRange s406Field42Range __asm__("d_09d823a8");
extern const SMostByteRange s406Field43Range __asm__("d_09d82398");
extern const SMostByteRange s406Field44Range __asm__("d_09d82388");
extern const SMostByteRange s406Field45Range __asm__("d_09d82378");
extern const SMostByteRange s406Field49Range __asm__("d_09d82368");
extern const SMostByteRange s406Field55Range __asm__("d_09d82358");
extern const SMostByteRange s409Field3Range __asm__("d_09d82348");
extern const SMostByteRange s409Field8Range __asm__("d_09d82338");
extern const SMostByteRange s409Field10Range __asm__("d_09d82328");
extern const SMostByteRange s409Field11Range __asm__("d_09d82318");
extern const SMostByteRange s409Field12Range __asm__("d_09d82308");
extern const SMostByteRange s409Field13Range __asm__("d_09d822f8");
extern const SMostByteRange s409Field14Range __asm__("d_09d822e8");
extern const SMostByteRange s409Field20Range __asm__("d_09d822d8");
extern const SMostByteRange s409Field26Range __asm__("d_09d822c8");
extern const SMostByteRange s40aField2Range __asm__("d_09d822b8");
extern const SMostByteRange s40aField6Range __asm__("d_09d822a8");
extern const SMostByteRange s40aField8Range __asm__("d_09d82298");
extern const SMostByteRange s40aField9Range __asm__("d_09d82288");
extern const SMostByteRange s40aField10Range __asm__("d_09d82278");
extern const SMostByteRange s40aField11Range __asm__("d_09d82268");
extern const SMostByteRange s40aField12Range __asm__("d_09d82258");
extern const SMostByteRange s40aField18Range __asm__("d_09d82248");
extern const SMostByteRange s40aField24Range __asm__("d_09d82238");
extern const SMostByteRange s40dField3Range __asm__("d_09d82228");
extern const SMostByteRange s40dField4Range __asm__("d_09d82218");
extern const SMostByteRange s40dField5Range __asm__("d_09d82208");
extern const SMostByteRange s40dField7Range __asm__("d_09d821f8");
extern const SMostByteRange s40eField2Range __asm__("d_09d821e8");
extern const SMostByteRange s40eField3Range __asm__("d_09d821d8");
extern const SMostByteRange s40eField4Range __asm__("d_09d821c8");
extern const SMostByteRange s40eField5Range __asm__("d_09d821b8");
extern const SMostByteRange s411Field4Range __asm__("d_09d821a8");
extern const SMostByteRange s411Field6Range __asm__("d_09d82198");
extern const SMostByteRange s411Field8Range __asm__("d_09d82188");
extern const SMostByteRange s411Field10Range __asm__("d_09d82178");
extern const SMostByteRange s411Field12Range __asm__("d_09d82168");
extern const SMostByteRange s411Field14Range __asm__("d_09d82158");
extern const SMostByteRange s411Field15Range __asm__("d_09d82148");
extern const SMostByteRange s411Field16Range __asm__("d_09d82138");
extern const SMostByteRange s411Field21Range __asm__("d_09d82128");
extern const SMostByteRange s411Field27Range __asm__("d_09d82118");
extern const SMostByteRange s411Field35Range __asm__("d_09d82108");
extern const SMostByteRange s412Field4Range __asm__("d_09d820f8");
extern const SMostByteRange s417Field4Range __asm__("d_09d820d8");
extern const SMostByteRange s418Field3Range __asm__("d_09d820c8");
extern const SMostByteRange s419Field6Range __asm__("d_09d820b8");
extern const SMostByteRange s419Field8Range __asm__("d_09d820a8");
extern const SMostByteRange s41aField4Range __asm__("d_09d82098");
extern const SMostByteRange s41aField6Range __asm__("d_09d82088");
extern const SMostByteRange s41bField3Range __asm__("d_09d82078");
extern const SMostByteRange s41bField4Range __asm__("d_09d82068");
extern const SMostByteRange s41bField5Range __asm__("d_09d82058");
extern const SMostByteRange s41bField17Range __asm__("d_09d82048");
extern const SMostByteRange s41bField18Range __asm__("d_09d82038");
extern const SMostByteRange s41bField20Range __asm__("d_09d82028");
extern const SMostByteRange s41bField21Range __asm__("d_09d82018");
extern const SMostByteRange s41cField1Range __asm__("d_09d82008");
extern const SMostByteRange s41cField5Range __asm__("d_09d81ff8");
extern const SMostByteRange s41cField7Range __asm__("d_09d81fe8");
extern const SMostByteRange s41cField8Range __asm__("d_09d81fd8");
extern const SMostByteRange s41dField3Range __asm__("d_09d81fc8");
extern const SMostByteRange s41dField4Range __asm__("d_09d81fb8");
extern const SMostByteRange s41dField9Range __asm__("d_09d81fa8");
extern const SMostByteRange s41dField10Range __asm__("d_09d81f98");
extern const SMostByteRange s41eField2Range __asm__("d_09d81f88");
extern const SMostByteRange s41eField3Range __asm__("d_09d81f78");
extern const SMostByteRange s41eField7Range __asm__("d_09d81f68");
extern const SMostByteRange s443Field3Range __asm__("d_09d81f58");
extern const SMostByteRange s443Field4Range __asm__("d_09d81f48");
extern const SMostByteRange s443Field9Range __asm__("d_09d81f38");
extern const SMostByteRange s443Field10Range __asm__("d_09d81f28");
extern const SMostByteRange s444Field2Range __asm__("d_09d81f18");
extern const SMostByteRange s444Field3Range __asm__("d_09d81f08");
extern const SMostByteRange s444Field7Range __asm__("d_09d81ef8");
extern const SMostByteRange s421Field3Range __asm__("d_09d81ee8");
extern const SMostByteRange s421Field7Range __asm__("d_09d81ed8");
extern const SMostByteRange s421Field14Range __asm__("d_09d81ec8");
extern const SMostByteRange s421Field18Range __asm__("d_09d81eb8");
extern const SMostByteRange s422Field3Range __asm__("d_09d81ea8");
extern const SMostByteRange s422Field10Range __asm__("d_09d81e98");
extern const SMostByteRange s422Field13Range __asm__("d_09d81e88");
extern const SMostByteRange s425Field9Range __asm__("d_09d81e78");
extern const SMostByteRange s426Field7Range __asm__("d_09d81e68");
extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange s428Field5Range __asm__("d_09d81e58");
extern const SMostByteRange s428Field6Range __asm__("d_09d81e48");
extern const SMostByteRange s428Field8Range __asm__("d_09d81e38");
extern const SMostByteRange s428Field9Range __asm__("d_09d81e28");
extern const SMostByteRange s428Field11Range __asm__("d_09d81e18");
extern const SMostByteRange s428Field12Range __asm__("d_09d81e08");
extern const SMostByteRange s428Field15Range __asm__("d_09d81df8");
extern const SMostByteRange s428Field16Range __asm__("d_09d81de8");
extern const SMostByteRange s428Field19Range __asm__("d_09d81dd8");
extern const SMostByteRange s428Field20Range __asm__("d_09d81dc8");
extern const SMostByteRange s429Field1Range __asm__("d_09d81db8");
extern const SMostByteRange s429Field6Range __asm__("d_09d81da8");
extern const SMostByteRange s429Field7Range __asm__("d_09d81d98");
extern const SMostByteRange s42aField4Range __asm__("d_09d81d88");
extern const SMostByteRange s42aField5Range __asm__("d_09d81d78");
extern const SMostByteRange s42aField6Range __asm__("d_09d81d68");
extern const SMostByteRange s42aField7Range __asm__("d_09d81d58");
extern const SMostByteRange s42aField9Range __asm__("d_09d81d48");
extern const SMostByteRange s42aField18Range __asm__("d_09d81d38");
extern const SMostByteRange s42aField19Range __asm__("d_09d81d28");
extern const SMostByteRange s42aField25Range __asm__("d_09d81d18");
extern const SMostByteRange s42aField26Range __asm__("d_09d81d08");
extern const SMostByteRange s42aField32Range __asm__("d_09d81cf8");
extern const SMostByteRange s42aField33Range __asm__("d_09d81ce8");
extern const SMostByteRange s42bField2Range __asm__("d_09d81cd8");
extern const SMostByteRange s42bField3Range __asm__("d_09d81cc8");
extern const SMostByteRange s42bField4Range __asm__("d_09d81cb8");
extern const SMostByteRange s42bField5Range __asm__("d_09d81ca8");
extern const SMostByteRange s42bField7Range __asm__("d_09d81c98");
extern const SMostByteRange s42bField15Range __asm__("d_09d81c88");
extern const SMostByteRange s42bField16Range __asm__("d_09d81c78");
extern const SMostByteRange s42bField22Range __asm__("d_09d81c68");
extern const SMostByteRange s42bField23Range __asm__("d_09d81c58");
extern const SMostByteRange s42bField29Range __asm__("d_09d81c48");
extern const SMostByteRange s42bField30Range __asm__("d_09d81c38");
extern const SMostByteRange s42fField4Range __asm__("d_09d81c28");
extern const SMostByteRange s42fField5Range __asm__("d_09d81c18");
extern const SMostByteRange s42fField6Range __asm__("d_09d81c08");
extern const SMostByteRange s42fField7Range __asm__("d_09d81bf8");
extern const SMostByteRange s42fField8Range __asm__("d_09d81be8");
extern const SMostByteRange s42fField9Range __asm__("d_09d81bd8");
extern const SMostByteRange s42fField10Range __asm__("d_09d81bc8");
extern const SMostByteRange s42fField11Range __asm__("d_09d81bb8");
extern const SMostByteRange s42fField12Range __asm__("d_09d81ba8");
extern const SMostByteRange s430Field2Range __asm__("d_09d81b98");
extern const SMostByteRange s430Field3Range __asm__("d_09d81b88");
extern const SMostByteRange s430Field4Range __asm__("d_09d81b78");
extern const SMostByteRange s430Field5Range __asm__("d_09d81b68");
extern const SMostByteRange s430Field6Range __asm__("d_09d81b58");
extern const SMostByteRange s430Field7Range __asm__("d_09d81b48");
extern const SMostByteRange s430Field8Range __asm__("d_09d81b38");
extern const SMostByteRange s430Field9Range __asm__("d_09d81b28");
extern const SMostByteRange s430Field10Range __asm__("d_09d81b18");

CCarClimateSequence405::CCarClimateSequence405()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(8)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, s405Field9Range)
    , m_field10(0, s405Field10Range)
    , m_field11(0, sByteRange)
    , m_field12(0, s405Field12Range)
    , m_field13(0, s405Field13Range)
    , m_field14(0, sByteRange)
    , m_field15(0, sByteRange)
    , m_field16(0, s405Field16Range)
    , m_field17(0, s405Field17Range)
    , m_field18(0, s405Field18Range)
    , m_field19(0, s405Field19Range)
    , m_field20(0, s405Field20Range)
    , m_field21(0, s405Field21Range)
    , m_field22(0, s405Field22Range)
    , m_field23(0, s405Field23Range)
    , m_field24(0, s405Field24Range)
    , m_field25(0, s405Field25Range)
    , m_field26(0, s405Field26Range)
    , m_field27(0, sByteRange)
    , m_field28(0, s405Field28Range)
    , m_field29(0, s405Field13Range)
    , m_field30(0, s405Field13Range)
    , m_field31(0, s405Field13Range)
    , m_field32(0, s405Field13Range)
    , m_field33(0, s405Field13Range)
    , m_field34(0, sByteRange)
    , m_field35(0, s405Field35Range)
    , m_field36(0, s405Field35Range)
    , m_field37(0, sByteRange)
    , m_field38(0, s405Field38Range)
    , m_field39(0, s405Field13Range)
    , m_field40(0, s405Field13Range)
    , m_field41(0, s405Field13Range)
    , m_field42(0, s405Field13Range)
    , m_field43(0, s405Field13Range)
    , m_field44(0, sByteRange)
    , m_field45(0, s405Field35Range)
    , m_field46(0, s405Field35Range)
    , m_field47(0, sByteRange)
    , m_field48(0, s405Field48Range)
    , m_field49(0, sByteRange)
    , m_field50(0, s405Field50Range)
    , m_field51(0, sByteRange)
    , m_field52(0, s405Field52Range)
    , m_field53(0, sByteRange)
    , m_field54(0, s405Field54Range)
    , m_field55(0, sByteRange)
    , m_field56(0, s405Field56Range)
    , m_field57(0, sByteRange)
    , m_field58(0, sByteRange)
    , m_field59(0, sByteRange)
    , m_field60(0, s405Field60Range)
    , m_field61(0, s405Field60Range)
    , m_field62(0, s405Field60Range)
    , m_field63(0, s405Field60Range)
    , m_field64(0, s405Field60Range)
    , m_field65(0, s405Field60Range)
    , m_field66(0, s405Field66Range)
    , m_field67(0, s405Field67Range)
    , m_field68(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x405;
    m_fieldCount = 69;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(3);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_statusFields.add(&m_field22);
    m_statusFields.add(&m_field23);
    m_statusFields.add(&m_field24);
    m_statusFields.add(&m_field25);
    m_statusFields.add(&m_field26);
    m_statusFields.add(&m_field27);
    m_statusFields.add(&m_field28);
    m_statusFields.add(&m_field29);
    m_statusFields.add(&m_field30);
    m_statusFields.add(&m_field31);
    m_statusFields.add(&m_field32);
    m_statusFields.add(&m_field33);
    m_statusFields.add(&m_field34);
    m_statusFields.add(&m_field35);
    m_statusFields.add(&m_field36);
    m_statusFields.add(&m_field37);
    m_statusFields.add(&m_field38);
    m_statusFields.add(&m_field39);
    m_statusFields.add(&m_field40);
    m_statusFields.add(&m_field41);
    m_statusFields.add(&m_field42);
    m_statusFields.add(&m_field43);
    m_statusFields.add(&m_field44);
    m_statusFields.add(&m_field45);
    m_statusFields.add(&m_field46);
    m_statusFields.add(&m_field47);
    m_statusFields.add(&m_field48);
    m_statusFields.add(&m_field49);
    m_statusFields.add(&m_field50);
    m_statusFields.add(&m_field51);
    m_statusFields.add(&m_field52);
    m_statusFields.add(&m_field53);
    m_statusFields.add(&m_field54);
    m_statusFields.add(&m_field55);
    m_statusFields.add(&m_field56);
    m_statusFields.add(&m_field57);
    m_statusFields.add(&m_field58);
    m_statusFields.add(&m_field59);
    m_statusFields.add(&m_field60);
    m_statusFields.add(&m_field61);
    m_statusFields.add(&m_field62);
    m_statusFields.add(&m_field63);
    m_statusFields.add(&m_field64);
    m_statusFields.add(&m_field65);
    m_statusFields.add(&m_field66);
    m_statusFields.add(&m_field67);
    m_statusFields.add(&m_field68);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence406::CCarClimateSequence406()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(7)
    , m_field1(0, sByteRange)
    , m_field2(0, s406Field2Range)
    , m_field3(0, s406Field3Range)
    , m_field4(0, sByteRange)
    , m_field5(0, s406Field5Range)
    , m_field6(0, s406Field6Range)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, s406Field9Range)
    , m_field10(0, s406Field10Range)
    , m_field11(0, s406Field11Range)
    , m_field12(0, s406Field12Range)
    , m_field13(0, s406Field13Range)
    , m_field14(0, s406Field14Range)
    , m_field15(0, s406Field15Range)
    , m_field16(0, s406Field16Range)
    , m_field17(0, s406Field17Range)
    , m_field18(0, s406Field18Range)
    , m_field19(0, sByteRange)
    , m_field20(0, s406Field20Range)
    , m_field21(0, s406Field6Range)
    , m_field22(0, s406Field6Range)
    , m_field23(0, s406Field6Range)
    , m_field24(0, s406Field6Range)
    , m_field25(0, s406Field6Range)
    , m_field26(0, sByteRange)
    , m_field27(0, s406Field27Range)
    , m_field28(0, s406Field27Range)
    , m_field29(0, sByteRange)
    , m_field30(0, s406Field30Range)
    , m_field31(0, s406Field6Range)
    , m_field32(0, s406Field6Range)
    , m_field33(0, s406Field6Range)
    , m_field34(0, s406Field6Range)
    , m_field35(0, s406Field6Range)
    , m_field36(0, sByteRange)
    , m_field37(0, s406Field27Range)
    , m_field38(0, s406Field27Range)
    , m_field39(0, sByteRange)
    , m_field40(0, s406Field40Range)
    , m_field41(0, sByteRange)
    , m_field42(0, s406Field42Range)
    , m_field43(0, s406Field43Range)
    , m_field44(0, s406Field44Range)
    , m_field45(0, s406Field45Range)
    , m_field46(0, sByteRange)
    , m_field47(0, sByteRange)
    , m_field48(0, sByteRange)
    , m_field49(0, s406Field49Range)
    , m_field50(0, s406Field49Range)
    , m_field51(0, s406Field49Range)
    , m_field52(0, s406Field49Range)
    , m_field53(0, s406Field49Range)
    , m_field54(0, s406Field49Range)
    , m_field55(0, s406Field55Range)
    , m_field56(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x406;
    m_fieldCount = 57;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_setFields.add(&m_field11);
    m_setFields.add(&m_field12);
    m_setFields.add(&m_field13);
    m_setFields.add(&m_field14);
    m_setFields.add(&m_field15);
    m_setFields.add(&m_field16);
    m_setFields.add(&m_field17);
    m_setFields.add(&m_field18);
    m_setFields.add(&m_field19);
    m_setFields.add(&m_field20);
    m_setFields.add(&m_field21);
    m_setFields.add(&m_field22);
    m_setFields.add(&m_field23);
    m_setFields.add(&m_field24);
    m_setFields.add(&m_field25);
    m_setFields.add(&m_field26);
    m_setFields.add(&m_field27);
    m_setFields.add(&m_field28);
    m_setFields.add(&m_field29);
    m_setFields.add(&m_field30);
    m_setFields.add(&m_field31);
    m_setFields.add(&m_field32);
    m_setFields.add(&m_field33);
    m_setFields.add(&m_field34);
    m_setFields.add(&m_field35);
    m_setFields.add(&m_field36);
    m_setFields.add(&m_field37);
    m_setFields.add(&m_field38);
    m_setFields.add(&m_field39);
    m_setFields.add(&m_field40);
    m_setFields.add(&m_field41);
    m_setFields.add(&m_field42);
    m_setFields.add(&m_field43);
    m_setFields.add(&m_field44);
    m_setFields.add(&m_field45);
    m_setFields.add(&m_field46);
    m_setFields.add(&m_field47);
    m_setFields.add(&m_field48);
    m_setFields.add(&m_field49);
    m_setFields.add(&m_field50);
    m_setFields.add(&m_field51);
    m_setFields.add(&m_field52);
    m_setFields.add(&m_field53);
    m_setFields.add(&m_field54);
    m_setFields.add(&m_field55);
    m_setFields.add(&m_field56);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence409::CCarClimateSequence409()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(7)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s409Field3Range)
    , m_field4(0, s409Field3Range)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, s409Field8Range)
    , m_field9(0, sByteRange)
    , m_field10(0, s409Field10Range)
    , m_field11(0, s409Field11Range)
    , m_field12(0, s409Field12Range)
    , m_field13(0, s409Field13Range)
    , m_field14(0, s409Field14Range)
    , m_field15(0, sByteRange)
    , m_field16(0, s409Field10Range)
    , m_field17(0, s409Field11Range)
    , m_field18(0, s409Field12Range)
    , m_field19(0, s409Field13Range)
    , m_field20(0, s409Field20Range)
    , m_field21(0, sByteRange)
    , m_field22(0, s409Field10Range)
    , m_field23(0, s409Field11Range)
    , m_field24(0, s409Field12Range)
    , m_field25(0, s409Field13Range)
    , m_field26(0, s409Field26Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x409;
    m_fieldCount = 27;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_statusFields.add(&m_field22);
    m_statusFields.add(&m_field23);
    m_statusFields.add(&m_field24);
    m_statusFields.add(&m_field25);
    m_statusFields.add(&m_field26);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence40a::CCarClimateSequence40a()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, s40aField2Range)
    , m_field3(0, s40aField2Range)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, s40aField6Range)
    , m_field7(0, sByteRange)
    , m_field8(0, s40aField8Range)
    , m_field9(0, s40aField9Range)
    , m_field10(0, s40aField10Range)
    , m_field11(0, s40aField11Range)
    , m_field12(0, s40aField12Range)
    , m_field13(0, sByteRange)
    , m_field14(0, s40aField8Range)
    , m_field15(0, s40aField9Range)
    , m_field16(0, s40aField10Range)
    , m_field17(0, s40aField11Range)
    , m_field18(0, s40aField18Range)
    , m_field19(0, sByteRange)
    , m_field20(0, s40aField8Range)
    , m_field21(0, s40aField9Range)
    , m_field22(0, s40aField10Range)
    , m_field23(0, s40aField11Range)
    , m_field24(0, s40aField24Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x40a;
    m_fieldCount = 25;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_setFields.add(&m_field11);
    m_setFields.add(&m_field12);
    m_setFields.add(&m_field13);
    m_setFields.add(&m_field14);
    m_setFields.add(&m_field15);
    m_setFields.add(&m_field16);
    m_setFields.add(&m_field17);
    m_setFields.add(&m_field18);
    m_setFields.add(&m_field19);
    m_setFields.add(&m_field20);
    m_setFields.add(&m_field21);
    m_setFields.add(&m_field22);
    m_setFields.add(&m_field23);
    m_setFields.add(&m_field24);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence40d::CCarClimateSequence40d()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(7)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s40dField3Range)
    , m_field4(0, s40dField4Range)
    , m_field5(0, s40dField5Range)
    , m_field6(0, sByteRange)
    , m_field7(0, s40dField7Range)
    , m_field8(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x40d;
    m_fieldCount = 9;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence40e::CCarClimateSequence40e()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(3)
    , m_field1(0, sByteRange)
    , m_field2(0, s40eField2Range)
    , m_field3(0, s40eField3Range)
    , m_field4(0, s40eField4Range)
    , m_field5(0, s40eField5Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x40e;
    m_fieldCount = 6;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence411::CCarClimateSequence411()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(6)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, s411Field4Range)
    , m_field5(0, sByteRange)
    , m_field6(0, s411Field6Range)
    , m_field7(0, sByteRange)
    , m_field8(0, s411Field8Range)
    , m_field9(0, sByteRange)
    , m_field10(0, s411Field10Range)
    , m_field11(0, sByteRange)
    , m_field12(0, s411Field12Range)
    , m_field13(0, sByteRange)
    , m_field14(0, s411Field14Range)
    , m_field15(0, s411Field15Range)
    , m_field16(0, s411Field16Range)
    , m_field17(0, s411Field16Range)
    , m_field18(0, s411Field16Range)
    , m_field19(0, s411Field16Range)
    , m_field20(0, s411Field16Range)
    , m_field21(0, s411Field21Range)
    , m_field22(0, sByteRange)
    , m_field23(0, sByteRange)
    , m_field24(0, sByteRange)
    , m_field25(0, sByteRange)
    , m_field26(0, sByteRange)
    , m_field27(0, s411Field27Range)
    , m_field28(0, s411Field16Range)
    , m_field29(0, s411Field16Range)
    , m_field30(0, s411Field16Range)
    , m_field31(0, s411Field16Range)
    , m_field32(0, s411Field16Range)
    , m_field33(0, sByteRange)
    , m_field34(0, sByteRange)
    , m_field35(0, s411Field35Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x411;
    m_fieldCount = 36;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_statusFields.add(&m_field22);
    m_statusFields.add(&m_field23);
    m_statusFields.add(&m_field24);
    m_statusFields.add(&m_field25);
    m_statusFields.add(&m_field26);
    m_statusFields.add(&m_field27);
    m_statusFields.add(&m_field28);
    m_statusFields.add(&m_field29);
    m_statusFields.add(&m_field30);
    m_statusFields.add(&m_field31);
    m_statusFields.add(&m_field32);
    m_statusFields.add(&m_field33);
    m_statusFields.add(&m_field34);
    m_statusFields.add(&m_field35);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence412::CCarClimateSequence412()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(3)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, s412Field4Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x412;
    m_fieldCount = 5;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence417::CCarClimateSequence417()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(6)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, s417Field4Range)
    , m_field5(0, sByteRange)
    , m_field6(0, s417Field4Range)
    , m_field7(0, sByteRange)
    , m_field8(0, s417Field4Range)
    , m_field9(0, sByteRange)
    , m_field10(0, s417Field4Range)
    , m_field11(0, sByteRange)
    , m_field12(0, s417Field4Range)
    , m_field13(0, sByteRange)
    , m_field14(0, s417Field4Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x417;
    m_fieldCount = 15;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence418::CCarClimateSequence418()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s418Field3Range)
    , m_field4(0, sByteRange)
    , m_field5(0, s418Field3Range)
    , m_field6(0, sByteRange)
    , m_field7(0, s418Field3Range)
    , m_field8(0, sByteRange)
    , m_field9(0, s418Field3Range)
    , m_field10(0, sByteRange)
    , m_field11(0, s418Field3Range)
    , m_field12(0, sByteRange)
    , m_field13(0, s418Field3Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x418;
    m_fieldCount = 14;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_setFields.add(&m_field11);
    m_setFields.add(&m_field12);
    m_setFields.add(&m_field13);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence419::CCarClimateSequence419()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, s419Field6Range)
    , m_field7(0, sByteRange)
    , m_field8(0, s419Field8Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x419;
    m_fieldCount = 9;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence41a::CCarClimateSequence41a()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(3)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, s41aField4Range)
    , m_field5(0, sByteRange)
    , m_field6(0, s41aField6Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x41a;
    m_fieldCount = 7;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence41b::CCarClimateSequence41b()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s41bField3Range)
    , m_field4(0, s41bField4Range)
    , m_field5(0, s41bField5Range)
    , m_field6(0, s41bField5Range)
    , m_field7(0, s41bField5Range)
    , m_field8(0, s41bField5Range)
    , m_field9(0, sByteRange)
    , m_field10(0, sByteRange)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(0, sByteRange)
    , m_field15(0, sByteRange)
    , m_field16(0, sByteRange)
    , m_field17(0, s41bField17Range)
    , m_field18(0, s41bField18Range)
    , m_field19(0, sByteRange)
    , m_field20(0, s41bField20Range)
    , m_field21(0, s41bField21Range)
    , m_field22(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x41b;
    m_fieldCount = 23;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_statusFields.add(&m_field22);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence41c::CCarClimateSequence41c()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, s41cField1Range)
    , m_field2(0, s41cField1Range)
    , m_field3(0, s41cField1Range)
    , m_field4(0, s41cField1Range)
    , m_field5(0, s41cField5Range)
    , m_field6(0, sByteRange)
    , m_field7(0, s41cField7Range)
    , m_field8(0, s41cField8Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x41c;
    m_fieldCount = 9;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence41d::CCarClimateSequence41d()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s41dField3Range)
    , m_field4(0, s41dField4Range)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, s41dField9Range)
    , m_field10(0, s41dField10Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x41d;
    m_fieldCount = 11;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence41e::CCarClimateSequence41e()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, sByteRange)
    , m_field2(0, s41eField2Range)
    , m_field3(0, s41eField3Range)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, s41eField7Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x41e;
    m_fieldCount = 8;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence443::CCarClimateSequence443()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s443Field3Range)
    , m_field4(0, s443Field4Range)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, s443Field9Range)
    , m_field10(0, s443Field10Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x443;
    m_fieldCount = 11;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence444::CCarClimateSequence444()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, sByteRange)
    , m_field2(0, s444Field2Range)
    , m_field3(0, s444Field3Range)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, s444Field7Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x444;
    m_fieldCount = 8;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence41f::CCarClimateSequence41f()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x41f;
    m_fieldCount = 10;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence420::CCarClimateSequence420()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(3)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x420;
    m_fieldCount = 8;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence421::CCarClimateSequence421()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s421Field3Range)
    , m_field4(0, s421Field3Range)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, s421Field7Range)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
    , m_field10(0, sByteRange)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(0, s421Field14Range)
    , m_field15(0, sByteRange)
    , m_field16(0, sByteRange)
    , m_field17(0, sByteRange)
    , m_field18(0, s421Field18Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x421;
    m_fieldCount = 19;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence422::CCarClimateSequence422()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, s422Field3Range)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
    , m_field10(0, s422Field10Range)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, s422Field13Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x422;
    m_fieldCount = 14;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_setFields.add(&m_field11);
    m_setFields.add(&m_field12);
    m_setFields.add(&m_field13);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence425::CCarClimateSequence425()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sByteRange)
    , m_field8(0, sByteRange)
    , m_field9(0, s425Field9Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x425;
    m_fieldCount = 10;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence426::CCarClimateSequence426()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, sByteRange)
    , m_field7(0, s426Field7Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x426;
    m_fieldCount = 8;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence428::CCarClimateSequence428()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sWordRange)
    , m_field4(0, sByteRange)
    , m_field5(0, s428Field5Range)
    , m_field6(0, s428Field6Range)
    , m_field7(0, sByteRange)
    , m_field8(0, s428Field8Range)
    , m_field9(0, s428Field9Range)
    , m_field10(0, sByteRange)
    , m_field11(0, s428Field11Range)
    , m_field12(0, s428Field12Range)
    , m_field13(0, sByteRange)
    , m_field14(0, sByteRange)
    , m_field15(0, s428Field15Range)
    , m_field16(0, s428Field16Range)
    , m_field17(0, sWordRange)
    , m_field18(0, sWordRange)
    , m_field19(0, s428Field19Range)
    , m_field20(0, s428Field20Range)
    , m_field21(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x428;
    m_fieldCount = 22;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence429::CCarClimateSequence429()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, s429Field1Range)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sByteRange)
    , m_field6(0, s429Field6Range)
    , m_field7(0, s429Field7Range)
    , m_field8(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x429;
    m_fieldCount = 9;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence42a::CCarClimateSequence42a()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, s42aField4Range)
    , m_field5(0, s42aField5Range)
    , m_field6(0, s42aField6Range)
    , m_field7(0, s42aField7Range)
    , m_field8(0, s42aField7Range)
    , m_field9(0, s42aField9Range)
    , m_field10(0, sByteRange)
    , m_field11(0, sByteRange)
    , m_field12(0, sByteRange)
    , m_field13(0, sByteRange)
    , m_field14(0, s42aField4Range)
    , m_field15(0, s42aField5Range)
    , m_field16(0, s42aField6Range)
    , m_field17(0, s42aField7Range)
    , m_field18(0, s42aField18Range)
    , m_field19(0, s42aField19Range)
    , m_field20(0, sByteRange)
    , m_field21(0, s42aField4Range)
    , m_field22(0, s42aField5Range)
    , m_field23(0, s42aField6Range)
    , m_field24(0, s42aField7Range)
    , m_field25(0, s42aField25Range)
    , m_field26(0, s42aField26Range)
    , m_field27(0, sByteRange)
    , m_field28(0, s42aField4Range)
    , m_field29(0, s42aField5Range)
    , m_field30(0, s42aField6Range)
    , m_field31(0, s42aField7Range)
    , m_field32(0, s42aField32Range)
    , m_field33(0, s42aField33Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x42a;
    m_fieldCount = 34;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_statusFields.add(&m_field13);
    m_statusFields.add(&m_field14);
    m_statusFields.add(&m_field15);
    m_statusFields.add(&m_field16);
    m_statusFields.add(&m_field17);
    m_statusFields.add(&m_field18);
    m_statusFields.add(&m_field19);
    m_statusFields.add(&m_field20);
    m_statusFields.add(&m_field21);
    m_statusFields.add(&m_field22);
    m_statusFields.add(&m_field23);
    m_statusFields.add(&m_field24);
    m_statusFields.add(&m_field25);
    m_statusFields.add(&m_field26);
    m_statusFields.add(&m_field27);
    m_statusFields.add(&m_field28);
    m_statusFields.add(&m_field29);
    m_statusFields.add(&m_field30);
    m_statusFields.add(&m_field31);
    m_statusFields.add(&m_field32);
    m_statusFields.add(&m_field33);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence42b::CCarClimateSequence42b()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(6)
    , m_field1(0, sByteRange)
    , m_field2(0, s42bField2Range)
    , m_field3(0, s42bField3Range)
    , m_field4(0, s42bField4Range)
    , m_field5(0, s42bField5Range)
    , m_field6(0, s42bField5Range)
    , m_field7(0, s42bField7Range)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
    , m_field10(0, sByteRange)
    , m_field11(0, s42bField2Range)
    , m_field12(0, s42bField3Range)
    , m_field13(0, s42bField4Range)
    , m_field14(0, s42bField5Range)
    , m_field15(0, s42bField15Range)
    , m_field16(0, s42bField16Range)
    , m_field17(0, sByteRange)
    , m_field18(0, s42bField2Range)
    , m_field19(0, s42bField3Range)
    , m_field20(0, s42bField4Range)
    , m_field21(0, s42bField5Range)
    , m_field22(0, s42bField22Range)
    , m_field23(0, s42bField23Range)
    , m_field24(0, sByteRange)
    , m_field25(0, s42bField2Range)
    , m_field26(0, s42bField3Range)
    , m_field27(0, s42bField4Range)
    , m_field28(0, s42bField5Range)
    , m_field29(0, s42bField29Range)
    , m_field30(0, s42bField30Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x42b;
    m_fieldCount = 31;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_setFields.add(&m_field11);
    m_setFields.add(&m_field12);
    m_setFields.add(&m_field13);
    m_setFields.add(&m_field14);
    m_setFields.add(&m_field15);
    m_setFields.add(&m_field16);
    m_setFields.add(&m_field17);
    m_setFields.add(&m_field18);
    m_setFields.add(&m_field19);
    m_setFields.add(&m_field20);
    m_setFields.add(&m_field21);
    m_setFields.add(&m_field22);
    m_setFields.add(&m_field23);
    m_setFields.add(&m_field24);
    m_setFields.add(&m_field25);
    m_setFields.add(&m_field26);
    m_setFields.add(&m_field27);
    m_setFields.add(&m_field28);
    m_setFields.add(&m_field29);
    m_setFields.add(&m_field30);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence42c::CCarClimateSequence42c()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(4)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, sByteRange)
    , m_field5(0, sWordRange)
    , m_field6(0, sByteRange)
    , m_field7(0, sWordRange)
    , m_field8(0, sByteRange)
    , m_field9(0, sByteRange)
    , m_field10(0, sWordRange)
    , m_field11(0, sByteRange)
    , m_field12(0, sWordRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x42c;
    m_fieldCount = 13;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence42d::CCarClimateSequence42d()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(2)
    , m_field1(0, sByteRange)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x42d;
    m_fieldCount = 2;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence42f::CCarClimateSequence42f()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(5)
    , m_field1(0, sByteRange)
    , m_field2(0, sByteRange)
    , m_field3(0, sByteRange)
    , m_field4(0, s42fField4Range)
    , m_field5(0, s42fField5Range)
    , m_field6(0, s42fField6Range)
    , m_field7(0, s42fField7Range)
    , m_field8(0, s42fField8Range)
    , m_field9(0, s42fField9Range)
    , m_field10(0, s42fField10Range)
    , m_field11(0, s42fField11Range)
    , m_field12(0, s42fField12Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 1;
    m_functionId = 0x42f;
    m_fieldCount = 13;
    m_opTypes = 0x9000;
    m_statusFields.setAccess(2);
    m_statusFields.add(&m_field0);
    m_statusFields.add(&m_field1);
    m_statusFields.add(&m_field2);
    m_statusFields.add(&m_field3);
    m_statusFields.add(&m_field4);
    m_statusFields.add(&m_field5);
    m_statusFields.add(&m_field6);
    m_statusFields.add(&m_field7);
    m_statusFields.add(&m_field8);
    m_statusFields.add(&m_field9);
    m_statusFields.add(&m_field10);
    m_statusFields.add(&m_field11);
    m_statusFields.add(&m_field12);
    m_setFields.setAccess(0);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}

CCarClimateSequence430::CCarClimateSequence430()
    : CMostSequenceProperty(getMostConnection(getMostDevice()))
    , m_field0(3)
    , m_field1(0, sByteRange)
    , m_field2(0, s430Field2Range)
    , m_field3(0, s430Field3Range)
    , m_field4(0, s430Field4Range)
    , m_field5(0, s430Field5Range)
    , m_field6(0, s430Field6Range)
    , m_field7(0, s430Field7Range)
    , m_field8(0, s430Field8Range)
    , m_field9(0, s430Field9Range)
    , m_field10(0, s430Field10Range)
{
    m_10 = 1;
    m_14 = 0;
    m_e8 = 0;
    m_functionId = 0x430;
    m_fieldCount = 11;
    m_opTypes = 0x8001;
    m_statusFields.setAccess(0);
    m_setFields.setAccess(2);
    m_setFields.add(&m_field0);
    m_setFields.add(&m_field1);
    m_setFields.add(&m_field2);
    m_setFields.add(&m_field3);
    m_setFields.add(&m_field4);
    m_setFields.add(&m_field5);
    m_setFields.add(&m_field6);
    m_setFields.add(&m_field7);
    m_setFields.add(&m_field8);
    m_setFields.add(&m_field9);
    m_setFields.add(&m_field10);
    m_changeFields.setAccess(0);
    m_fieldRange.set(m_fieldCount, 0);
    m_changeRange.set(m_fieldCount, 0);
    m_setRange.set(m_setParameters.count(), 0);
    m_getRange.set(m_getParameters.count(), 0);
}
