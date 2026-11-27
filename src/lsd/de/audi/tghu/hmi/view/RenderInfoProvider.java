/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.error.DumpInfoProvider;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import java.io.PrintStream;

public class RenderInfoProvider
implements DumpInfoProvider {
    private int terminalID = 0;

    public RenderInfoProvider(int n) {
        this.terminalID = n;
    }

    public String getName() {
        return "RenderInformation_" + this.terminalID;
    }

    public void dump(PrintStream printStream, String string) {
        printStream.println("-- RenderInfo terminal: " + this.terminalID + " --");
        HMITerminalImpl hMITerminalImpl = (HMITerminalImpl)HMITerminalRegistry.getTerminal(this.terminalID);
        if (hMITerminalImpl != null) {
            HWGManager hWGManager = hMITerminalImpl.getHWGManager();
            printStream.println(hWGManager.getErrorInfo());
        } else {
            printStream.println("No terminal available for terminal ID:" + this.terminalID);
        }
    }
}

