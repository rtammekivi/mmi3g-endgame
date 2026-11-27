/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.Location;

public class SDSSetDestinationCommand
extends LIBaseCommand {
    private int destinationType;
    private String destinationValue;
    private int refinementLevel;
    private String fileName;
    private int columns;
    private boolean sdsResultResponded = false;
    private boolean liCurrentStateResponded = false;

    public SDSSetDestinationCommand(int n, String string, int n2, String string2, int n3) {
        this.columns = n3;
        this.destinationType = n;
        this.destinationValue = string;
        this.fileName = string2;
        this.refinementLevel = n2;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262603);
            Navigation.getInstance().getDSINav().sdsSetDestination(this.destinationType, this.destinationValue, this.refinementLevel, this.fileName, this.columns);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    protected void checkFinished() {
        if (this.sdsResultResponded && this.liCurrentStateResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
        Command.logChannel.log(10000000, 262604);
        super.sdsSetDestinationResult(string, n, n2);
        this.sdsResultResponded = true;
        this.checkFinished();
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262605);
        if (l == 0L) {
            this.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            this.liCurrentStateResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public synchronized void setSdsResultResponded(boolean bl) {
        this.sdsResultResponded = bl;
    }
}

