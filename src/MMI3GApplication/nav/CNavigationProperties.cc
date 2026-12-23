/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBFunctionPropUnclassifiedC2Ev=0x08098884 _ZN13CHBParaNumberC1EaRK17CHBParaNumberInfo=0x0809c8cc _ZN13CHBParaNumberC1EhRK17CHBParaNumberInfo=0x0809ca50 _ZN13CHBParaNumberC1EiRK17CHBParaNumberInfo=0x0809cdf4 _ZN13CHBParaNumberC1EjRK17CHBParaNumberInfo=0x0809cf20 _ZN13CHBParaNumberC1EsRK17CHBParaNumberInfo=0x0809cb14 _ZN13CHBParaNumberC1EtRK17CHBParaNumberInfo=0x0809cc98 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN13CHBParaStreamC1Ev=0x0809b87c _ZN13CHBParaStreamC1Ej=0x0809b8c0 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN22CNavigationFunction116C1Ev=0x08df6974 _ZTV22CNavigationFunction116=0x0985c0d0 _ZN22CNavigationFunction231C1Ev=0x08df6d9c _ZTV22CNavigationFunction231=0x0985c1c0 _ZN22CNavigationFunction433C1Ev=0x08df7350 _ZTV22CNavigationFunction433=0x0985c2b0 _ZN22CNavigationFunction235C1Ev=0x08df7904 _ZTV22CNavigationFunction235=0x0985c3a0 _ZN22CNavigationFunction237C1Ev=0x08df7cb8 _ZTV22CNavigationFunction237=0x0985c490 _ZN22CNavigationFunction238C1Ev=0x08df7eac _ZTV22CNavigationFunction238=0x0985c508 _ZN22CNavigationFunction43AC1Ev=0x08df83f4 _ZTV22CNavigationFunction43A=0x0985c5f8 _ZN22CNavigationFunction43BC1Ev=0x08df8688 _ZTV22CNavigationFunction43B=0x0985c670 _ZN22CNavigationFunction43FC1Ev=0x08df8c2c _ZTV22CNavigationFunction43F=0x0985c7f8 _ZN22CNavigationFunction440C1Ev=0x08df9bb8 _ZTV22CNavigationFunction440=0x0985c980 _ZN22CNavigationFunctionD18C1Ev=0x08dfa500 _ZTV22CNavigationFunctionD18=0x0985c9f8 _ZN22CNavigationFunctionC42C1Ev=0x08dfaa54 _ZTV22CNavigationFunctionC42=0x0985cae8 _ZN22CNavigationFunctionC43C1Ev=0x08dfb1c8 _ZTV22CNavigationFunctionC43=0x0985cb60 _ZN22CNavigationFunction243C1Ev=0x08dfb390 _ZTV22CNavigationFunction243=0x0985cbd8 _ZN22CNavigationFunctionF46C1Ev=0x08dfbdac _ZTV22CNavigationFunctionF46=0x0985cd80 _ZN22CNavigationFunctionF47C1Ev=0x08dfc4b0 _ZTV22CNavigationFunctionF47=0x0985cdf8 _ZN22CNavigationFunctionF56C1Ev=0x08dff338 _ZTV22CNavigationFunctionF56=0x0985d3a8 */
#include "CNavigationFunctions.h"

CNavigationFunction116::CNavigationFunction116()
    : m_item1((unsigned char)0, uint8Info),
      m_item2((unsigned char)0, uint8Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x116;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item1);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(2, 0);
}

CNavigationFunction231::CNavigationFunction231()
    : m_item1((unsigned char)0, uint8Info),
      m_item2((unsigned char)0, uint8Info),
      m_item3((unsigned short)0, uint16Info),
      m_item4((unsigned char)0, uint8Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x231;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9003;
    m_statusParams.reserve(4);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_setParams.reserve(3);
    m_setParams.append(&m_item1);
    m_setParams.append(&m_item2);
    m_setParams.append(&m_item3);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(4, 0);
}

CNavigationFunction433::CNavigationFunction433()
    : m_item1((unsigned char)0, uint8Info),
      m_item2((unsigned char)0, uint8Info),
      m_item3((unsigned short)0, uint16Info),
      m_item4((unsigned char)0, uint8Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x433;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9003;
    m_statusParams.reserve(4);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_setParams.reserve(3);
    m_setParams.append(&m_item1);
    m_setParams.append(&m_item2);
    m_setParams.append(&m_item3);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(4, 0);
}

CNavigationFunction235::CNavigationFunction235()
    : m_item1((unsigned char)0, navigationInfo2)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x235;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9007;
    m_statusParams.reserve(1);
    m_statusParams.append(&m_item1);
    m_setParams.reserve(1);
    m_setParams.append(&m_item1);
    m_setGetParams.reserve(1);
    m_setGetParams.append(&m_item1);
    m_getParams.reserve(1);
    m_statusMask.resize(1, 0);
}

CNavigationFunction237::CNavigationFunction237()
    : m_item1((unsigned char)0, navigationInfo3)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x237;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9007;
    m_statusParams.reserve(1);
    m_statusParams.append(&m_item1);
    m_setParams.reserve(1);
    m_setParams.append(&m_item1);
    m_setGetParams.reserve(1);
    m_setGetParams.append(&m_item1);
    m_getParams.reserve(1);
    m_statusMask.resize(1, 0);
}

CNavigationFunction238::CNavigationFunction238()
    : m_item1((unsigned char)0, uint8Info),
      m_item2((unsigned char)0, uint8Info),
      m_item3((unsigned char)0, uint8Info),
      m_item4((unsigned char)0, uint8Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x238;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(4);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(4, 0);
}

CNavigationFunction43A::CNavigationFunction43A()
    : m_item1((unsigned char)0, uint8Info),
      m_item2(1023u)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x43a;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_getParams.append(&m_item1);
    m_statusMask.resize(2, 0);
}

CNavigationFunction43B::CNavigationFunction43B()
    : m_item1((unsigned char)0, navigationInfo4)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x43b;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9007;
    m_statusParams.reserve(1);
    m_statusParams.append(&m_item1);
    m_setParams.reserve(1);
    m_setParams.append(&m_item1);
    m_setGetParams.reserve(1);
    m_setGetParams.append(&m_item1);
    m_getParams.reserve(1);
    m_statusMask.resize(1, 0);
}

CNavigationFunction43F::CNavigationFunction43F()
    : m_item1((unsigned short)0, uint16Info),
      m_item2((unsigned short)0, uint16Info),
      m_item3((unsigned char)1, navigationInfo6),
      m_item4((unsigned char)1, navigationInfo7),
      m_item5((unsigned char)0, navigationInfo8),
      m_item6((unsigned char)0, navigationInfo9),
      m_item7((unsigned char)0, navigationInfo9),
      m_item8((signed char)-12, navigationInfo10),
      m_item9((signed char)-59, navigationInfo11),
      m_item10((signed char)-12, navigationInfo10),
      m_item11((signed char)-59, navigationInfo11),
      m_item12((signed char)-12, navigationInfo10),
      m_item13((signed char)-59, navigationInfo11),
      m_item14((unsigned char)0, uint8Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x43f;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9003;
    m_statusParams.reserve(14);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_statusParams.append(&m_item5);
    m_statusParams.append(&m_item6);
    m_statusParams.append(&m_item7);
    m_statusParams.append(&m_item8);
    m_statusParams.append(&m_item9);
    m_statusParams.append(&m_item10);
    m_statusParams.append(&m_item11);
    m_statusParams.append(&m_item12);
    m_statusParams.append(&m_item13);
    m_statusParams.append(&m_item14);
    m_setParams.reserve(14);
    m_setParams.append(&m_item1);
    m_setParams.append(&m_item2);
    m_setParams.append(&m_item3);
    m_setParams.append(&m_item4);
    m_setParams.append(&m_item5);
    m_setParams.append(&m_item6);
    m_setParams.append(&m_item7);
    m_setParams.append(&m_item8);
    m_setParams.append(&m_item9);
    m_setParams.append(&m_item10);
    m_setParams.append(&m_item11);
    m_setParams.append(&m_item12);
    m_setParams.append(&m_item13);
    m_setParams.append(&m_item14);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(14, 0);
}

CNavigationFunction440::CNavigationFunction440()
    : m_item1(INT32_MINIMUM, int32Info),
      m_item2(INT32_MINIMUM, int32Info),
      m_item3((unsigned char)0, uint8Info),
      m_item4((unsigned char)10, navigationInfo12),
      m_item5((unsigned char)10, navigationInfo12),
      m_item6((short)-32768, int16Info),
      m_item7((unsigned char)0, uint8Info),
      m_item8((signed char)-128, int8Info),
      m_item9((unsigned short)0, uint16Info),
      m_item10((unsigned char)1, navigationInfo13),
      m_item11((unsigned char)1, navigationInfo14),
      m_item12((unsigned char)0, navigationInfo15),
      m_item13((unsigned char)0, navigationInfo16),
      m_item14((unsigned char)0, navigationInfo16)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x440;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(14);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_statusParams.append(&m_item5);
    m_statusParams.append(&m_item6);
    m_statusParams.append(&m_item7);
    m_statusParams.append(&m_item8);
    m_statusParams.append(&m_item9);
    m_statusParams.append(&m_item10);
    m_statusParams.append(&m_item11);
    m_statusParams.append(&m_item12);
    m_statusParams.append(&m_item13);
    m_statusParams.append(&m_item14);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(14, 0);
}

CNavigationFunctionD18::CNavigationFunctionD18()
    : m_item1((unsigned char)0, uint8Info),
      m_item2((unsigned char)0, uint8Info),
      m_item3((unsigned char)0, uint8Info),
      m_item4((short)-32768, int16Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0xd18;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(4);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(4, 0);
}

CNavigationFunctionC42::CNavigationFunctionC42()
    : m_item1((unsigned char)0, uint8Info),
      m_item2(INT32_MINIMUM, int32Info),
      m_item3(INT32_MINIMUM, int32Info),
      m_item4((short)-32768, int16Info),
      m_item5((unsigned char)0, uint8Info),
      m_item6(INT32_MINIMUM, int32Info),
      m_item7(INT32_MINIMUM, int32Info),
      m_item8(INT32_MINIMUM, int32Info),
      m_item9(INT32_MINIMUM, int32Info),
      m_item10(INT32_MINIMUM, int32Info),
      m_item11(INT32_MINIMUM, int32Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0xc42;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(11);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_statusParams.append(&m_item5);
    m_statusParams.append(&m_item6);
    m_statusParams.append(&m_item7);
    m_statusParams.append(&m_item8);
    m_statusParams.append(&m_item9);
    m_statusParams.append(&m_item10);
    m_statusParams.append(&m_item11);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(11, 0);
}

CNavigationFunctionC43::CNavigationFunctionC43()
    : m_item1(INT32_MINIMUM, int32Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0xc43;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(1);
    m_statusParams.append(&m_item1);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(1, 0);
}

CNavigationFunction243::CNavigationFunction243()
    : m_item1((unsigned short)0, uint16Info),
      m_item2(INT32_MINIMUM, int32Info),
      m_item3(INT32_MINIMUM, int32Info),
      m_item4((unsigned char)0, uint8Info),
      m_item5((short)-32768, int16Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0x243;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x1003;
    m_statusParams.reserve(5);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_statusParams.append(&m_item5);
    m_setParams.reserve(5);
    m_setParams.append(&m_item1);
    m_setParams.append(&m_item2);
    m_setParams.append(&m_item3);
    m_setParams.append(&m_item4);
    m_setParams.append(&m_item5);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(5, 0);
}

CNavigationFunctionF46::CNavigationFunctionF46()
    : m_item1(INT32_MINIMUM, int32Info),
      m_item2(INT32_MINIMUM, int32Info),
      m_item3((unsigned short)0, uint16Info),
      m_item4(0u, uint32Info),
      m_item5(0),
      m_item6(INT32_MINIMUM, int32Info),
      m_item7(INT32_MINIMUM, int32Info),
      m_item8(INT32_MINIMUM, int32Info),
      m_item9(INT32_MINIMUM, int32Info),
      m_item10(16u)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0xf46;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(10);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_statusParams.append(&m_item5);
    m_statusParams.append(&m_item6);
    m_statusParams.append(&m_item7);
    m_statusParams.append(&m_item8);
    m_statusParams.append(&m_item9);
    m_statusParams.append(&m_item10);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(10, 0);
}

CNavigationFunctionF47::CNavigationFunctionF47()
    : m_item1(INT32_MINIMUM, int32Info)
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0xf47;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9003;
    m_statusParams.reserve(1);
    m_statusParams.append(&m_item1);
    m_setParams.reserve(1);
    m_setParams.append(&m_item1);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(1, 0);
}

CNavigationFunctionF56::CNavigationFunctionF56()
    : m_item1(INT32_MINIMUM, int32Info),
      m_item2(INT32_MINIMUM, int32Info),
      m_item3(INT32_MINIMUM, int32Info),
      m_item4(INT32_MINIMUM, int32Info),
      m_item5()
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_functionId = 0xf56;
    m_196 = 0;
    m_204 = 0;
    m_20 = 0x9002;
    m_statusParams.reserve(5);
    m_statusParams.append(&m_item1);
    m_statusParams.append(&m_item2);
    m_statusParams.append(&m_item3);
    m_statusParams.append(&m_item4);
    m_statusParams.append(&m_item5);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_getParams.reserve(1);
    m_statusMask.resize(5, 0);
}
