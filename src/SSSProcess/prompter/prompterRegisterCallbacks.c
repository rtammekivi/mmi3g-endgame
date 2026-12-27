/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int CDispatcher_AddCallMsgListener(void *d, const char *svc, const char *name, const char *params, const char *resp, void *fn, void *arg);
int CDispatcher_AddAbrtMsgListener(void *d, const char *svc, const char *name, void *fn, void *arg);
int CDispatcher_AddCtrlMsgListener(void *d, const char *svc, int type, void *fn, void *arg);
int CDispatcher_GetSvcCompHandle(void *d, const char *name, void **handle);
int ConfigMgr_GetValueStringElem(void *mgr, const char *prefix, const char *key, int elem, const char **value, int *len);
int StarRec_LL_init(void **l);
int StarRec_LL_clear(void *l);
int StarRec_LL_seek(void *l, const void *item);
int StarRec_LL_addLast(void *l, const void *item);
int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
const char **name) __asm__("FUN_080545d0");
void prompt_CheckOTD() __asm__("FUN_0806055c");
void prompt_GetVersion() __asm__("FUN_08060b8c");
void prompt_LoadOTDFile() __asm__("FUN_0805dea0");
void prompt_PlayTTS() __asm__("FUN_0805bae4");
void prompt_SetUserLevel() __asm__("FUN_0805e61c");
void prompt_TTSGetParam() __asm__("FUN_0805e260");
void prompt_TTSSetParam() __asm__("FUN_0805e488");
void prompterABRTWait() __asm__("FUN_0805b2dc");
void prompterAbortPlayTTSDomain() __asm__("FUN_0805b870");
void prompterAbortPrompt() __asm__("FUN_080563ac");
void prompterAbortPromptDomain() __asm__("FUN_0805626c");
void prompterPause() __asm__("FUN_0805da84");
void prompterPauseDomain() __asm__("FUN_0805c448");
void prompterPlay() __asm__("FUN_0805fdbc");
void prompterPlayDomain() __asm__("FUN_0805f968");
void prompterPlayTTSDomain() __asm__("FUN_0805d7a0");
void prompterPlayTTSDomainPrepare() __asm__("FUN_080601b0");
void prompterPlayTTSDomainPrepared() __asm__("FUN_0805cba8");
void prompterPlayTTSFile() __asm__("FUN_0805be00");
void prompterPlayTTSFileDomain() __asm__("FUN_0805d490");
void prompterPlayTTSGetStatusDomain() __asm__("FUN_0805cea0");
void prompterPlayTTSWaitDomain() __asm__("FUN_0805b104");
void prompterPlayVoiceMemo() __asm__("FUN_0805c1ac");
void prompterReceiveCtrlMsg() __asm__("FUN_08057d80");
void prompterTTSDomainFlush() __asm__("FUN_0805c89c");
void prompterTTSGetParamDomain() __asm__("FUN_0805d078");
void prompterTTSSetParamDomain() __asm__("FUN_0805d2c8");
int prompterRegisterCallbacks(struct PromptComp *comp, void *configMgr) __asm__("FUN_08054ee0");

extern const char *s_0817f5d4[];
extern char s_0811f08c[], s_0811c434[], s_0811c43c[], s_0811c450[], s_0811c460[], s_0811c474[], s_0811c488[],
	s_0811c49c[], s_0811c4b0[], s_0811c4c0[], s_0811c4d4[], s_0811c4ec[], s_0811c4fc[], s_0811c514[], s_0811c530[],
	s_0811c54c[], s_0811c568[], s_0811c584[], s_0811c5a4[], s_0811c5c0[], s_0811c5dc[], s_0811c5fc[], s_0811c614[],
	s_0811c628[], s_0811e12c[], s_0811e184[], s_0811e1e0[], s_0811e234[], s_0811e270[], s_0811e2a4[], s_0811e304[],
	s_0811e36c[], s_0811e3d0[], s_0811e3e4[], s_0811e428[], s_0811e478[], s_0811e4b0[], s_0811e4fc[], s_0811e534[],
	s_0811e538[], s_0811e580[], s_0811e5c0[], s_0811e67c[], s_0811e6c4[], s_0811e710[], s_0811e75c[], s_0811e7fc[],
	s_0811e808[], s_0811e860[], s_0811e900[], s_0811e910[], s_0811e968[], s_0811e9c0[], s_0811ea14[], s_0811ea68[],
	s_0811eaac[], s_0811eb4c[], s_0811eb60[], s_0811ebb4[], s_0811ec08[], s_0811ecac[], s_0811ed20[], s_0811ed78[],
	s_0811edd0[], s_0811ee74[], s_0811ee98[], s_0811eef0[], s_0811efa8[], s_0811efbc[], s_0811f014[], s_0811f090[],
	s_0811f0e8[], s_0811f160[], s_0811f18c[], s_0811f1e0[], s_0811f238[], s_0811f28c[], s_0811f2dc[], s_0811f384[],
	s_0811f39c[], s_0811f3f4[], s_0811f44c[], s_0811f49c[], s_0811f4e8[], s_0811f588[], s_0811f5ac[], s_0811f5fc[],
	s_0811f6a4[], s_0811f6c8[], s_0811f720[], s_0811f7cc[], s_0811f850[], s_0811f8ac[], s_0811f958[], s_0811f98c[],
	s_0811f9e8[], s_0811faa4[], s_0811fac4[], s_0811fb20[], s_0811fbcc[], s_0811fc10[], s_0811fc70[], s_0811fd20[],
	s_0811fd30[], s_0811fd94[], s_0811fe40[], s_0811fe9c[], s_0811fef8[], s_0811ffb4[], s_08120014[], s_081200c4[],
	s_081200e0[], s_08120140[], s_081201e8[], s_08120244[], s_081202e8[], s_0812031c[], s_08120374[], s_081203c8[],
	s_08120424[];

static inline int prompterCheckSystemcallConfiguration(struct PromptComp *comp, void *configMgr)
{
	const char *value = 0;
	int elem = 0;
	int len = 0;
	int err = 0;
	int ret = 1;
	const char **call;
	int search;

	if (comp == 0 || comp->cdispatcher == 0) {
		ret = 6;
	} else if (comp->params == 0) {
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e2a4);
		ret = 6;
	} else if (comp->params->svcName == 0) {
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e304);
		ret = 6;
	} else if (configMgr == 0) {
		ret = 6;
	} else if (comp->cdispatcher == 0) {
		ret = 6;
	} else if (comp->params == 0) {
		ret = 6;
	} else if (comp->params->svcName == 0) {
		ret = 6;
	} else if (comp->systemcalls == 0) {
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e36c);
		ret = 6;
	} else {
		while (err == 0) {
			len = 0;
			err = ConfigMgr_GetValueStringElem(configMgr, comp->params->svcName, s_0811e3d0, elem, &value, &len);
			switch (err) {
			case 0:
				search = 1;
				call = s_0817f5d4;
				while (*call != 0 && search == 1) {
					if (StarRec_PAL_strncmp(*call, value, len) == 0) {
						if (StarRec_LL_addLast(comp->systemcalls, *call) != 0) {
							ret = 9;
							CDispatcher_SendError2Router(comp->cdispatcher, s_0811e3e4);
						}
						search = 0;
					} else {
						call++;
					}
				}
				elem++;
				break;
			case 9:
				break;
			default:
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811e428);
				break;
			}
		}
	}
	return ret;
}

int prompterRegisterCallbacks(struct PromptComp *comp, void *configMgr)
{
	struct PromptInst *inst = 0;
	const char *name = 0;
	int empty = 1;
	int prompt = 0;
	int setUserLevel = 0;
	int playTTS = 0;
	int playTTSFile = 0;
	int ttsSetParam = 0;
	int ttsGetParam = 0;
	int getVersion = 0;
	int checkOTD = 0;
	int loadOTD = 0;
	int playVoiceMemo = 0;
	int pause = 0;
	int playTTSDomain = 0;
	int playTTSFileDomain = 0;
	int ttsSetParamDomain = 0;
	int ttsGetParamDomain = 0;
	int abortPlayTTSDomain = 0;
	int playTTSGetStatusDomain = 0;
	int playTTSWaitDomain = 0;
	int playTTSDomainPrepare = 0;
	int playTTSDomainPrepared = 0;
	int ttsDomainFlush = 0;
	int pauseDomain = 0;
	int promptDomain = 0;
	int ret = 1;

	if (comp == 0 || comp->cdispatcher == 0) {
		ret = 6;
	} else if (comp->instances == 0) {
		ret = 6;
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e12c);
	} else if (comp->systemcalls != 0) {
		ret = 6;
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e184);
	} else if (comp->params == 0) {
		ret = 6;
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e1e0);
	} else if (configMgr == 0) {
		CDispatcher_SendError2Router(comp->cdispatcher, s_0811e234);
		ret = 6;
	} else {
		if (StarRec_LL_init(&comp->systemcalls) != 0) {
			CDispatcher_SendError2Router(comp->cdispatcher, s_0811e270);
			ret = 9;
		} else {
			if (prompterCheckSystemcallConfiguration(comp, configMgr) != 1) {
				if (StarRec_LL_clear(comp->systemcalls) != 0)
					CDispatcher_SendError2Router(comp->cdispatcher, s_0811e478);
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811e4b0);
			}
			if (StarRec_LL_isEmpty(comp->systemcalls, &empty) != 0) {
				empty = 1;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811e4fc);
			}
		}
		if (empty != 1) {
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[0]) == 0)
				prompt = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[1]) == 0)
				setUserLevel = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[2]) == 0)
				playTTS = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[3]) == 0)
				playTTSFile = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[4]) == 0)
				ttsSetParam = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[5]) == 0)
				ttsGetParam = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[6]) == 0)
				getVersion = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[7]) == 0)
				checkOTD = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[8]) == 0)
				loadOTD = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[9]) == 0)
				playVoiceMemo = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[10]) == 0)
				pause = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[11]) == 0)
				playTTSDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[12]) == 0)
				playTTSFileDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[13]) == 0)
				ttsSetParamDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[14]) == 0)
				ttsGetParamDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[15]) == 0)
				abortPlayTTSDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[16]) == 0)
				playTTSGetStatusDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[17]) == 0)
				playTTSWaitDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[18]) == 0)
				playTTSDomainPrepare = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[19]) == 0)
				playTTSDomainPrepared = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[20]) == 0)
				ttsDomainFlush = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[21]) == 0)
				pauseDomain = 1;
			if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4[22]) == 0)
				promptDomain = 1;
		}
		if (prompt == 1 || empty == 1) {
			if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811e538);
				ret = 9;
			} else if (inst == 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811e580);
				ret = 9;
			} else if (inst->otdConfig != 0) {
				if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c434, s_0811e67c, s_0811e5c0, prompterPlay, comp) != 0) {
					CDispatcher_SendError2Router(comp->cdispatcher, s_0811e6c4);
					ret = 9;
				} else if (CDispatcher_AddAbrtMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c434, prompterAbortPrompt, comp) != 0) {
					CDispatcher_SendError2Router(comp->cdispatcher, s_0811e710);
					ret = 9;
				} else {
					if (setUserLevel == 1 || empty == 1) {
						if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c43c, s_0811e7fc, s_0811e75c, prompt_SetUserLevel, comp) != 0) {
							ret = 9;
							CDispatcher_SendError2Router(comp->cdispatcher, s_0811e808);
						}
					}
					if (loadOTD == 1 || empty == 1) {
						if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c4c0, s_0811e900, s_0811e860, prompt_LoadOTDFile, comp) != 0) {
							ret = 9;
							CDispatcher_SendError2Router(comp->cdispatcher, s_0811e910);
						}
					}
					if (promptDomain == 1 || empty == 1) {
						if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c628, s_0811e968, s_0811e5c0, prompterPlayDomain, comp) != 0) {
							CDispatcher_SendError2Router(comp->cdispatcher, s_0811e9c0);
							ret = 9;
						} else if (CDispatcher_AddAbrtMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c628, prompterAbortPromptDomain, comp) != 0) {
							CDispatcher_SendError2Router(comp->cdispatcher, s_0811ea14);
							ret = 9;
						}
					}
				}
			} else {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811ea68);
				ret = 9;
			}
		}
		if (playTTS == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c450, s_0811eb4c, s_0811eaac, prompt_PlayTTS, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811eb60);
				ret = 9;
			} else if (CDispatcher_AddAbrtMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c450, prompterAbortPrompt, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811ebb4);
				ret = 9;
			}
		}
		if (playTTSFile == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c460, s_0811ecac, s_0811ec08, prompterPlayTTSFile, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811ed20);
				ret = 9;
			} else if (CDispatcher_AddAbrtMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c460, prompterAbortPrompt, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811ed78);
				ret = 9;
			}
		}
		if (empty == 1 || (ttsSetParam == 1 && (prompt == 1 || playTTS == 1 || playTTSFile == 1))) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c474, s_0811ee74, s_0811edd0, prompt_TTSSetParam, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811ee98);
			}
		}
		if (empty == 1 || (ttsGetParam == 1 && (prompt == 1 || playTTS == 1 || playTTSFile == 1))) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c488, s_0811efa8, s_0811eef0, prompt_TTSGetParam, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811efbc);
			}
		}
		if (empty == 1 || getVersion == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c49c, s_0811f08c, s_0811f014, prompt_GetVersion, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f090);
			}
		}
		if (empty == 1 || checkOTD == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c4b0, s_0811f160, s_0811f0e8, prompt_CheckOTD, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f18c);
			}
		}
		if (playVoiceMemo == 1 || empty == 1) {
			if (inst == 0) {
				if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
					ret = 9;
					CDispatcher_SendError2Router(comp->cdispatcher, s_0811f1e0);
				}
			}
			if (inst == 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f238);
				ret = 9;
			} else if (CDispatcher_GetSvcCompHandle(comp->cdispatcher, comp->params->recorderName, &inst->recorder) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f28c);
				ret = 9;
			} else if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c4d4, s_0811f384, s_0811f2dc, prompterPlayVoiceMemo, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f39c);
				ret = 9;
			} else if (CDispatcher_AddAbrtMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c4d4, prompterAbortPrompt, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f3f4);
				ret = 9;
			}
		}
		if (pause == 1 || empty == 1) {
			if (inst == 0) {
				if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
					ret = 9;
					CDispatcher_SendError2Router(comp->cdispatcher, s_0811f44c);
				}
			}
			if (inst == 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f49c);
				ret = 9;
			} else if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c4ec, s_0811f588, s_0811f4e8, prompterPause, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f5ac);
				ret = 9;
			}
		}
		if (playTTSDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c4fc, s_0811f6a4, s_0811f5fc, prompterPlayTTSDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f6c8);
			}
		}
		if (playTTSFileDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c514, s_0811f7cc, s_0811f720, prompterPlayTTSFileDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f850);
			}
		}
		if (ttsSetParamDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c530, s_0811f958, s_0811f8ac, prompterTTSSetParamDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811f98c);
			}
		}
		if (ttsGetParamDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c54c, s_0811faa4, s_0811f9e8, prompterTTSGetParamDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811fac4);
			}
		}
		if (abortPlayTTSDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c568, s_0811fbcc, s_0811fb20, prompterAbortPlayTTSDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811fc10);
			}
		}
		if (playTTSGetStatusDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c584, s_0811fd20, s_0811fc70, prompterPlayTTSGetStatusDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811fd30);
			}
		}
		if (playTTSWaitDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c5a4, s_0811fd20, s_0811fd94, prompterPlayTTSWaitDomain, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811fe40);
				ret = 9;
			} else if (CDispatcher_AddAbrtMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c5a4, prompterABRTWait, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811fe9c);
				ret = 9;
			}
		}
		if (playTTSDomainPrepare == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c5c0, s_0811f6a4, s_0811fef8, prompterPlayTTSDomainPrepare, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0811ffb4);
			}
		}
		if (playTTSDomainPrepared == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c5dc, s_081200c4, s_08120014, prompterPlayTTSDomainPrepared, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_081200e0);
			}
		}
		if (ttsDomainFlush == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c5fc, s_081200c4, s_08120140, prompterTTSDomainFlush, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_081201e8);
			}
		}
		if (pauseDomain == 1 || empty == 1) {
			if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->params->svcName, s_0811c614, s_081202e8, s_08120244, prompterPauseDomain, comp) != 0) {
				ret = 9;
				CDispatcher_SendError2Router(comp->cdispatcher, s_0812031c);
			}
		}
		if (empty == 1 || prompt == 1 || setUserLevel == 1 || playTTS == 1 || playTTSFile == 1 || ttsSetParam == 1 || ttsGetParam == 1 || getVersion == 1 || checkOTD == 1 || loadOTD == 1 || playVoiceMemo == 1 || pause == 1 || playTTSDomain == 1 || playTTSFileDomain == 1 || ttsSetParamDomain == 1 || ttsGetParamDomain == 1 || abortPlayTTSDomain == 1 || playTTSGetStatusDomain == 1 || playTTSWaitDomain == 1 || playTTSDomainPrepare == 1 || playTTSDomainPrepared == 1 || ttsDomainFlush == 1 || pauseDomain == 1 || promptDomain == 1) {
			if (CDispatcher_AddCtrlMsgListener(comp->cdispatcher, comp->params->svcName, 12, prompterReceiveCtrlMsg, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_08120374);
				ret = 9;
			} else if (CDispatcher_AddCtrlMsgListener(comp->cdispatcher, comp->params->svcName, 8, prompterReceiveCtrlMsg, comp) != 0) {
				CDispatcher_SendError2Router(comp->cdispatcher, s_081203c8);
				ret = 9;
			}
		} else {
			CDispatcher_SendError2Router(comp->cdispatcher, s_08120424);
			ret = 9;
		}
	}
	return ret;
}
