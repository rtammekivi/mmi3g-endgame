/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGMmeRipRequest.h"

extern const char nameUnknown[] __asm__("s_094fefac");
extern const char nameNone[] __asm__("s_094fefc0");
extern const char nameSetDestById[] __asm__("s_094fefd4");
extern const char nameSetDestByName[] __asm__("s_094feff4");
extern const char nameSetEncodeFormat[] __asm__("s_094ff014");
extern const char nameRipSingle[] __asm__("s_094ff038");
extern const char nameRipMultiple[] __asm__("s_094ff054");
extern const char nameAbortSingle[] __asm__("s_094ff070");
extern const char nameAbortMultiple[] __asm__("s_094ff08c");
extern const char nameAbortAll[] __asm__("s_094ff0ac");
extern const char nameSuspendRip[] __asm__("s_094ff0c8");
extern const char nameResumeRip[] __asm__("s_094ff0e4");
extern const char nameSetRipmode[] __asm__("s_094ff100");
extern const char nameMoveFile[] __asm__("s_094ff11c");
extern const char nameDeleteFile[] __asm__("s_094ff138");
extern const char nameDeleteMultipleFiles[] __asm__("s_094ff154");
extern const char nameDeleteFolder[] __asm__("s_094ff17c");
extern const char nameSetTemplate[] __asm__("s_094ff19c");
extern const char nameSetMetadata[] __asm__("s_094ff1b8");

const char *CGMmeRipRequest::typeName() const
{
    const char *name = nameUnknown;
    switch (m_type) {
    case RIPREQUESTTYPE_NONE:
        name = nameNone;
        break;
    case RIPREQUESTTYPE_SET_DEST_BY_ID:
        name = nameSetDestById;
        break;
    case RIPREQUESTTYPE_SET_DEST_BY_NAME:
        name = nameSetDestByName;
        break;
    case RIPREQUESTTYPE_SET_ENCODE_FORMAT:
        name = nameSetEncodeFormat;
        break;
    case RIPREQUESTTYPE_RIP_SINGLE:
        name = nameRipSingle;
        break;
    case RIPREQUESTTYPE_RIP_MULTIPLE:
        name = nameRipMultiple;
        break;
    case RIPREQUESTTYPE_ABORT_SINGLE:
        name = nameAbortSingle;
        break;
    case RIPREQUESTTYPE_ABORT_MULTIPLE:
        name = nameAbortMultiple;
        break;
    case RIPREQUESTTYPE_ABORT_ALL:
        name = nameAbortAll;
        break;
    case RIPREQUESTTYPE_SUSPEND_RIP:
        name = nameSuspendRip;
        break;
    case RIPREQUESTTYPE_RESUME_RIP:
        name = nameResumeRip;
        break;
    case RIPREQUESTTYPE_SET_RIPMODE:
        name = nameSetRipmode;
        break;
    case RIPREQUESTTYPE_MOVE_FILE:
        name = nameMoveFile;
        break;
    case RIPREQUESTTYPE_DELETE_FILE:
        name = nameDeleteFile;
        break;
    case RIPREQUESTTYPE_DELETE_MULTIPLE_FILES:
        name = nameDeleteMultipleFiles;
        break;
    case RIPREQUESTTYPE_DELETE_FOLDER:
        name = nameDeleteFolder;
        break;
    case RIPREQUESTTYPE_SET_TEMPLATE:
        name = nameSetTemplate;
        break;
    case RIPREQUESTTYPE_SET_METADATA:
        name = nameSetMetadata;
        break;
    }
    return name;
}
