/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.atip.statemachine.MediatorRegistry;
import de.audi.atip.statemachine.Popup;
import de.audi.atip.statemachine.SMModule;
import de.audi.atip.statemachine.SMServices;
import de.audi.atip.statemachine.State;
import de.audi.atip.statemachine.Transition;
import de.audi.tghu.statemachine.ATIPServices;
import java.util.NoSuchElementException;

public abstract class AbstractSMM
implements SMModule,
MediatorManager {
    protected static final int INVALID_TLS = 1000;
    protected static final int INVALID_ID = 10000;
    protected static final int INIT_ERROR = 10000;
    protected static final int INIT_INFO = 10000000;
    protected static final int BINDING_ERROR = 10000;
    protected static final int BINDING_INFO = 1000000;
    protected static final int HISTORY_INFO = 10000000;
    protected static final int ACTION_PROXY_MISSING = 100000;
    protected static final int EXEC_ACTION_ERROR = 10000;
    protected static final int EXEC_ACTION_INFO = 10000000;
    protected static final int CHECK_GUARD_ERROR = 10000;
    protected static final int CHECK_GUARD_INFO = 10000000;
    protected static final int CHECK_GUARD_MODEL_MISSING = 100000;
    protected static final boolean DEBUG_MODE = false;
    protected static final int[] EMPTY_INT_LIST = new int[0];
    protected static final String[] EMPTY_STRING_LIST = new String[0];
    protected static final EventMediator[] EMPTY_MEDIATOR_LIST = new EventMediator[0];
    protected HMIService hmiService;
    protected MediatorRegistry mediatorRegistry;
    protected int moduleID;
    protected String smmName;
    private int terminalID;
    private String terminalName;
    protected LogChannel logChannel;
    protected LogChannel eventLogChannel;
    protected int[] popupIDList;
    protected int[] popupPriorityList;
    protected int[] popupTopLevelStateIDList;
    protected int topLevelStateID = -1;
    protected int[] extStateIDList;
    protected String[] extStateLabelList;
    private int[] reqExtStateIDList;
    protected String[] reqExtStateLabelList;
    protected int[] incSlotList;
    protected int[] incSlotStateIDList;
    protected int[] stateSuperstateList;
    protected int[] stateDHSList;
    private int[] stateHistoryList;
    protected int[] stateFlagList;
    protected int[][] stateTriggerEventList;
    protected int[][] stateOutTransList;
    protected int[][] stateMediatorList;
    protected int[] transFlagList;
    protected int[][] transTrgtStateList;
    protected int[][] transTrgtFlagList;
    protected EventMediator[] mediatorList;

    public AbstractSMM(int n, String string, int n2, String string2) {
        int n4;
        int n3;
        this.terminalID = n;
        this.terminalName = string;
        this.moduleID = n2;
        this.smmName = string2;
        this.init();
        if (this.extStateIDList == null) {
            this.extStateIDList = EMPTY_INT_LIST;
        }
        if (this.extStateLabelList == null) {
            this.extStateLabelList = EMPTY_STRING_LIST;
        }
        if (this.reqExtStateLabelList == null) {
            this.reqExtStateLabelList = EMPTY_STRING_LIST;
        }
        if (this.incSlotList == null) {
            this.incSlotList = EMPTY_INT_LIST;
        }
        if (this.incSlotStateIDList == null) {
            this.incSlotStateIDList = EMPTY_INT_LIST;
        }
        if (this.stateMediatorList == null) {
            this.stateMediatorList = new int[this.stateSuperstateList.length][];
        }
        if (this.mediatorList == null) {
            this.mediatorList = EMPTY_MEDIATOR_LIST;
        }
        if ((n4 = this.reqExtStateLabelList.length) == 0) {
            this.reqExtStateIDList = EMPTY_INT_LIST;
        } else {
            this.reqExtStateIDList = new int[n4];
        }
        for (n3 = 0; n3 < n4; ++n3) {
            this.reqExtStateIDList[n3] = -10;
        }
        n3 = this.stateDHSList.length;
        this.stateHistoryList = new int[n3];
        for (int i = 0; i < n3; ++i) {
            if (this.hasHistory(i)) {
                this.stateHistoryList[i] = this.stateDHSList[i];
            } else {
                this.stateHistoryList[i] = -1;
            }
        }
        this.logChannel = ATIPServices.getLogChannelFactory().getLogChannel("SM.sm-" + n + "-" + string + (n2 < 10 ? ".smm-0" : ".smm-") + n2 + "-" + this.smmName);
        this.eventLogChannel = ATIPServices.getLogChannelFactory().getLogChannel("Fw.ATIPEvent");
        if (this.stateFlagList.length <= this.id2ArrayIdx(this.topLevelStateID)) {
            this.logChannel.log(1000, 2032896);
            throw new IllegalStateException("SMM-" + n2 + " " + this.smmName + " has no valid top-level state!!!");
        }
        this.hmiService = ATIPServices.getHMIService();
    }

    protected abstract void init();

    protected int addState(int n, int n2, int n3, int[] nArray, int[] nArray2) {
        int n4 = this.stateSuperstateList.length;
        this.stateSuperstateList = AbstractSMM.add(this.stateSuperstateList, n);
        this.stateDHSList = AbstractSMM.add(this.stateDHSList, n2);
        this.stateFlagList = AbstractSMM.add(this.stateFlagList, n3);
        this.stateTriggerEventList = AbstractSMM.add(this.stateTriggerEventList, nArray);
        this.stateOutTransList = AbstractSMM.add(this.stateOutTransList, nArray2);
        if (this.stateMediatorList != null) {
            this.stateMediatorList = AbstractSMM.add(this.stateMediatorList, null);
        }
        return this.moduleID * 10000 + n4;
    }

    protected int addIncludeSlot(int n, int n2, int[] nArray, int[] nArray2) {
        int n3 = this.addState(n, -1, 593, nArray, nArray2);
        this.incSlotList = AbstractSMM.add(this.incSlotList, n3);
        this.incSlotStateIDList = AbstractSMM.add(this.incSlotStateIDList, n2);
        return n3;
    }

    protected int addTransition(int n, int[] nArray, int[] nArray2) {
        int n2 = this.transFlagList.length;
        this.transFlagList = AbstractSMM.add(this.transFlagList, n);
        this.transTrgtStateList = AbstractSMM.add(this.transTrgtStateList, nArray);
        this.transTrgtFlagList = AbstractSMM.add(this.transTrgtFlagList, nArray2);
        return this.moduleID * 10000 + n2;
    }

    protected void addTrigger(int n, int n2, int n3) {
        int n4 = this.id2ArrayIdx(n);
        int[] nArray = this.stateTriggerEventList[n4];
        int[] nArray2 = this.stateOutTransList[n4];
        this.stateTriggerEventList[n4] = AbstractSMM.add(nArray == null ? EMPTY_INT_LIST : nArray, n2);
        this.stateOutTransList[n4] = AbstractSMM.add(nArray2 == null ? EMPTY_INT_LIST : nArray2, n3);
    }

    private static int[] add(int[] nArray, int n) {
        int[] nArray2 = new int[nArray.length + 1];
        System.arraycopy(nArray, 0, nArray2, 0, nArray.length);
        nArray2[nArray.length] = n;
        return nArray2;
    }

    private static int[][] add(int[][] nArray, int[] nArray2) {
        int[][] nArray3 = new int[nArray.length + 1][];
        System.arraycopy(nArray, 0, nArray3, 0, nArray.length);
        nArray3[nArray.length] = nArray2;
        return nArray3;
    }

    public ActionProxy addActionProxy(int n, ActionProxy actionProxy) {
        return null;
    }

    public void removeActionProxy(int n, ActionProxy actionProxy) {
    }

    public void setMediatorRegistry(MediatorRegistry mediatorRegistry) {
        this.mediatorRegistry = mediatorRegistry;
        if (mediatorRegistry != null) {
            this.logChannel.log(10000000, 2032897);
        } else {
            this.logChannel.log(10000000, 2032898);
        }
    }

    public int getTerminalID() {
        return this.terminalID;
    }

    public String getTerminalName() {
        return this.terminalName;
    }

    public int getModuleID() {
        return this.moduleID;
    }

    public String getSMMName() {
        return this.smmName;
    }

    public void registerExternalState(String string, int n) {
        for (int i = 0; i < this.reqExtStateLabelList.length; ++i) {
            if (string.equals(this.reqExtStateLabelList[i])) {
                this.reqExtStateIDList[i] = n;
                this.logChannel.log(1000000, 2032899, (Object)this.reqExtStateLabelList[i], (long)i);
                break;
            }
        }
    }

    public void deregisterExternalState(String string) {
        for (int i = 0; i < this.reqExtStateLabelList.length; ++i) {
            if (string.equals(this.reqExtStateLabelList[i])) {
                this.reqExtStateIDList[i] = -10;
                this.logChannel.log(1000000, 2032900, (Object)this.reqExtStateLabelList[i], (long)i);
                break;
            }
        }
    }

    public boolean bindIncludeState(int n, int n2) {
        if (!this.responsibleFor(n)) {
            this.logChannel.log(10000, 2032901, (Object)this.smmName, (long)this.moduleID, (long)n);
            return false;
        }
        int n3 = this.id2ArrayIdx(n);
        if (!this.isInclude(n3)) {
            this.logChannel.log(1000000, 2032902, (long)n);
            return false;
        }
        boolean bl = false;
        if (this.stateSuperstateList[n3] != n2) {
            this.stateSuperstateList[n3] = n2;
            int[] nArray = this.getTriggerEventList(n3);
            int[] nArray2;
            int n4;
            int n5;
            for (int i = 0; i < nArray.length; ++i) {
                if (nArray[i] == 2) {
                    nArray2 = this.getOutTransList(n3);
                    n4 = nArray2[i];
                    n5 = this.id2ArrayIdx(n4);
                    this.transTrgtStateList[n5][0] = n2;
                    break;
                }
            }
            bl = true;
            this.logChannel.log(1000000, 2032903, (long)n, (long)n2);
        } else {
            this.logChannel.log(1000000, 2032904, (long)n, (long)n2);
        }
        return bl;
    }

    public int getTopLevelState() {
        return this.topLevelStateID;
    }

    public Popup getPopup(int n) {
        for (int i = 0; i < this.popupIDList.length; ++i) {
            if (n == this.popupIDList[i]) {
                return Popup.newPopup(n, this.popupPriorityList[i], this.popupTopLevelStateIDList[i]);
            }
        }
        return null;
    }

    public int externalStates() {
        return this.extStateLabelList.length;
    }

    public String getExternalStateLabel(int n) {
        if (n > this.extStateLabelList.length) {
            return null;
        }
        return this.extStateLabelList[n];
    }

    public int getExternalStateID(int n) {
        if (n > this.extStateIDList.length) {
            return -1;
        }
        return this.extStateIDList[n];
    }

    public State getState(int n) {
        if (!this.responsibleFor(n)) {
            return null;
        }
        int n2 = this.id2ArrayIdx(n);
        if (n2 >= this.stateFlagList.length) {
            return null;
        }
        if (this.isIncludeSlot(n2)) {
            return State.newIncludeSlot(n, this.getSuperstateID(n2), this.getStateFlags(n2), this.getTriggerEventList(n2), this.getOutTransList(n2), this.getIncludeStateID(n));
        }
        if (this.isComposite(n2)) {
            return State.newCompositeState(n, this.getSuperstateID(n2), this.getStateFlags(n2), this.getTriggerEventList(n2), this.getOutTransList(n2), this.getMediatorIDList(n2));
        }
        return State.newSimpleState(n, this.getSuperstateID(n2), this.getStateFlags(n2), this.getScreenID(n2), this.getTriggerEventList(n2), this.getOutTransList(n2), this.getMediatorIDList(n2));
    }

    public int getHistory(int n) {
        if (!this.responsibleFor(n)) {
            return -1;
        }
        int n2 = this.id2ArrayIdx(n);
        if (n2 >= this.stateFlagList.length) {
            return -1;
        }
        if (!this.hasHistory(n2)) {
            return -1;
        }
        return this.stateHistoryList[n2];
    }

    public void setHistory(int n, int n2) {
        if (!this.responsibleFor(n)) {
            return;
        }
        int n3 = this.id2ArrayIdx(n);
        if (n3 >= this.stateFlagList.length) {
            return;
        }
        if (!this.hasHistory(n3)) {
            return;
        }
        this.stateHistoryList[n3] = n2;
        this.logChannel.log(10000000, 2032905, (long)n, (long)n2);
    }

    public void resetHistory(int n) {
        if (!this.responsibleFor(n)) {
            return;
        }
        int n2 = this.id2ArrayIdx(n);
        if (n2 >= this.stateFlagList.length) {
            return;
        }
        if (!this.hasHistory(n2)) {
            return;
        }
        this.stateHistoryList[n2] = this.stateDHSList[n2];
        this.logChannel.log(10000000, 2032906, (long)n, (long)this.stateDHSList[n2]);
    }

    public Transition getTransition(int n) {
        if (!this.responsibleFor(n)) {
            return null;
        }
        int n2 = this.id2ArrayIdx(n);
        if (n2 >= this.transFlagList.length) {
            return null;
        }
        return Transition.newTransition(n, this.getTransFlags(n2), this.getTrgtStates(n2), this.getTrgtStateFlagList(n2));
    }

    public EventMediator getEventMediator(int n) {
        int n2 = this.id2ArrayIdx(n);
        if (n2 >= this.mediatorList.length) {
            return null;
        }
        return this.mediatorList[this.id2ArrayIdx(n)];
    }

    public void execEnterAction(int n) {
    }

    public void execExitAction(int n) {
    }

    public void execTransitionAction(int n, int n2) {
    }

    public abstract boolean checkGuard(int var1, int var2);

    private int getSuperstateID(int n) {
        return this.stateSuperstateList[n];
    }

    private int getStateFlags(int n) {
        return this.stateFlagList[n];
    }

    private boolean isComposite(int n) {
        return (this.stateFlagList[n] & 1) == 1;
    }

    private boolean isInclude(int n) {
        return (this.stateFlagList[n] & 0x101) == 257;
    }

    private boolean isIncludeSlot(int n) {
        return (this.stateFlagList[n] & 0x251) == 593;
    }

    private int getIncludeStateID(final int n) {
        int n2 = -1;
        int i = 0;
        while (i < this.incSlotList.length) {
            if (n == this.incSlotList[i]) {
                n2 = this.incSlotStateIDList[i];
                if (n2 < 0) {
                    n2 = this.reqExtStateIDList[-n2];
                    break;
                }
                break;
            }
            else {
                ++i;
            }
        }
        return n2;
    }

    private int getScreenID(int n) {
        return this.stateDHSList[n];
    }

    private int[] getTriggerEventList(int n) {
        int[] nArray = this.stateTriggerEventList[n];
        if (nArray == null) {
            return EMPTY_INT_LIST;
        }
        return nArray;
    }

    private int[] getOutTransList(int n) {
        int[] nArray = this.stateOutTransList[n];
        if (nArray == null) {
            return EMPTY_INT_LIST;
        }
        return nArray;
    }

    private boolean hasHistory(int n) {
        return (this.stateFlagList[n] & 0x10) == 16;
    }

    private boolean hasMediator(int n) {
        return (this.stateFlagList[n] & 8) == 8;
    }

    private int[] getMediatorIDList(int n) {
        if (!this.hasMediator(n)) {
            return EMPTY_INT_LIST;
        }
        int[] nArray = this.stateMediatorList[n];
        if (nArray == null) {
            return EMPTY_INT_LIST;
        }
        return nArray;
    }

    private int getTransFlags(int n) {
        return this.transFlagList[n];
    }

    private boolean isIMTrans(int n) {
        return (this.transFlagList[n] & 1) == 1;
    }

    private int[] getTrgtStates(int n) {
        int[] nArray = this.transTrgtStateList[n];
        if (nArray == null) {
            nArray = EMPTY_INT_LIST;
        }
        if (this.isIMTrans(n)) {
            int[] nArray2 = new int[nArray.length];
            int n2;
            for (int i = 0; i < nArray.length; ++i) {
                n2 = nArray[i];
                if (n2 < 0) {
                    nArray2[i] = this.reqExtStateIDList[-n2];
                } else {
                    nArray2[i] = n2;
                }
            }
            return nArray2;
        }
        return nArray;
    }

    private int[] getTrgtStateFlagList(int n) {
        int[] nArray = this.transTrgtFlagList[n];
        if (nArray == null) {
            return EMPTY_INT_LIST;
        }
        return nArray;
    }

    protected int id2ArrayIdx(int n) {
        return n - this.moduleID * 10000;
    }

    protected boolean responsibleFor(int n) {
        return n / 10000 == this.moduleID;
    }

    public void lockScreen() {
        this.hmiService.lockCurrentScreen(this.terminalID, true);
    }

    public HMIModel getModel(int n) throws NoSuchElementException {
        HMIModel hMIModel = this.hmiService.getModel(n);
        if (hMIModel == null) {
            throw new NoSuchElementException("model " + n + " could not be retrieved");
        }
        return hMIModel;
    }

    public LogChannel getLogChannel() {
        return this.logChannel;
    }

    public LogChannel getEventLogChannel() {
        return this.eventLogChannel;
    }

    public void fireEvent(int n) {
        this.hmiService.fireSMEvent(this.terminalID, n);
    }

    public void registerMediator(EventMediator eventMediator, int[] nArray) {
        this.mediatorRegistry.registerMediator(eventMediator, nArray);
    }

    public void unregisterMediator(EventMediator eventMediator, int[] nArray) {
        this.mediatorRegistry.unregisterMediator(eventMediator, nArray);
    }

    public void execEnterAction(SMServices sMServices, int n) {
        this.execEnterAction(n);
    }

    public void execExitAction(SMServices sMServices, int n) {
        this.execExitAction(n);
    }

    public void execTransitionAction(SMServices sMServices, int n, int n2) {
        this.execTransitionAction(n, n2);
    }
}

