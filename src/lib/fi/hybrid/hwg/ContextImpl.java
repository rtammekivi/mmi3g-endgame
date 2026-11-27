/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Context;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.Resource;

class ContextImpl
extends Resource
implements Context {
    private Graphics g;

    ContextImpl(NativeProxy nativeProxy) {
        super(nativeProxy);
        this.g = new Graphics(nativeProxy);
    }

    public Graphics getGraphics() {
        return this.g;
    }

    static native void initBitmapPool(int var0, int var1, int var2, int var3, int var4, int var5);

    static native void printPoolStats(int var0);

    static native int createComposite(int var0, int var1, int var2);

    static native int createEmptyBitmap(int var0, int var1, int var2, int var3);

    static native int createBitmapFromFile(int var0, int var1, String var2, boolean var3);

    static native int createBitmapFromResource(int var0, int var1, int var2, boolean var3);

    static native int createBitmapFromStream(int var0, int var1, boolean var2);

    static native int createUninitializedBitmap(int var0, int var1, boolean var2);

    static native int createTextElementString(int var0, int var1, String var2, int var3);

    static native int createTextElementArray(int var0, int var1, char[] var2, int var3, int var4, int var5);

    static native int createFont(int var0, String var1, int var2, int var3);

    static native void clear(int var0, int var1);

    static native void draw(int var0, int var1);

    static native void readPixels(int var0, int[] var1);

    static native boolean checkIsCurrent(int var0);

    static native int allocatedVidMem(int var0);
}

