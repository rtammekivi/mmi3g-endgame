/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.hmi.view.IGUIManager;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import java.io.PrintStream;

public class IRootWindowImplQNX
extends IRootWindowImpl {
    private static final boolean BENCHMARK = false;
    private static boolean layersInitialized = true;
    protected long paintTimeEnd;
    protected long paintTimeBegin;
    protected boolean repainting = false;

    IRootWindowImplQNX() {
        super(0);
        Framework.getErrorManager().registerDumpInfoProvider(new RepaintProvider());
    }

    protected final void paintGUI() {
        this.paintTimeBegin = System.currentTimeMillis();
        if (this.currentScreen != null) {
            this.currentScreen.paint();
            IGUIManager iGUIManager = HMITerminalRegistry.getTerminal(0).getGUIManager();
            iGUIManager.draw();
            iGUIManager.swapBuffers();
            if (!layersInitialized) {
                FwHMI.getHMIServiceImpl().switchToDisplayContext(0, 0, 100, 0);
                layersInitialized = true;
            }
        }
        this.paintTimeEnd = System.currentTimeMillis();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void repaint() {
        this.repainting = true;
        try {
            this.paintGUI();
        }
        finally {
            this.repainting = false;
        }
    }

    public void dispose() {
    }

    private class RepaintProvider
    implements DumpInfoProvider {
        private RepaintProvider() {
        }

        public String getName() {
            return "RepaintInfo";
        }

        public void dump(PrintStream printStream, String string) {
            printStream.println(IRootWindowImplQNX.this.repainting ? "In Repaint" : "Not in Repaint");
            if (IRootWindowImplQNX.this.currentScreen != null) {
                printStream.println("Current Screen: " + IRootWindowImplQNX.this.currentScreen.getID());
            }
        }
    }
}

