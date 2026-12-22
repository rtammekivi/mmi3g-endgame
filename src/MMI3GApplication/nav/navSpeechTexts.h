#ifndef NAVSPEECHTEXTS_H
#define NAVSPEECHTEXTS_H

extern int s_infoTrace[] __asm__("d_09cb7b44");
extern int s_errorTrace[] __asm__("d_09cb7b54");
extern char s_isRightHandTraffic __asm__("d_09874983");
extern int s_isDestinationFeminine __asm__("d_09a32f74");
extern int s_sentenceKind __asm__("d_09a32f78");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void speechError(int level, const char *text) __asm__("FUN_082aba08");
int routeState() __asm__("FUN_0829ab84");
int hasRouteGuidance(int state) __asm__("FUN_0829acf0");

#endif
