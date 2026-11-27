/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import org.dsi.ifc.base.DSIListener;

public class SetNotificationCommand
extends Command {
    private short[] attributes;

    public SetNotificationCommand(short[] sArray) {
        this.attributes = sArray;
    }

    public void execute() {
        if (this.attributes != null && this.attributes.length > 0) {
            try {
                Command.logChannel.log(10000000, "NotifyRestCommand#execute() - calling setNotification( %1 )", (long)this.attributes.length);
                Navigation.getInstance().getDSINav().setNotification(this.attributes, (DSIListener)NavigationDSIListener.getInstance());
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        }
        this.getCommandList().commandFinished();
    }
}

