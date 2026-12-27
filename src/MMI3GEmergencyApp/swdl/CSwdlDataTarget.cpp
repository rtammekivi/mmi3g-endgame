#include "swdl/CSwdlFile.hpp"

bool CSwdlDataTarget::writeText(CSwdlString const& text)
{
    char const* pText = text.getBuffer();
    return write(pText, text.length());
}
