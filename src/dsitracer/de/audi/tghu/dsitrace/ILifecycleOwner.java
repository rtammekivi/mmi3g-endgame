/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.osgi.framework.BundleContext
 */
package de.audi.tghu.dsitrace;

import org.osgi.framework.BundleContext;

public interface ILifecycleOwner {
    public void start(BundleContext var1) throws Exception;

    public void stop(BundleContext var1) throws Exception;
}

