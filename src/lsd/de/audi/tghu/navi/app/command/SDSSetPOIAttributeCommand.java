/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.Location;

public class SDSSetPOIAttributeCommand
extends LIBaseCommand {
    private int type;
    private String value;
    private short inputLevel;
    private Location location;
    private GCFConst gcfConst;

    public SDSSetPOIAttributeCommand(int n, String string, short s) {
        this.type = n;
        this.value = string;
        this.inputLevel = s;
        this.location = null;
        this.gcfConst = null;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262578);
            Navigation.getInstance().getDSINav().sdsSetPoiAttribute(this.type, this.value, this.inputLevel);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.gcfConst != null) {
            if (this.gcfConst == GCFContainer.ITEM_CHECK_NOT_AMBIGUOUS) {
                if (this.location != null) {
                    this.getCommandList().commandFinished();
                }
            } else {
                this.getCommandList().commandFinished();
            }
        }
    }

    public void sdsSetPoiAttributeResult(int n) {
        Command.logChannel.log(10000000, 262579, (long)n);
        Navigation.getInstance().getSdsHandler().sdsPOITypeAndValueSetResult(n);
        switch (n) {
            case 0: {
                this.gcfConst = GCFContainer.ITEM_CHECK_AMBIGUOUS;
                break;
            }
            case 1: {
                this.gcfConst = GCFContainer.ITEM_CHECK_HIERARCHICAL;
                break;
            }
            case 3: 
            case 4: {
                this.gcfConst = GCFContainer.ITEM_CHECK_INVALID;
                break;
            }
            case 2: {
                this.gcfConst = GCFContainer.ITEM_CHECK_NOT_AMBIGUOUS;
                break;
            }
            default: {
                Command.logChannel.log(10000, 262580, (long)n);
                this.gcfConst = GCFContainer.ITEM_CHECK_INVALID;
            }
        }
        this.checkFinished();
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262581);
        if (l == 0L) {
            this.location = location;
            this.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

