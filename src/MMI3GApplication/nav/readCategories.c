/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

typedef struct {
    char m_options[56];
    int m_kinds[8];
    int m_count;
} SMostCategories;

int readCategories(SMostCategories *categories, int kind) __asm__("FUN_0938c80c");

enum { AnyKind = -1, FirstGroup = 1024, LastGroup = 1279, FirstBrand = 1281, LastBrand = 4095 };

static inline void setCategory(SMostCategories *categories, int kind)
{
    categories->m_options[0] = 0;
    categories->m_kinds[0] = kind;
    categories->m_count = 1;
}

int readCategories(SMostCategories *categories, int kind)
{
    if (!categories)
        return -1;
    if (kind >= FirstBrand && kind <= LastBrand) {
        categories->m_kinds[0] = kind - FirstBrand;
        categories->m_options[0] = 0;
        categories->m_count = 1;
        return 0;
    }
    if (kind >= FirstGroup && kind <= LastGroup) {
        setCategory(categories, kind - FirstGroup);
        return 0;
    }
    categories->m_count = 0;
    categories->m_kinds[0] = AnyKind;
    categories->m_options[0] = 0;
    switch (kind) {
    case 0x12:
        setCategory(categories, 73);
        break;
    case 0x11:
        setCategory(categories, 1);
        break;
    case 0x13:
        setCategory(categories, 2);
        break;
    case 0x14:
        setCategory(categories, 72);
        break;
    case 0x15:
        setCategory(categories, 18);
        break;
    case 0x16:
        setCategory(categories, 29);
        break;
    case 0x17:
        setCategory(categories, 46);
        break;
    case 0x18:
        setCategory(categories, 31);
        break;
    case 0x19:
        setCategory(categories, 57);
        break;
    case 0x1a:
        setCategory(categories, 33);
        break;
    case 0x1b:
        setCategory(categories, 54);
        break;
    case 0x1c:
        setCategory(categories, 45);
        break;
    case 0x1e:
        setCategory(categories, 17);
        break;
    case 0x1f:
        setCategory(categories, 7);
        break;
    case 0x20:
        setCategory(categories, 15);
        break;
    case 0x21:
        categories->m_kinds[0] = 74;
        categories->m_options[0] = 0;
        categories->m_options[1] = 0;
        categories->m_kinds[1] = 40;
        categories->m_options[2] = 0;
        categories->m_kinds[2] = 39;
        categories->m_kinds[3] = 38;
        categories->m_options[3] = 0;
        categories->m_count = 4;
        break;
    case 0x25:
        setCategory(categories, 21);
        break;
    case 0x26:
        setCategory(categories, 5);
        break;
    case 0x27:
        setCategory(categories, 56);
        break;
    case 0x28:
        setCategory(categories, 6);
        break;
    case 0x1d:
        setCategory(categories, 10);
        break;
    case 0x24:
        setCategory(categories, 20);
        break;
    case 0x23:
        setCategory(categories, 91);
        break;
    case 0x29:
        setCategory(categories, 96);
        break;
    case 0x40:
        setCategory(categories, 110);
        break;
    case 0x41:
        setCategory(categories, 84);
        break;
    case 0x42:
        setCategory(categories, 144);
        break;
    case 0x43:
        setCategory(categories, 82);
        break;
    case 0x44:
        setCategory(categories, 153);
        break;
    case 0x45:
        setCategory(categories, 146);
        break;
    case 0x46:
        setCategory(categories, 80);
        break;
    case 0x47:
        setCategory(categories, 111);
        break;
    case 0x48:
        setCategory(categories, 131);
        break;
    case 0x49:
        setCategory(categories, 112);
        break;
    case 0x4a:
        setCategory(categories, 81);
        break;
    case 0x4b:
        setCategory(categories, 117);
        break;
    case 0x4c:
        setCategory(categories, 77);
        break;
    case 0x4d:
        setCategory(categories, 118);
        break;
    case 0x4e:
        setCategory(categories, 119);
        break;
    case 0x4f:
        setCategory(categories, 113);
        break;
    case 0x50:
        setCategory(categories, 133);
        break;
    case 0x51:
        setCategory(categories, 122);
        break;
    case 0x53:
        setCategory(categories, 69);
        break;
    case 0x54:
        setCategory(categories, 123);
        break;
    case 0x55:
        setCategory(categories, 124);
        break;
    case 0x56:
        setCategory(categories, 114);
        break;
    case 0x57:
        setCategory(categories, 125);
        break;
    case 0x58:
        setCategory(categories, 79);
        break;
    case 0x59:
        setCategory(categories, 126);
        break;
    case 0x5a:
        setCategory(categories, 83);
        break;
    case 0x5b:
        setCategory(categories, 78);
        break;
    case 0x5c:
        setCategory(categories, 127);
        break;
    case 0x5d:
        setCategory(categories, 115);
        break;
    case 0x5e:
        setCategory(categories, 116);
        break;
    case 0x5f:
        setCategory(categories, 129);
        break;
    case 0x60:
        setCategory(categories, 85);
        break;
    case 0x61:
        setCategory(categories, 130);
        break;
    case 0x500:
        setCategory(categories, AnyKind);
        break;
    case 0x501:
        setCategory(categories, AnyKind);
        break;
    default:
        setCategory(categories, AnyKind);
        return -1;
    }
    return 0;
}
