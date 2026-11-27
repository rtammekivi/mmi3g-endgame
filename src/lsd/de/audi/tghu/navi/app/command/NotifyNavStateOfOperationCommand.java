/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import org.dsi.ifc.base.DSIListener;

public class NotifyNavStateOfOperationCommand
extends Command {
    private boolean waitForFullyOperable = false;

    public NotifyNavStateOfOperationCommand(boolean bl) {
        this.waitForFullyOperable = bl;
    }

    public long getTimeout() {
        return this.waitForFullyOperable ? -1L : super.getTimeout();
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262551);
            Navigation.getInstance().getDSINav().setNotification(new short[]{52}, (DSIListener)NavigationDSIListener.getInstance());
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void updateNavstateOfOperation(int n) {
        Command.logChannel.log(10000000, 262552, (long)n);
        super.updateNavstateOfOperation(n);
        if (this.waitForFullyOperable) {
            if (n == 5) {
                Navigation.getBenchmarkLogChannel().log(100000, 262553);
                Command.logChannel.log(10000000, 262554);
                OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_NAV_FULLY_OP);
                this.getCommandList().commandFinished();
            }
        } else {
            this.getCommandList().commandFinished();
        }
    }
}

