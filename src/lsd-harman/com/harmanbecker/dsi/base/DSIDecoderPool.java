/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIChannelImpl;
import com.harmanbecker.dsi.base.DSIDecoderThread;
import java.io.StringWriter;
import java.util.Enumeration;
import java.util.Hashtable;

public class DSIDecoderPool {
    private Hashtable decoders = new Hashtable();
    private DSIChannelImpl parent;

    public DSIDecoderPool(DSIChannelImpl dSIChannelImpl) {
        this.parent = dSIChannelImpl;
    }

    private void dbg(String string) {
        this.parent.addDiagnose(string);
    }

    public DSIDecoderThread getDecoderThread(short s, int n) {
        try {
            DSIDecoderThread dSIDecoderThread = (DSIDecoderThread)this.decoders.get(String.valueOf(s) + ":" + String.valueOf(n));
            if (null == dSIDecoderThread) {
                this.dbg("creating decoder thread (ct:" + s + " / inst:" + n + ")");
                dSIDecoderThread = new DSIDecoderThread(this.parent, s, n);
                dSIDecoderThread.start();
                this.decoders.put(String.valueOf(s) + ":" + String.valueOf(n), dSIDecoderThread);
            }
            return dSIDecoderThread;
        }
        catch (NullPointerException nullPointerException) {
            this.dbg("failed creating decoder thread - list of decoders not initialized or decoder thread object could not be created!");
            return null;
        }
    }

    private void stopDecoderThread(DSIDecoderThread dSIDecoderThread) {
        try {
            this.dbg("stopping decoder for ct:" + dSIDecoderThread.getComponentType() + " / inst:" + dSIDecoderThread.getInstanceNumber());
            dSIDecoderThread.interrupt();
        }
        catch (NullPointerException nullPointerException) {
            this.dbg("unable to stop decoder thread - decoder thread is null");
        }
    }

    public void stop() {
        try {
            Enumeration enumeration = this.decoders.elements();
            while (enumeration.hasMoreElements()) {
                DSIDecoderThread dSIDecoderThread = (DSIDecoderThread)enumeration.nextElement();
                this.stopDecoderThread(dSIDecoderThread);
            }
            this.decoders.clear();
            this.dbg("stopping all decoders successfull");
        }
        catch (NullPointerException nullPointerException) {
            this.dbg("stopping all decoders failed!");
        }
    }

    public String toString() {
        try {
            StringWriter stringWriter = new StringWriter();
            Enumeration enumeration = this.decoders.elements();
            while (enumeration.hasMoreElements()) {
                DSIDecoderThread dSIDecoderThread = (DSIDecoderThread)enumeration.nextElement();
                stringWriter.write(dSIDecoderThread.toString() + ";");
            }
            return stringWriter.toString();
        }
        catch (NullPointerException nullPointerException) {
            return "no decoders defined!";
        }
    }
}

