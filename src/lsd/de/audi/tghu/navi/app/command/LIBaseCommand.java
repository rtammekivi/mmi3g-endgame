/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;

public abstract class LIBaseCommand
extends Command {
    public void defLispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4);
            HMIListenerManager.getInstance().getAddressInputDynamicDataListener().lispUpdateSpellerResult();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void defLiValueList(LIValuelist lIValuelist, long l) {
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        HMIListenerManager.getInstance().getAddressInputDynamicDataListener().liValueList();
    }

    public void defLiCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLiCurrentState(bl, location, bl2, bl3, bl4, nArray);
            AddressInputScreenHelper.getInstance().updateNavDestForm();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

