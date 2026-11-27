/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.infotainmentrecorder;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener;

public class DSIInfotainmentRecorderImpl
extends DSIBaseImpl
implements DSIInfotainmentRecorder {
    public static final short COMPONENTTYPE = 56;

    public DSIInfotainmentRecorderImpl(DSIManager dSIManager) {
        super((short)56, 0, dSIManager);
    }

    public DSIInfotainmentRecorderImpl(DSIManager dSIManager, int n) {
        super((short)56, n, dSIManager);
    }

    public DSIInfotainmentRecorderImpl(DSIManager dSIManager, int n, int n2) {
        super((short)56, n, n2, dSIManager);
    }

    public void mMIPanel_LogEntry(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void audioManagment_LogEntry(short s, short s2, short s3, short s4, long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(s);
        dSIStream.addElement(s2);
        dSIStream.addElement(s3);
        dSIStream.addElement(s4);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void keyBd_LogEntry(int n, int n2, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1002, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void timer_LogEntry(long l, long l2, long l3, long l4, long l5, long l6, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        dSIStream.addElement(l3);
        dSIStream.addElement(l4);
        dSIStream.addElement(l5);
        dSIStream.addElement(l6);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void memory_LogEntry(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_wake_up_reason_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_last_current_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_last_selected_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_current_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_selected_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1009, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_terminal_S15_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1010, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_state_transition_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1011, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void onOff_shutdown_reason_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1012, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void backupTrigger(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1013, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableTrigger(boolean bl, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(bl);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void logInit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1015, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void logBackup(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)56, this.getInstanceNumber(), (short)3, (short)1016, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "2.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIInfotainmentRecorder.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIInfotainmentRecorderListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIInfotainmentRecorderListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

