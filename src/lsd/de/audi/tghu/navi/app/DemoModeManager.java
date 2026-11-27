/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.SetupListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.RGSetPosition;
import de.audi.tghu.navi.app.command.RGStartGuidanceRoute;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

public class DemoModeManager
implements TimerListener {
    public static final int DEMO_MODE_REPEAT_TIME = 5000;
    private static DemoModeManager demoModeManager;
    private LogChannel logChannel = Navigation.getLogChannel();
    private Timer repeatDemoModeTimer = new Timer(5000L, true, this);
    private Route demoRoute;

    private DemoModeManager() {
        this.setDemoModeRoute(null);
    }

    public static DemoModeManager getInstance() {
        if (demoModeManager == null) {
            demoModeManager = new DemoModeManager();
        }
        return demoModeManager;
    }

    public void setDemoModeRoute(Route route) {
        this.logChannel.log(10000000, 262220, (Object)RouteUtil.formatRouteShort(route));
        if (this.repeatDemoModeTimer.isRunning()) {
            this.repeatDemoModeTimer.cancel();
        }
        if (DSIResponseContainer.getInstance().isEtcDemoMode()) {
            this.demoRoute = route;
        } else {
            this.demoRoute = null;
        }
    }

    public void checkRepeatingDemoMode() {
        if (this.repeatDemoModeTimer.isRunning()) {
            this.repeatDemoModeTimer.cancel();
        }
        if (DSIResponseContainer.getInstance().isEtcDemoMode() && this.demoRoute != null) {
            this.logChannel.log(10000000, 262222);
            this.repeatDemoModeTimer.restart();
        } else {
            this.logChannel.log(10000000, "DemoModeManager#checkRepeatingDemoMode() - condition not fulfilled!");
        }
    }

    private void restartDemoModeRoute() {
        boolean bl = DSIResponseContainer.getInstance().isEtcDemoMode();
        boolean bl2 = DSIResponseContainer.getInstance().isRgActive();
        boolean bl3 = this.demoRoute != null;
        this.logChannel.log(10000000, 262223, bl, bl3, bl2);
        if (bl && bl3 && !bl2) {
            this.logChannel.log(10000000, 262224, (Object)RouteUtil.formatRouteShort(this.demoRoute));
            int n = RouteManager.getInstance().getCurrentRouteType();
            int n2 = RouteUtil.getRouteLength(this.demoRoute);
            SetupListener setupListener = HMIListenerManager.getInstance().getSetupListener();
            Location location = setupListener.getDemoModeStartPosition();
            CommandList commandList = new CommandList(1);
            commandList.add(new RGSetPosition(location));
            if (n == 0 && n2 > 1) {
                commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
                commandList.add(new RmMakeRoutePersistentCommand(this.demoRoute));
                commandList.add(new ReenterNDFCommand());
            } else {
                commandList.add(new RmMakeRoutePersistentCommand(this.demoRoute, 0));
            }
            commandList.add(new RGStartGuidanceRoute(0, false));
            commandList.execute("DemoModeManager#restartDemoModeRoute()");
        } else {
            this.logChannel.log(10000000, 262225);
        }
    }

    public void fireTimer(Timer timer) {
        if (timer == this.repeatDemoModeTimer) {
            this.restartDemoModeRoute();
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

