/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandListManager;
import org.dsi.ifc.base.DSIListener;

public class TMCCmdListManager
extends CommandListManager {

    public TMCCmdListManager(LogChannel logChannel, DSIListener dSIListener) {
        super(logChannel, dSIListener);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear() {
        synchronized (de.audi.tghu.commandlist.CommandList.class) {
            this.activeCommandList = null;
            this.commandlistQueue.clear();
        }
    }

}

