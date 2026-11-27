/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.HMIServiceSM;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.StateMachineEvent;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.statemachine.ApplicationSMM;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorRegistry;
import de.audi.atip.statemachine.Popup;
import de.audi.atip.statemachine.SMInterpreter;
import de.audi.atip.statemachine.SMListener;
import de.audi.atip.statemachine.SMModule;
import de.audi.atip.statemachine.SystemSMM;
import de.audi.tghu.smi.Logger;
import de.audi.tghu.smi.PopupStack;
import de.audi.tghu.smi.PopupStateMachine;
import de.audi.tghu.smi.StateMachine;
import de.audi.tghu.statemachine.ATIPServices;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class SMI
implements SMInterpreter,
MediatorRegistry {
    private Logger logger;
    private HMIServiceSM hmiService;
    private StateMachine[] smList = new StateMachine[4];
    private PopupStack[] popupStackList = new PopupStack[4];
    private int[] delayedEvent = new int[4];
    private Map mediatorRegistry = new HashMap();
    private SMListener smListener;

    public SMI() {
        this.logger = new Logger();
        for (int i = 0; i < 4; ++i) {
            this.delayedEvent[i] = -1;
        }
    }

    SMI(LogChannelFactory logChannelFactory, HMIServiceSM hMIServiceSM) {
        this.hmiService = hMIServiceSM;
        this.logger = new Logger(logChannelFactory);
        for (int i = 0; i < 4; ++i) {
            this.delayedEvent[i] = -1;
        }
    }

    public void registersSMListener(SMListener sMListener) {
        this.smListener = sMListener;
        if (sMListener != null) {
            for (int i = 0; i < this.smList.length; ++i) {
                StateMachine stateMachine = this.smList[i];
                if (stateMachine != null) {
                    for (int j = 0; j < 24; ++j) {
                        if (stateMachine.data.isSMMregistered(j)) {
                            sMListener.smModuleRegistered(i, j);
                            continue;
                        }
                        sMListener.smModuleUnregistered(i, j);
                    }
                }
            }
        }
    }

    public Logger getLogger() {
        return this.logger;
    }

    boolean hasHMIService() {
        return this.hmiService != null;
    }

    void showScreen(int n, int n2, int[] nArray, boolean bl, boolean bl2, boolean bl3) {
        if (this.hmiService == null) {
            this.hmiService = (HMIServiceSM)((Object)Framework.getHMIService());
        }
        this.hmiService.showScreen(n, n2, bl, bl3, nArray, bl2);
    }

    void showPopupScreen(int n, Popup popup, int n2, int n3, int[] nArray, boolean bl, boolean bl2, boolean bl3) {
        if (this.hmiService == null) {
            this.hmiService = (HMIServiceSM)((Object)Framework.getHMIService());
        }
        if (n2 < 0) {
            this.hmiService.showPopupScreen(n, n3, popup.getPopupID(), popup.getPriority(), true, true, nArray, bl2);
        } else {
            this.hmiService.replacePopupScreen(n, n2, popup.getPopupID(), n3, popup.getPriority(), bl, bl3, nArray, bl2);
        }
    }

    void lockCurrentScreen(int n, boolean bl) {
        if (this.hmiService == null) {
            this.hmiService = (HMIServiceSM)((Object)Framework.getHMIService());
        }
        ((HMIService)((Object)this.hmiService)).lockCurrentScreen(n, bl);
    }

    public boolean addSMM(int n, String string, SMModule sMModule) {
        if (sMModule == null) {
            return false;
        }
        StateMachine stateMachine = this.retrieveSM(n, string);
        if (stateMachine == null) {
            return false;
        }
        boolean bl = false;
        if (sMModule instanceof SystemSMM) {
            bl = stateMachine.addSysSMM((SystemSMM)sMModule);
        } else if (sMModule instanceof ApplicationSMM) {
            bl = stateMachine.addAppSMM((ApplicationSMM)sMModule);
        } else {
            this.logger.sm[n].log(1000, 2032761, (Object)sMModule.getSMMName(), (long)sMModule.getModuleID());
            this.logger.sm[n].log(1000000, 2032762, (Object)sMModule.getSMMName(), (long)sMModule.getModuleID());
            return false;
        }
        if (bl) {
            sMModule.setMediatorRegistry(this);
            if (stateMachine.isInitialised() && this.delayedEvent[n] != -1) {
                if (this.hmiService == null) {
                    this.hmiService = (HMIServiceSM)((Object)Framework.getHMIService());
                }
                ((HMIService)((Object)this.hmiService)).fireSMEvent(n, this.delayedEvent[n]);
            }
            if (this.smListener != null) {
                this.smListener.smModuleRegistered(n, sMModule.getModuleID());
            }
        }
        return bl;
    }

    public boolean removeSMM(int n, SMModule sMModule) {
        StateMachine stateMachine = this.getSM(n);
        if (stateMachine == null) {
            return true;
        }
        boolean bl = false;
        if (sMModule instanceof SystemSMM) {
            bl = stateMachine.removeSysSMM((SystemSMM)sMModule);
        } else if (sMModule instanceof ApplicationSMM) {
            bl = stateMachine.removeAppSMM((ApplicationSMM)sMModule);
        } else {
            this.logger.sm[n].log(1000, 2032761, (Object)sMModule.getSMMName(), (long)sMModule.getModuleID());
            return false;
        }
        if (bl) {
            sMModule.setMediatorRegistry(null);
            if (this.smListener != null) {
                this.smListener.smModuleUnregistered(n, sMModule.getModuleID());
            }
        }
        return bl;
    }

    public void removeAllSMMs() {
        StateMachine stateMachine;
        for (int i = 0; i < this.smList.length; ++i) {
            stateMachine = this.getSM(i);
            if (stateMachine == null) continue;
            stateMachine.removeAllSMMs();
        }
    }

    public void startStateMachine(int n) {
        StateMachine stateMachine = this.getSM(n);
        if (stateMachine == null) {
            this.logger.smi.log(100000, 2032763, (long)n);
            return;
        }
        stateMachine.start();
    }

    public void startStateMachines() {
        for (int i = 0; i < this.smList.length; ++i) {
            if (this.smList[i] != null) {
                this.startStateMachine(i);
            }
        }
    }

    public void stopStateMachine(int n) {
        StateMachine stateMachine = this.getSM(n);
        if (stateMachine == null) {
            return;
        }
        stateMachine.stop();
    }

    public void stopStateMachines() {
        for (int i = 0; i < this.smList.length; ++i) {
            this.stopStateMachine(i);
        }
    }

    public void startPopup(int n, int n2) {
        this.logger.event.log(1000000, 2032764, (long)n, (long)n2);
        PopupStack popupStack = this.getPopupStack(n);
        if (popupStack != null && !popupStack.contains(n2)) {
            StateMachine stateMachine = this.getSM(n);
            if (stateMachine == null) {
                this.logger.smi.log(100000, 2032765, (long)n);
                return;
            }
            PopupStateMachine popupStateMachine = stateMachine.createPopup(n2);
            if (popupStateMachine != null) {
                this.logger.smi.log(1000000, 2032766, (long)n, (long)n2);
                popupStack.add(stateMachine, popupStateMachine);
            } else {
                this.logger.smi.log(1000, 2032767, (long)n, (long)n2);
            }
        }
    }

    public void stopPopup(int n, int n2) {
        this.logger.event.log(1000000, 2032768, (long)n, (long)n2);
        PopupStack popupStack = this.getPopupStack(n);
        if (popupStack != null) {
            StateMachine stateMachine = this.getSM(n);
            if (stateMachine == null) {
                this.logger.smi.log(100000, 2032765, (long)n);
                return;
            }
            PopupStateMachine popupStateMachine = popupStack.remove(stateMachine, n2);
            if (popupStateMachine != null) {
                this.logger.smi.log(1000000, 2032769, (long)n, (long)n2);
                if (this.hmiService == null) {
                    this.hmiService = (HMIServiceSM)((Object)Framework.getHMIService());
                }
                this.hmiService.removePopupScreen(n, popupStateMachine.getLastScreen(), n2, true);
                ATIPServices.unregisterDumpInfoProvider(popupStateMachine.getErrorLog());
            }
        }
    }

    public void processEvent(StateMachineEvent stateMachineEvent) {
        int n = stateMachineEvent.getStateMachineID();
        int n2 = stateMachineEvent.getSMEventID();
        this.logger.event.log(1000000, 2032770, (long)n, (long)n2);
        StateMachine stateMachine = this.getSM(n);
        if (stateMachine == null) {
            this.logger.smi.log(100000, 2032765, (long)n);
            this.logger.smi.log(1000000, 2032771, (long)n2);
            this.delayedEvent[n] = n2;
            return;
        }
        PopupStack popupStack = this.getPopupStack(n);
        if (popupStack.isEmpty()) {
            stateMachine.processSMEvent(n2);
        } else {
            if (this.hmiService == null) {
                this.hmiService = (HMIServiceSM)((Object)Framework.getHMIService());
            }
            if (SMI.isEventContextSensitive(n2)) {
                PopupStateMachine popupStateMachine = popupStack.get();
                popupStateMachine.processSMEvent(n2);
                if (!popupStateMachine.isStarted()) {
                    popupStack.remove(stateMachine, popupStateMachine.getID());
                    this.hmiService.removePopupScreen(n, popupStateMachine.getLastScreen(), popupStateMachine.getID(), true);
                    ATIPServices.unregisterDumpInfoProvider(popupStateMachine.getErrorLog());
                }
            } else {
                stateMachine.processSMEvent(n2);
                int n3 = popupStack.size();
                for (int i = n3 - 1; i >= 0; --i) {
                    PopupStateMachine popupStateMachine = popupStack.get(i);
                    popupStateMachine.processSMEvent(n2);
                    if (!popupStateMachine.isStarted()) {
                        popupStack.remove(stateMachine, popupStateMachine.getID());
                        this.hmiService.removePopupScreen(n, popupStateMachine.getLastScreen(), popupStateMachine.getID(), true);
                        ATIPServices.unregisterDumpInfoProvider(popupStateMachine.getErrorLog());
                    }
                }
            }
        }
        this.logger.event.log(1000000, 2032772, (long)n, (long)n2);
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getModelType();
        if (n == 100) {
            ModelUpdateEvent[] modelUpdateEventArray = modelUpdateEvent.getNestedEvents();
            if (modelUpdateEventArray != null) {
                int n2 = modelUpdateEventArray.length;
                for (int i = 0; i < n2; ++i) {
                    this.processModelUpdate(modelUpdateEventArray[i]);
                }
            }
        } else {
            this.processModelUpdate(modelUpdateEvent);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void processModelUpdate(ModelUpdateEvent modelUpdateEvent) {
        this.logger.event.log(1000000, 2032773, (long)modelUpdateEvent.getModelId());
        int n = modelUpdateEvent.getModelId();
        synchronized (this.mediatorRegistry) {
            Object object = this.mediatorRegistry.get(new Integer(n));
            if (object == null) {
                return;
            }
            if (object instanceof List) {
                List list = (List)object;
                int n2 = list.size();
                for (int i = 0; i < n2; ++i) {
                    this.logger.event.log(10000000, 2032774, (long)modelUpdateEvent.getModelId());
                    try {
                        EventMediator eventMediator = (EventMediator)list.get(i);
                        eventMediator.processUpdate(modelUpdateEvent);
                        if (n2 != list.size()) {
                            --i;
                            n2 = list.size();
                        }
                    }
                    catch (IndexOutOfBoundsException indexOutOfBoundsException) {
                        this.logger.smi.log(1000, 2032775, (long)list.size(), (long)n2, (long)i, (Throwable)indexOutOfBoundsException);
                    }
                }
            } else {
                this.logger.event.log(10000000, 2032774, (long)modelUpdateEvent.getModelId());
                ((EventMediator)object).processUpdate(modelUpdateEvent);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void registerMediator(EventMediator eventMediator, int[] nArray) {
        synchronized (this.mediatorRegistry) {
            for (int i = 0; i < nArray.length; ++i) {
                Integer n = new Integer(nArray[i]);
                Object object = this.mediatorRegistry.get(n);
                if (object == null) {
                    this.mediatorRegistry.put(n, eventMediator);
                } else if (object instanceof List) {
                    List list = (List)object;
                    if (!list.contains(eventMediator)) {
                        list.add(eventMediator);
                    }
                } else if (object != eventMediator) {
                    List list = new ArrayList(8);
                    list.add(object);
                    list.add(eventMediator);
                    this.mediatorRegistry.put(n, list);
                }
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void unregisterMediator(EventMediator eventMediator, int[] nArray) {
        synchronized (this.mediatorRegistry) {
            for (int i = 0; i < nArray.length; ++i) {
                Integer n = new Integer(nArray[i]);
                Object object = this.mediatorRegistry.get(n);
                if (object == null) {
                    continue;
                }
                if (object instanceof List) {
                    List list = (List)object;
                    list.remove(eventMediator);
                } else if (object == eventMediator) {
                    this.mediatorRegistry.remove(n);
                }
            }
        }
    }

    private StateMachine retrieveSM(int n, String string) {
        if (n >= this.smList.length) {
            this.logger.smi.log(1000, 2032776, (long)n, (long)this.smList.length);
            return null;
        }
        StateMachine stateMachine = this.smList[n];
        if (stateMachine == null) {
            stateMachine = new StateMachine(n, string, this, this.logger);
            stateMachine.setKeyboardService(ATIPServices.getKeyboardService());
            ATIPServices.registerDumpInfoProvider(stateMachine.getErrorLog());
            this.smList[n] = stateMachine;
            this.popupStackList[n] = new PopupStack();
            this.logger.createLogChannel(stateMachine);
        }
        return stateMachine;
    }

    StateMachine getSM(int n) {
        if (n >= this.smList.length) {
            return null;
        }
        return this.smList[n];
    }

    private PopupStack getPopupStack(int n) {
        if (n >= this.popupStackList.length) {
            return null;
        }
        return this.popupStackList[n];
    }

    private static boolean isEventContextSensitive(int n) {
        switch (n) {
            case 121: 
            case 131: 
            case 132: 
            case 133: 
            case 134: {
                return true;
            }
        }
        return false;
    }
}

