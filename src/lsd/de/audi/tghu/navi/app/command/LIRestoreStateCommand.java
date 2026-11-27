/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;

public class LIRestoreStateCommand
extends LIBaseCommand {
    private LISpellerData spellerState;
    private final boolean refreshNavDestForm;
    private boolean updateSpellerResultResponded = false;
    private boolean liValueListResponded = false;
    private boolean liCurrentStateResponded = false;

    public LIRestoreStateCommand(LISpellerData lISpellerData, boolean bl) {
        this.spellerState = lISpellerData;
        this.refreshNavDestForm = bl;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262542);
            Navigation.getInstance().getDSINav().liRestoreState(this.spellerState);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.liValueListResponded && this.updateSpellerResultResponded && this.liCurrentStateResponded) {
            HMIListenerManager.getInstance().getAddressInputDynamicDataListener().updateListChoiceModels();
            this.getCommandList().commandFinished();
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(10000000, 262543);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4);
            this.updateSpellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(10000000, 262544, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        this.liValueListResponded = true;
        this.checkFinished();
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262545, this.refreshNavDestForm, (Object)LocationFormatter.formatLocationShort(location));
        if (l == 0L) {
            if (this.refreshNavDestForm) {
                this.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            } else {
                DSIResponseContainer.getInstance().setLiCurrentState(bl, location, bl2, bl3, bl4, nArray);
            }
            this.liCurrentStateResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

