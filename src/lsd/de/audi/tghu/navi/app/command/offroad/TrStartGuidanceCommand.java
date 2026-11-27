/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import org.dsi.ifc.navigation.RouteOptions;

public class TrStartGuidanceCommand
extends Command {
    private boolean waitOnActive;
    private long traceId;
    private RouteOptions routeOptions;
    private boolean isBacktracing = false;

    public TrStartGuidanceCommand(long l, RouteOptions routeOptions, boolean bl) {
        this.traceId = l;
        this.routeOptions = routeOptions;
        this.waitOnActive = bl;
        this.isBacktracing = (routeOptions.getRouteOptions() & 0x40000L) > 0L;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262622, (Object)this.routeOptions, this.traceId);
            Navigation.getInstance().getDSINav().trStartGuidance(this.traceId, this.routeOptions);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        if (!this.waitOnActive || DSIResponseContainer.getInstance().isRgActive()) {
            this.getCommandList().commandFinished();
        }
    }

    public void updateRgActive(boolean bl) {
        Command.logChannel.log(10000000, 262623, bl);
        super.updateRgActive(bl);
        if (bl) {
            int n = this.isBacktracing ? 2 : 1;
            Navigation.getModelBank().navOffrBTTracingChoice.setValue(n);
            this.getCommandList().commandFinished();
        }
    }
}

