/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.commandlist;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import org.dsi.ifc.base.DSIListener;

public abstract class Command
implements DSIListener {
    protected CommandList commandList;
    protected LogChannel logger;

    public Command(LogChannel logChannel) {
        this.logger = logChannel;
    }

    public CommandList getCommandList() {
        return this.commandList;
    }

    public void setCommandList(CommandList commandList) {
        this.commandList = commandList;
    }

    public abstract void execute();

    public void abort() {
        this.logger.log(10000000, 2032016);
    }

    public abstract String toString();

    public void asyncException(int n, String string, int n2) {
        this.logger.log(10000000, 2032017, (Object)string, (long)n, (long)n2);
    }
}

