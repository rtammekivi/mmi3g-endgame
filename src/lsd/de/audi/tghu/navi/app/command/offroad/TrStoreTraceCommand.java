/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrStoreTraceCommand
extends Command {
    private String name;

    public TrStoreTraceCommand(String string) {
        this.name = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262614, (Object)this.name);
            Navigation.getInstance().getDSINav().trStoreTrace(this.name);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trStoreTraceResult(int n, long l, int n2) {
        Command.logChannel.log(10000000, 262615, (long)n, l, (long)n2);
        if (n == 0) {
            HMIListenerManager.getInstance().getOffroadBTListener().setCurrentTraceId(l);
            HMIListenerManager.getInstance().getOffroadBTListener().setCurrentTraceName(this.name);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

