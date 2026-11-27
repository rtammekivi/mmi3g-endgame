/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.SpellerStack;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;

public class PreparePOIByNameSpellerCommand
extends Command {
    private SpellerStack.StackElement peekedStackElement;

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262685);
            Navigation.getInstance().getDSINav().liGetState();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
        Command.logChannel.log(1000000, 262686);
        SpellerStack spellerStack = AddressInputManager.getInstance().getSpellerStack();
        this.peekedStackElement = spellerStack.peekLastSelection();
        spellerStack.push(new SpellerStack.StackElement(lISpellerData));
        try {
            Command.logChannel.log(10000000, 262687);
            Navigation.getInstance().getDSINav().liRestoreState(this.peekedStackElement.spellerData);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262688);
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(1000000, 262689);
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262690, l);
        try {
            Command.logChannel.log(10000000, 262691);
            Navigation.getInstance().getDSINav().lispSetInput(this.peekedStackElement.selectionInput, true);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262692);
        DSIResponseContainer.getInstance().setPOIValueList(lIValuelist);
        DSIResponseContainer.getInstance().setPOIValueListCount(l);
        this.getCommandList().commandFinished();
    }
}

