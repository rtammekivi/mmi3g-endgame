/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DelayCommand;

public class HandleRenderingInfoProviderCommand
extends DelayCommand {
    public static final long MAX_WAIT_DELAY = 30000L;

    public HandleRenderingInfoProviderCommand() {
        super(30000L);
    }

    public void execute() {
        if (Navigation.getInstance().getRenderingInfoProvider() == null) {
            Command.logChannel.log(10000000, 262530);
            this.timer.start();
        } else {
            Command.logChannel.log(10000000, 262531);
            this.getCommandList().commandFinished();
        }
    }

    public void updateRenderingInfoProvider(RenderingInfoProvider renderingInfoProvider) {
        Command.logChannel.log(10000000, 262532, (Object)renderingInfoProvider);
        this.timer.cancel();
        super.updateRenderingInfoProvider(renderingInfoProvider);
        this.getCommandList().commandFinished();
    }

    public void fireTimer(Timer timer) {
        Command.logChannel.log(10000000, 262533);
        if (timer == this.timer) {
            Command.logChannel.log(100000, 262534, 30000L);
            this.getCommandList().commandFinished();
        }
    }
}

