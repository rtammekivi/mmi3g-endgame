/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class LISPSetInputCommand
extends LIBaseCommand {
    private String input;
    private boolean autoSelectInput;

    public LISPSetInputCommand(String string, boolean bl) {
        this.autoSelectInput = bl;
        this.input = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262527, (Object)this.input);
            Navigation.getInstance().getDSINav().lispSetInput(this.input, this.autoSelectInput);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262528);
        if (l == 0L) {
            this.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            this.tryToAddToLastCityHistory(bl, location);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    private void tryToAddToLastCityHistory(boolean bl, Location location) {
        int n = DSIResponseContainer.getInstance().getLispCurrentSelectionCriterion();
        int n2 = DSIResponseContainer.getInstance().getLispPreviousSelectionCriterion();
        boolean bl2 = false;
        if (n == 2) {
            bl2 = !bl;
        }
        if (n == 127) {
            bl2 = n2 == 2;
        }
        if (bl2) {
            SpellerContext spellerContext = AddressInputManager.getInstance().getSpellerStack().getActiveSC();
            int n3 = spellerContext == null ? 0 : spellerContext.getContextID();
            if (n3 == 0) {
                boolean bl5 = DSIResponseContainer.getInstance().isLiIsStreetNameInCityAvailable();
                CityHistory.getInstance().addLastCity(location, bl5);
            } else {
                Command.logChannel.log(10000000, "LISPSetInputCommand#tryToAddToLastCityHistory() - Location: %1 not added! CTX_DEFAULT is not active (%2)!", (Object)LocationFormatter.formatLocationShort(location), (long)n3);
            }
        }
    }

    public void setInput(String string) {
        this.input = string;
    }
}

