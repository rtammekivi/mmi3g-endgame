/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SInterfaceId {
    int m_id;
};

extern const SInterfaceId bitmapId __asm__("d_09d11424");
extern const SInterfaceId styledFontId __asm__("d_09d114d4");
extern const SInterfaceId fontId __asm__("d_09d11554");
extern const SInterfaceId imageId __asm__("d_09d1151c");
extern const SInterfaceId textId __asm__("d_09d115f4");

class CQueryableBitmapBase {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e6215c");
};

class CQueryableBitmap : public CQueryableBitmapBase {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e62644");
};

void *CQueryableBitmap::queryInterface(const SInterfaceId &id)
{
    if (&id == &bitmapId)
        return this;
    return CQueryableBitmapBase::queryInterface(id);
}

class CQueryableFontBase {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e71364");
};

class CQueryableFont : public CQueryableFontBase {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e6f404");
};

void *CQueryableFont::queryInterface(const SInterfaceId &id)
{
    if (&id == &fontId)
        return this;
    return CQueryableFontBase::queryInterface(id);
}

class CQueryableStyledFont : public CQueryableFont {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e69f04");
};

void *CQueryableStyledFont::queryInterface(const SInterfaceId &id)
{
    if (&id == &styledFontId)
        return this;
    return CQueryableFont::queryInterface(id);
}

class CQueryableImage {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e6c20c");
};

void *CQueryableImage::queryInterface(const SInterfaceId &id)
{
    if (&id == &imageId)
        return this;
    return 0;
}

class CQueryableText {
public:
    void *queryInterface(const SInterfaceId &id) __asm__("FUN_08e7298c");
};

void *CQueryableText::queryInterface(const SInterfaceId &id)
{
    if (&id == &textId)
        return this;
    return 0;
}
