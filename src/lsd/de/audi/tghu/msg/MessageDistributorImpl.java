/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.msg;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import java.util.ArrayList;

public class MessageDistributorImpl
implements MessageDistributor {
    private static MessageDistributorImpl instance;
    static ArrayList listeners;
    static LogChannel logChannel;

    private MessageDistributorImpl() {
        logChannel = Framework.getLogChannel("Fw.Message.Main");
    }

    public static MessageDistributorImpl getInstance() {
        if (instance == null) {
            instance = new MessageDistributorImpl();
        }
        return instance;
    }

    public void sendMessage(final int n) {
        if (MessageDistributorImpl.listeners == null) {
            if (MessageDistributorImpl.logChannel != null) {
                MessageDistributorImpl.logChannel.log(10000, 2032645);
            }
            return;
        }
        for (int size = MessageDistributorImpl.listeners.size(), i = 0; i < size; ++i) {
            try {
                ((MessageListener)MessageDistributorImpl.listeners.get(i)).processMessage(n);
            }
            catch (final Exception ex) {
                MessageDistributorImpl.logChannel.log(100000, 2032646, n, ex);
            }
        }
        if (MessageDistributorImpl.logChannel != null) {
            MessageDistributorImpl.logChannel.log(10000000, 2032647, n);
        }
    }

    void deinit() {
        if (MessageDistributorImpl.listeners != null) {
            for (int size = MessageDistributorImpl.listeners.size(), i = 0; i < size; ++i) {
                ((MessageListener)MessageDistributorImpl.listeners.get(i)).addMessageDistributor(null);
            }
            MessageDistributorImpl.listeners = null;
        }
    }

    public void addListener(MessageListener messageListener) {
        if (listeners == null) {
            listeners = new ArrayList();
        }
        listeners.add(messageListener);
        if (logChannel != null) {
            logChannel.log(10000000, 2032648, (Object)messageListener);
        }
        messageListener.addMessageDistributor(this);
    }

    public void removeListener(MessageListener messageListener) {
        if (messageListener == null) {
            return;
        }
        messageListener.addMessageDistributor(null);
        listeners.remove(messageListener);
        if (logChannel != null) {
            logChannel.log(10000000, 2032649, (Object)messageListener);
        }
    }
}

