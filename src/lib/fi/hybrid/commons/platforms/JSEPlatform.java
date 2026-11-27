/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons.platforms;

import fi.hybrid.commons.PlatformSpecific;

public class JSEPlatform
implements PlatformSpecific {
    public void initialize() {
        String string = System.getProperty("hybrid.nativelibrary");
        if (string == null) {
            string = "hybrid";
        }
        System.loadLibrary(string);
    }

    public void deinitialize() {
    }
}

