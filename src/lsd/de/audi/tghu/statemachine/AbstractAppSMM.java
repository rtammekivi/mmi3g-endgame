/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine;

import de.audi.atip.statemachine.ApplicationSMM;
import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.tghu.statemachine.AbstractSMM;

public abstract class AbstractAppSMM
extends AbstractSMM
implements ApplicationSMM {
    private int soundClosed;

    public AbstractAppSMM(int n, String string, int n2, String string2) {
        super(n, string, n2, string2);
    }

    protected abstract void init();

    protected void addSoundSlot(int n) {
        int n2 = this.moduleID * 10000 + this.stateSuperstateList.length;
        int n3 = this.moduleID * 10000 + this.transFlagList.length;
        int n4 = this.id2ArrayIdx(this.topLevelStateID);
        this.incSlotList = AbstractAppSMM.add(this.incSlotList, n2);
        this.incSlotStateIDList = AbstractAppSMM.add(this.incSlotStateIDList, n);
        this.stateSuperstateList = AbstractAppSMM.add(this.stateSuperstateList, this.topLevelStateID);
        this.stateDHSList = AbstractAppSMM.add(this.stateDHSList, -1);
        this.stateFlagList = AbstractAppSMM.add(this.stateFlagList, 593);
        this.stateTriggerEventList = AbstractAppSMM.add(this.stateTriggerEventList, new int[]{1, 2, 134});
        this.stateOutTransList = AbstractAppSMM.add(this.stateOutTransList, new int[]{n3, n3 + 1, n3 + 1});
        if (this.stateMediatorList != null) {
            this.stateMediatorList = AbstractAppSMM.add(this.stateMediatorList, null);
        }
        this.stateTriggerEventList[n4] = AbstractAppSMM.add(this.stateTriggerEventList[n4], AndroidAutoLink.SOUND);
        this.stateOutTransList[n4] = AbstractAppSMM.add(this.stateOutTransList[n4], n3 + 2);
        this.transFlagList = AbstractAppSMM.add(AbstractAppSMM.add(AbstractAppSMM.add(this.transFlagList, 1), 8), 0);
        this.transTrgtStateList = AbstractAppSMM.add(AbstractAppSMM.add(AbstractAppSMM.add(this.transTrgtStateList, new int[]{n}), new int[]{this.topLevelStateID}), new int[]{n2});
        this.transTrgtFlagList = AbstractAppSMM.add(AbstractAppSMM.add(AbstractAppSMM.add(this.transTrgtFlagList, new int[]{0}), new int[]{0}), new int[]{0});
        this.soundClosed = n3 + 1;
    }

    protected boolean soundClosed(int n) {
        if (n != this.soundClosed) {
            return false;
        }
        AndroidAutoLink.soundClosed();
        return true;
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

    public void setTopLevelSuperstate(int n) {
        int n2 = this.id2ArrayIdx(this.topLevelStateID);
        this.stateSuperstateList[n2] = n;
        this.logChannel.log(1000000, 2032895, (long)n);
    }
}

