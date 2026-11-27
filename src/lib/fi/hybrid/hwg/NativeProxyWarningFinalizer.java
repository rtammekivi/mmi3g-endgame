/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.HGContext;
import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Platform;

public class NativeProxyWarningFinalizer
extends NativeProxy {

    public void init(int n, HGContext hGContext, int n2) {
        super.init(n, hGContext, n2);
        if (n2 == -1) {
            Platform.ctxProxy = this;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void finalize() throws Throwable {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            if (this.handle != -1) {
                String string = null;
                if (this.classID >> 14 == 3) {
                    switch (this.classID & 0x3FFF) {
                        case 0: {
                            string = "Platform";
                            break;
                        }
                        case 1: {
                            string = "Display";
                            break;
                        }
                        case 2: {
                            string = "Surface";
                            break;
                        }
                        case 3: {
                            string = "Context";
                            break;
                        }
                        case 4: {
                            string = "Graphics";
                            break;
                        }
                        case 5: {
                            string = "Bitmap";
                            break;
                        }
                        case 6: {
                            string = "Composite";
                            break;
                        }
                        case 7: {
                            string = "TextElement";
                            break;
                        }
                        case 8: {
                            string = "Font";
                            break;
                        }
                        default: {
                            string = "Unknown HWG class";
                            break;
                        }
                    }
                } else if (this.classID >> 14 == 4) {
                    if ((this.classID & 0x3FFF) == 0) {
                        return;
                    }
                    string = "A2DG class " + (this.classID & 0x3FFF);
                } else {
                    return;
                }
                System.err.println("WARNING: " + string + " was not destroyed by the user");
            }
        }
    }

    public void forceFinalize() {
        NativeProxy.doFinalize(this.handle);
    }

}

