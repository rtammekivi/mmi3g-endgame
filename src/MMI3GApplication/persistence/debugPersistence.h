#ifndef DEBUGPERSISTENCE_H
#define DEBUGPERSISTENCE_H

#include "CPersistencePresCtrl.h"

struct SDebugCommand;
struct SDebugArgument;

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, int *value) __asm__("FUN_0807c07c");
void readArgument(const SDebugCommand *command, const SDebugArgument *argument, CHBString *value)
    __asm__("FUN_0807c09c");

inline void readArgument(const SDebugCommand *command, const SDebugArgument *argument, long long *value)
{
    readArgument(command, argument, (int *)value);
}

bool connect() __asm__("FUN_088f2c80");

extern CPersistenceNotificationConsumer *consumer __asm__("d_09a50320");
extern CSPHPersistenceClientBaseBroker *broker __asm__("d_09a50318");

static inline CSPHPersistenceClientBase *consumerClient()
{
    if (!consumer)
        return 0;
    return consumer;
}

#endif
