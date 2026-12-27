#include "swdl/CASWDLMetaInfo.hpp"
#include "swdl/metaInfoScanner.hpp"

Int32 scanMetaInfo(CSwdlString* pToken, CASWDLMetaInfoParser*)
{
    Int32 token = scanMetaInfoToken();
    if (pToken != 0)
    {
        *pToken = metaInfoToken.mText;
    }
    return token;
}

CASWDLMetaInfoParser::CASWDLMetaInfoParser(UInt8 const* pData, UInt32 size)
    : mpSections(0)
{
    metaInfoPosition = 0;
    metaInfoLength = size;
    metaInfoText = reinterpret_cast<char const*>(pData);
}

Int32 CASWDLMetaInfoParser::parse(CMetaInfoSections* pSections)
{
    metaInfoLine = 1;
    mpSections = pSections;
    return parseMetaInfo(this);
}
