/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.error.DumpInfoProvider;
import java.io.PrintStream;

class ScreenShotProvider
implements DumpInfoProvider {
    ScreenShotProvider() {
    }

    public String getName() {
        return "Screenshot";
    }

    public void dump(PrintStream printStream, String string) {
        if (printStream != System.out) {
            printStream.println("-- Screenshots: --");
            String string2 = string.substring(0, string.length() - 4) + "_0.png";
            Framework.getHMIService().takeScreenshot(0, string2);
            printStream.println("Screenshot dumped to " + string2);
        }
    }
}

