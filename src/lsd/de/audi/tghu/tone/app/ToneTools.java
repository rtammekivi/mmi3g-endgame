// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tone.app;

import de.audi.atip.sysapp.SysConst;
import de.audi.atip.hmi.modelaccess.RangeModelApp;

public class ToneTools
{
    public static boolean updateModel(final RangeModelApp rangeModelApp, final int value) {
        final boolean b = rangeModelApp.getValue() != value;
        if (b) {
            rangeModelApp.setValue(value);
        }
        return b;
    }
    
    public static boolean isVehicleQ5orB8() {
        switch (SysConst.getSysConst(30)) {
            case 3:
            case 4: {
                return true;
            }
            default: {
                return false;
            }
        }
    }
}
