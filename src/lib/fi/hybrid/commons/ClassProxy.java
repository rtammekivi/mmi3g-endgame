/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

import fi.hybrid.commons.NativeProxy;

public interface ClassProxy {
    public Object createInstance(int var1, NativeProxy var2);

    public NativeProxy getNativeProxy(Object var1);
}

