/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DelayCommand;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.navigation.Route;

public class NotifyRestCommand
extends DelayCommand {
    public static final long MAX_WAIT_DELAY = 30000L;
    private static final short[] NAV_ATTRIBUTES = new short[]{1, 2, 36, 55, 56, 5, 6, 57, 4, 7, 34, 8, 10, 51, 11, 12, 59, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 37, 25, 26, 54, 27, 28, 29, 44, 30, 31, 32, 33, 35, 38, 42, 45, 46, 47, 48, 49, 43, 39, 40, 41};
    private boolean rgStoppedReported;
    private boolean rgActiveReported;
    private boolean lispIsSpellerActiveReported;
    private boolean etcDemoModeStateReported;
    private boolean rmPersistentRouteReported;
    private static boolean notificationSet = false;

    public NotifyRestCommand() {
        super(30000L);
    }

    public long getTimeout() {
        return -1L;
    }

    public void execute() {
        if (notificationSet) {
            Command.logChannel.log(1000000, "NotifyRestCommand#execute() - notification already set.");
            this.getCommandList().commandFinished();
        } else {
            try {
                Command.logChannel.log(10000000, 262567, (long)NAV_ATTRIBUTES.length);
                this.timer.start();
                Navigation.getInstance().getDSINav().setNotification(NAV_ATTRIBUTES, (DSIListener)NavigationDSIListener.getInstance());
                notificationSet = true;
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        }
    }

    private void checkFinished() {
        if (this.rgStoppedReported && this.rgActiveReported && this.lispIsSpellerActiveReported && this.etcDemoModeStateReported && this.rmPersistentRouteReported) {
            this.timer.cancel();
            Navigation.getBenchmarkLogChannel().log(100000, 262568);
            OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_NAV_ATTR_READY);
            this.getCommandList().commandFinished();
        }
    }

    public void fireTimer(Timer timer) {
        Command.logChannel.log(10000000, 262569);
        if (timer == this.timer) {
            String string = this.printNotificationStatus();
            Command.logChannel.log(100000, 262570, (Object)string, 30000L);
            System.err.println("NotifyRestCommand#fireTimer() - Still waiting for some notifications after 30000ms!");
            System.err.println(string);
        }
    }

    private String printNotificationStatus() {
        return "\n\trgStoppedReported: " + this.rgStoppedReported + "\n\trgActiveReported: " + this.rgActiveReported + "\n\tlispIsSpellerActiveReported: " + this.lispIsSpellerActiveReported + "\n\tetcDemoModeStateReported: " + this.etcDemoModeStateReported + "\n\trmPersistentRouteReported: " + this.rmPersistentRouteReported;
    }

    public void updateRmPersistentRoute(Route route) {
        super.updateRmPersistentRoute(route);
        this.rmPersistentRouteReported = true;
        this.checkFinished();
    }

    public void updateEtcDemoModeState(boolean bl) {
        super.updateEtcDemoModeState(bl);
        this.etcDemoModeStateReported = true;
        this.checkFinished();
    }

    public void updateLispIsSpellerActive(boolean bl) {
        super.updateLispIsSpellerActive(bl);
        this.lispIsSpellerActiveReported = true;
        this.checkFinished();
    }

    public void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        this.rgActiveReported = true;
        this.checkFinished();
    }

    public void updateRgStopped(boolean bl) {
        super.updateRgStopped(bl);
        this.rgStoppedReported = true;
        this.checkFinished();
    }
}

