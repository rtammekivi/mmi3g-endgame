/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class SDSPOIShortcutSetCommand
extends Command {
    private int poiMode;
    private int poiCategory;

    public SDSPOIShortcutSetCommand(int n, int n2) {
        this.poiMode = n;
        this.poiCategory = n2;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262538);
            Navigation.getInstance().getDSINav().sdsPoiShortcutSet(this.poiMode, this.poiCategory);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void sdsPoiShortcutSetResult(int n, int n2) {
        Command.logChannel.log(10000000, 262539);
        Navigation.getInstance().getSdsHandler().sdsPOIShortcutSetResult(n, n2);
        this.getCommandList().commandFinished();
    }
}

