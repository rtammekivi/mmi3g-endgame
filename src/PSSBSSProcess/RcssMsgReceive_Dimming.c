/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int RcssMsgReceive_Dimming(struct RcssSrv *s, void *msg) __asm__("FUN_0810df9c");

extern const char msg_dimmingInvalid[] __asm__("s_082fdd80");
extern const char id_pcmSensor[] __asm__("s_082fddac");
extern const char msg_dimmingPcmSensorGet[] __asm__("s_082fddb8");
extern const char id_combiSensor[] __asm__("s_082fde04");
extern const char msg_dimmingCombiSensorGet[] __asm__("s_082fde14");
extern const char id_sunSensor[] __asm__("s_082fde64");
extern const char msg_dimmingSunSensorGet[] __asm__("s_082fde70");
extern const char id_pwm[] __asm__("s_082fdebc");
extern const char msg_dimmingPwmGet[] __asm__("s_082fdec0");
extern const char msg_dimmingPcmSensorResp[] __asm__("s_082fdf08");
extern const char msg_dimmingCombiSensorResp[] __asm__("s_082fdf5c");
extern const char msg_dimmingSunSensorResp[] __asm__("s_082fdfb4");
extern const char msg_dimmingPwmResp[] __asm__("s_082fe008");

int RcssMsgReceive_Dimming(struct RcssSrv *s, void *msg)
{
    int *pcmSensor = 0;
    int *combiSensor = 0;
    int *sunSensor = 0;
    int *pwm = 0;
    int ok = 1;

    StarRec_PAL_memset(s->grc->data.dimming, 0, sizeof(s->grc->data.dimming));
    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_dimmingInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_pcmSensor, &pcmSensor) != 0 && s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_dimmingPcmSensorGet);
        if (GCFStruct_GetInteger(msg, id_combiSensor, &combiSensor) != 0 && s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_dimmingCombiSensorGet);
        if (GCFStruct_GetInteger(msg, id_sunSensor, &sunSensor) != 0 && s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_dimmingSunSensorGet);
        if (GCFStruct_GetInteger(msg, id_pwm, &pwm) != 0 && s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_dimmingPwmGet);
        if (ok != 0) {
            if (pcmSensor != 0) {
                s->grc->data.dimming[0] = *pcmSensor;
                if (GRemote_onSendResp(s->grc, 0xc1, s->grc->data.dimming, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_dimmingPcmSensorResp);
                    ok = 0;
                }
            }
            if (combiSensor != 0) {
                s->grc->data.dimming[1] = *combiSensor;
                if (GRemote_onSendResp(s->grc, 0xc2, s->grc->data.dimming, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_dimmingCombiSensorResp);
                    ok = 0;
                }
            }
            if (sunSensor != 0) {
                s->grc->data.dimming[2] = *sunSensor;
                if (GRemote_onSendResp(s->grc, 0xc3, s->grc->data.dimming, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_dimmingSunSensorResp);
                    ok = 0;
                }
            }
            if (pwm != 0) {
                s->grc->data.dimming[3] = *pwm;
                if (GRemote_onSendResp(s->grc, 0xc4, s->grc->data.dimming, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_dimmingPwmResp);
                    ok = 0;
                }
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
