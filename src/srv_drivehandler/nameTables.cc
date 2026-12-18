/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

struct NamePair {
    int key;
    const char *name;
};

extern const char *nameUnknown __asm__("d_0807fb38");

extern const char *name807fc9c __asm__("d_0807fc9c");
extern const char *name807fc98 __asm__("d_0807fc98");
extern const char *name807fc94 __asm__("d_0807fc94");
extern const char *name807fc90 __asm__("d_0807fc90");
extern const char *name807fc8c __asm__("d_0807fc8c");
extern const char *name807fc88 __asm__("d_0807fc88");
extern const char *name807fc84 __asm__("d_0807fc84");
extern const char *name807fc80 __asm__("d_0807fc80");
extern const char *name807fbe4 __asm__("d_0807fbe4");
const char *name0806d514(int key) __asm__("FUN_0806d514");

const char *name0806d514(int key)
{
    NamePair t[9] = {
        { 0, name807fc9c },
        { 1, name807fc98 },
        { 2, name807fc94 },
        { 4, name807fc90 },
        { 8, name807fc8c },
        { 16, name807fc88 },
        { 32, name807fc84 },
        { 64, name807fc80 },
        { 128, name807fbe4 },
    };
    for (unsigned i = 0; i < 9; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fbec __asm__("d_0807fbec");
extern const char *name807fbe8 __asm__("d_0807fbe8");
const char *name0806d608(int key) __asm__("FUN_0806d608");

const char *name0806d608(int key)
{
    NamePair t[2] = {
        { 0, name807fbec },
        { 1, name807fbe8 },
    };
    for (unsigned i = 0; i < 2; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc60 __asm__("d_0807fc60");
extern const char *name807fc5c __asm__("d_0807fc5c");
extern const char *name807fc58 __asm__("d_0807fc58");
extern const char *name807fc54 __asm__("d_0807fc54");
extern const char *name807fc50 __asm__("d_0807fc50");
extern const char *name807fc4c __asm__("d_0807fc4c");
extern const char *name807fc48 __asm__("d_0807fc48");
const char *name0806d660(int key) __asm__("FUN_0806d660");

const char *name0806d660(int key)
{
    NamePair t[7] = {
        { 0, name807fc60 },
        { 1, name807fc5c },
        { 2, name807fc58 },
        { 3, name807fc54 },
        { 4, name807fc50 },
        { 5, name807fc4c },
        { 6, name807fc48 },
    };
    for (unsigned i = 0; i < 7; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc7c __asm__("d_0807fc7c");
extern const char *name807fc78 __asm__("d_0807fc78");
extern const char *name807fc74 __asm__("d_0807fc74");
extern const char *name807fc70 __asm__("d_0807fc70");
extern const char *name807fc6c __asm__("d_0807fc6c");
extern const char *name807fc68 __asm__("d_0807fc68");
extern const char *name807fc64 __asm__("d_0807fc64");
const char *name0806d708(int key) __asm__("FUN_0806d708");

const char *name0806d708(int key)
{
    NamePair t[7] = {
        { 0, name807fc7c },
        { 1, name807fc78 },
        { 2, name807fc74 },
        { 3, name807fc70 },
        { 4, name807fc6c },
        { 5, name807fc68 },
        { 6, name807fc64 },
    };
    for (unsigned i = 0; i < 7; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc44 __asm__("d_0807fc44");
extern const char *name807fc40 __asm__("d_0807fc40");
extern const char *name807fc3c __asm__("d_0807fc3c");
const char *name0806d7b0(int key) __asm__("FUN_0806d7b0");

const char *name0806d7b0(int key)
{
    NamePair t[3] = {
        { 0, name807fc44 },
        { 1, name807fc40 },
        { 2, name807fc3c },
    };
    for (unsigned i = 0; i < 3; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc38 __asm__("d_0807fc38");
extern const char *name807fc34 __asm__("d_0807fc34");
extern const char *name807fc30 __asm__("d_0807fc30");
extern const char *name807fc2c __asm__("d_0807fc2c");
const char *name0806d818(int key) __asm__("FUN_0806d818");

const char *name0806d818(int key)
{
    NamePair t[4] = {
        { 0, name807fc38 },
        { 1, name807fc34 },
        { 2, name807fc30 },
        { 3, name807fc2c },
    };
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc28 __asm__("d_0807fc28");
extern const char *name807fc24 __asm__("d_0807fc24");
extern const char *name807fc20 __asm__("d_0807fc20");
extern const char *name807fc1c __asm__("d_0807fc1c");
const char *name0806d890(int key) __asm__("FUN_0806d890");

const char *name0806d890(int key)
{
    NamePair t[4] = {
        { 0, name807fc28 },
        { 1, name807fc24 },
        { 2, name807fc20 },
        { 3, name807fc1c },
    };
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc18 __asm__("d_0807fc18");
extern const char *name807fc14 __asm__("d_0807fc14");
extern const char *name807fc10 __asm__("d_0807fc10");
extern const char *name807fc0c __asm__("d_0807fc0c");
extern const char *name807fc08 __asm__("d_0807fc08");
extern const char *name807fc04 __asm__("d_0807fc04");
const char *name0806d908(int key) __asm__("FUN_0806d908");

const char *name0806d908(int key)
{
    NamePair t[6] = {
        { 0, name807fc18 },
        { 1, name807fc14 },
        { 2, name807fc10 },
        { 3, name807fc0c },
        { 4, name807fc08 },
        { 5, name807fc04 },
    };
    for (unsigned i = 0; i < 6; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fc00 __asm__("d_0807fc00");
extern const char *name807fbfc __asm__("d_0807fbfc");
extern const char *name807fbf8 __asm__("d_0807fbf8");
const char *name0806d9a0(int key) __asm__("FUN_0806d9a0");

const char *name0806d9a0(int key)
{
    NamePair t[3] = {
        { 0, name807fc00 },
        { 1, name807fbfc },
        { 2, name807fbf8 },
    };
    for (unsigned i = 0; i < 3; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fbf4 __asm__("d_0807fbf4");
extern const char *name807fbf0 __asm__("d_0807fbf0");
const char *name0806da08(int key) __asm__("FUN_0806da08");

const char *name0806da08(int key)
{
    NamePair t[2] = {
        { 0, name807fbf4 },
        { 1, name807fbf0 },
    };
    for (unsigned i = 0; i < 2; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fbbc __asm__("d_0807fbbc");
extern const char *name807fbb8 __asm__("d_0807fbb8");
extern const char *name807fbb4 __asm__("d_0807fbb4");
extern const char *name807fbb0 __asm__("d_0807fbb0");
extern const char *name807fbac __asm__("d_0807fbac");
extern const char *name807fba8 __asm__("d_0807fba8");
extern const char *name807fba4 __asm__("d_0807fba4");
const char *name0806da60(int key) __asm__("FUN_0806da60");

const char *name0806da60(int key)
{
    NamePair t[7] = {
        { 0, name807fbbc },
        { 1, name807fbb8 },
        { 2, name807fbb4 },
        { 3, name807fbb0 },
        { 4, name807fbac },
        { 6, name807fba8 },
        { 5, name807fba4 },
    };
    for (unsigned i = 0; i < 7; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fbd8 __asm__("d_0807fbd8");
extern const char *name807fbd4 __asm__("d_0807fbd4");
extern const char *name807fbd0 __asm__("d_0807fbd0");
extern const char *name807fbcc __asm__("d_0807fbcc");
extern const char *name807fbc8 __asm__("d_0807fbc8");
extern const char *name807fbc4 __asm__("d_0807fbc4");
extern const char *name807fbc0 __asm__("d_0807fbc0");
const char *name0806db04(int key) __asm__("FUN_0806db04");

const char *name0806db04(int key)
{
    NamePair t[7] = {
        { 0, name807fbd8 },
        { 1, name807fbd4 },
        { 2, name807fbd0 },
        { 3, name807fbcc },
        { 4, name807fbc8 },
        { 5, name807fbc4 },
        { 6, name807fbc0 },
    };
    for (unsigned i = 0; i < 7; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fba0 __asm__("d_0807fba0");
extern const char *name807fb9c __asm__("d_0807fb9c");
extern const char *name807fb98 __asm__("d_0807fb98");
const char *name0806dbac(int key) __asm__("FUN_0806dbac");

const char *name0806dbac(int key)
{
    NamePair t[3] = {
        { 0, name807fba0 },
        { 1, name807fb9c },
        { 2, name807fb98 },
    };
    for (unsigned i = 0; i < 3; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fb94 __asm__("d_0807fb94");
extern const char *name807fb90 __asm__("d_0807fb90");
extern const char *name807fb8c __asm__("d_0807fb8c");
extern const char *name807fb88 __asm__("d_0807fb88");
const char *name0806dc14(int key) __asm__("FUN_0806dc14");

const char *name0806dc14(int key)
{
    NamePair t[4] = {
        { 0, name807fb94 },
        { 1, name807fb90 },
        { 2, name807fb8c },
        { 3, name807fb88 },
    };
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fb84 __asm__("d_0807fb84");
extern const char *name807fb80 __asm__("d_0807fb80");
extern const char *name807fb7c __asm__("d_0807fb7c");
extern const char *name807fb78 __asm__("d_0807fb78");
const char *name0806dc8c(int key) __asm__("FUN_0806dc8c");

const char *name0806dc8c(int key)
{
    NamePair t[4] = {
        { 0, name807fb84 },
        { 1, name807fb80 },
        { 2, name807fb7c },
        { 3, name807fb78 },
    };
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fb74 __asm__("d_0807fb74");
extern const char *name807fb70 __asm__("d_0807fb70");
extern const char *name807fb6c __asm__("d_0807fb6c");
extern const char *name807fb68 __asm__("d_0807fb68");
extern const char *name807fb64 __asm__("d_0807fb64");
extern const char *name807fb60 __asm__("d_0807fb60");
const char *name0806dd04(int key) __asm__("FUN_0806dd04");

const char *name0806dd04(int key)
{
    NamePair t[6] = {
        { 0, name807fb74 },
        { 1, name807fb70 },
        { 2, name807fb6c },
        { 3, name807fb68 },
        { 4, name807fb64 },
        { 5, name807fb60 },
    };
    for (unsigned i = 0; i < 6; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fb5c __asm__("d_0807fb5c");
extern const char *name807fb58 __asm__("d_0807fb58");
extern const char *name807fb54 __asm__("d_0807fb54");
extern const char *name807fb50 __asm__("d_0807fb50");
extern const char *name807fb4c __asm__("d_0807fb4c");
const char *name0806dd9c(int key) __asm__("FUN_0806dd9c");

const char *name0806dd9c(int key)
{
    NamePair t[5] = {
        { 0, name807fb5c },
        { 1, name807fb58 },
        { 2, name807fb54 },
        { 3, name807fb50 },
        { 4, name807fb4c },
    };
    for (unsigned i = 0; i < 5; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fb44 __asm__("d_0807fb44");
extern const char *name807fb48 __asm__("d_0807fb48");
const char *name0806de24(int key) __asm__("FUN_0806de24");

const char *name0806de24(int key)
{
    NamePair t[2] = {
        { 1, name807fb44 },
        { 0, name807fb48 },
    };
    for (unsigned i = 0; i < 2; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}

extern const char *name807fb40 __asm__("d_0807fb40");
extern const char *name807fb3c __asm__("d_0807fb3c");
const char *name0806de7c(int key) __asm__("FUN_0806de7c");

const char *name0806de7c(int key)
{
    NamePair t[2] = {
        { 0, name807fb40 },
        { 1, name807fb3c },
    };
    for (unsigned i = 0; i < 2; i++)
        if (t[i].key == key)
            return t[i].name;
    return nameUnknown;
}
