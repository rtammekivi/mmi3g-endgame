// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.statemachine;

import de.audi.atip.statemachine.ApplicationSMM;
import de.audi.atip.statemachine.SystemSMM;

public abstract class AbstractSysSMM extends AbstractSMM implements SystemSMM
{
    protected int[] smmSlotList;
    protected int[] smmSlotModuleIDList;
    
    public AbstractSysSMM(final int n, final String s, final int n2, final String s2) {
        super(n, s, n2, s2);
        if (this.smmSlotList == null) {
            this.smmSlotList = AbstractSMM.EMPTY_INT_LIST;
        }
        if (this.smmSlotModuleIDList == null) {
            this.smmSlotModuleIDList = AbstractSMM.EMPTY_INT_LIST;
        }
    }
    
    protected abstract void init();
    
    public void registerSMM(final ApplicationSMM applicationSMM) {
        for (int i = 0; i < this.smmSlotList.length; ++i) {
            if (applicationSMM.getModuleID() == this.smmSlotModuleIDList[i]) {
                super.logChannel.log(1000000, 2032893, applicationSMM.getSMMName(), applicationSMM.getModuleID());
                applicationSMM.setTopLevelSuperstate(this.smmSlotList[i]);
                break;
            }
        }
    }
    
    public void deregisterSMM(final ApplicationSMM applicationSMM) {
        super.logChannel.log(1000000, 2032894, applicationSMM.getSMMName(), applicationSMM.getModuleID());
        applicationSMM.setTopLevelSuperstate(-10);
    }
}
