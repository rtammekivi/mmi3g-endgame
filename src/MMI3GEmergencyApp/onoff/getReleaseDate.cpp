#include <string.h>
#include "swdl/CSwdlString.hpp"

Int32 parseDate(CSwdlString const& text, bool isLong);

Int32 getReleaseDate(char const* pHeader)
{
    for (Int32 i = 0; i < 256; ++i)
    {
        char const* pEntry = pHeader + i;
        if (memcmp(pEntry, ".HGD", 4) == 0)
        {
            return parseDate(CSwdlString(pEntry + 8), true);
        }
    }
    return 0;
}
