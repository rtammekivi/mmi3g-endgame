/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.msg;

import de.audi.atip.msg.MessageDistributor;

public interface MessageListener {
    public void addMessageDistributor(MessageDistributor var1);

    public void processMessage(int var1);
}

