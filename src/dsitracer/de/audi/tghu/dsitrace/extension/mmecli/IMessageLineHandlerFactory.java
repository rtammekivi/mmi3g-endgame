/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.extension.mmecli;

import de.audi.tghu.dsitrace.extension.mmecli.IMessageLineHandler;

public interface IMessageLineHandlerFactory {
    public IMessageLineHandler createHandler(int var1);
}

