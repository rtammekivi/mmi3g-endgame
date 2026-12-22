/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern "C" void *memset(void *target, int value, unsigned size);

enum { StartPositionMagic = 0x1fbc39 };

struct SStartPosition {
    int m_magic;
    CISPosGeo m_position;
    short m_direction;
    char m_kind;
};

extern SStartPosition startPosition __asm__("d_09d2aaac");
extern int isStartPositionNew __asm__("d_09d2aac0");
extern const char s_newStart[] __asm__("s_099174ec");
extern const char s_restart[] __asm__("s_09917510");
extern const char s_restartDemo[] __asm__("s_09917530");

int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int setStartPosition(const CISPosGeo *position, short direction) __asm__("FUN_08ee0aec");
void takeStartPosition() __asm__("FUN_08ee0b9c");

int setStartPosition(const CISPosGeo *position, short direction)
{
    if (!isStartPositionNew) {
        if (position) {
            memset(&startPosition, 0, sizeof(startPosition));
            startPosition.m_magic = StartPositionMagic;
            startPosition.m_position = *position;
            startPosition.m_direction = direction;
            startPosition.m_kind = 'O';
            navTrace(&posStartTrace, s_newStart, position->m_x, position->m_y, direction);
            isStartPositionNew = 1;
            for (int i = 0; i < 10 && isStartPositionNew; i++)
                navSleep(10);
            return 1;
        }
    }
    return 0;
}

void takeStartPosition()
{
    if (!isStartPositionNew)
        return;
    if (!getPosition()->m_demo.isActive()) {
        getPosition()->m_car.setPosition(startPosition.m_position, startPosition.m_direction);
        navTrace(&posStartTrace, s_restart);
        getPosition()->m_falts.killAll(1);
        getPosition()->m_flash.reset();
        getPosition()->m_flash.search(1, 0, 0);
    } else {
        navTrace(&posStartTrace, s_restartDemo);
        getPosition()->restart();
    }
    getPosition()->m_demo.setPosition(startPosition.m_position, startPosition.m_direction);
    isStartPositionNew = 0;
}
