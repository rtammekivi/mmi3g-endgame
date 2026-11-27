/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIChannel;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamFactory;
import java.io.StringWriter;
import java.util.LinkedList;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public abstract class DSIBaseImpl
implements DSIBase {
    private int loglevel = -1;
    public static final short PT_UNKNOWN = 0;
    public static final short PT_RECEIPT = 1;
    public static final short PT_NOTIFY = 2;
    public static final short PT_REQUEST = 3;
    public static final short PT_RESPONSE = 4;
    public static final short CT_UNKNOWN = 0;
    public static final short CT_BASE = -1;
    public static final short RT_SETNOTIFICATIONS = -28672;
    public static final short RT_CLRNOTIFICATIONS = -28671;
    public static final short RT_STARTMODULETEST = -4095;
    public static final short RT_STOPMODULETEST = -4094;
    public static final short RT_MODULETESTITEMS = -4093;
    public static final short RP_ASYNCEXCEPTION = -26224;
    public static final short ATTR_UNKNOWN = 0;
    public static final short ATTR_STARTMODULETEST = 9991;
    public static final short ATTR_STOPMODULETEST = 9992;
    private short componentType;
    private int instanceNumber;
    private DSIManager manager;
    private DSIStreamFactory streamFactory;
    private int channelNumber;
    protected short[] attributes = null;
    public static final int CHANNELNUMBER_EXT_A = 1;
    public static final int CHANNELNUMBER_SYSTEM = 0;
    boolean enabledDebug = false;

    public int getChannelNumber() {
        return this.channelNumber;
    }

    public DSIBaseImpl(short s, DSIManager dSIManager) {
        this(s, 0, 0, dSIManager);
    }

    public DSIBaseImpl(short s, int n, DSIManager dSIManager) {
        this(s, n, 0, dSIManager);
    }

    public DSIBaseImpl(short s, int n, int n2, DSIManager dSIManager) {
        this.manager = dSIManager;
        this.componentType = s;
        this.instanceNumber = n;
        this.channelNumber = n2;
        try {
            this.streamFactory = dSIManager.getStreamFactory();
        }
        catch (NullPointerException nullPointerException) {
            this.streamFactory = new DSIStreamFactory();
        }
        this.enabledDebug = dSIManager.isDebugEnabled();
    }

    public final DSIStream getStreamSend() throws DSIFatalException {
        return this.streamFactory.getStream();
    }

    public final void close() {
        try {
            this.clearNotification();
        }
        catch (DSIFatalException dSIFatalException) {
            dSIFatalException.printStackTrace();
        }
        catch (DSINonFatalException dSINonFatalException) {
            dSINonFatalException.printStackTrace();
        }
    }

    public int generateHandle() {
        int n = -1;
        try {
            n = this.manager.generateHandle();
        }
        catch (NullPointerException nullPointerException) {
            n = (int)(System.currentTimeMillis() & 0xFFFFFFFFFFFFFFFFL);
        }
        return n;
    }

    public final void sendStream(DSIStream dSIStream, int n) throws DSIFatalException, DSINonFatalException {
        DSIChannel dSIChannel = this.getChannel(n);
        try {
            dSIChannel.sendStream(dSIStream);
            dSIStream.dispose();
        }
        catch (NullPointerException nullPointerException) {
            if (null == dSIStream) {
                throw new DSINonFatalException("send stream failed - stream is empty!");
            }
            if (null == dSIChannel) {
                dSIStream.dispose();
                DSILog.getInstance().ERROR("send stream failed - channel number " + n + " not defined!");
                throw new DSIFatalException("send stream failed - channel number " + n + " not defined!");
            }
        }
        catch (DSIFatalException dSIFatalException) {
            DSILog.getInstance().ERROR(dSIFatalException.getMessage());
            throw new DSIFatalException(dSIFatalException.getMessage());
        }
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("send stream successfull");
        }
    }

    public final String getInterfaceClassName(DSIListener dSIListener) {
        String string = null;
        try {
            Class[] classArray = dSIListener.getClass().getInterfaces();
            String string2;
            for (int i = 0; i < classArray.length; ++i) {
                string2 = classArray[i].getName();
                if (string2.startsWith("org.dsi.ifc.")) {
                    string = string2;
                    break;
                }
            }
        }
        catch (NullPointerException nullPointerException) {
            string = null;
        }
        return string;
    }

    public abstract Class getServiceAdapterInterfaceClass();

    public abstract short[] getAllAttributes();

    protected void setNotification(DSIListener dSIListener, short[] sArray, String string) throws DSIFatalException, DSINonFatalException {
        try {
            dSIListener.getClass().isInstance(Class.forName(string));
            DSIListenerImpl dSIListenerImpl = this.manager.getInternalListener(this.getComponentType(), this.getInstanceNumber());
            dSIListenerImpl.addAttributes(dSIListener, sArray);
            if (null != sArray) {
                this.sendSetNotifications(sArray);
            }
        }
        catch (ClassNotFoundException classNotFoundException) {
            throw new DSINonFatalException("failed setting notification - given listener has no DSI listener interface!");
        }
        catch (NullPointerException nullPointerException) {
            throw new DSINonFatalException("failed setting notification - no listener given!");
        }
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        if (null != sArray) {
            if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
                DSILog.getInstance().DEBUG("setting " + sArray.length + " notifications ...");
            }
            this.sendSetNotifications(sArray);
        } else if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("setting 0 notifications ...");
        }
    }

    public final void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        short[] sArray = new short[1];
        sArray[0] = s;
        this.setNotification(sArray, dSIListener);
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(this.getAllAttributes(), dSIListener);
    }

    protected LinkedList getWrongAttributes(short[] sArray, short[] sArray2) {
        LinkedList linkedList = new LinkedList();
        if (null == sArray) {
            return linkedList;
        }
        if (null == sArray2) {
            for (int i = 0; i < sArray.length; ++i) {
                linkedList.add(new Short(sArray[i]));
            }
            return linkedList;
        }
        for (int i = 0; i < sArray.length; ++i) {
            boolean bl = false;
            for (int j = 0; j < sArray2.length; ++j) {
                if (sArray[i] == sArray2[j]) {
                    bl = true;
                    break;
                }
            }
            if (false == bl) {
                linkedList.add(new Short(sArray[i]));
            }
        }
        return linkedList;
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        try {
            DSIListenerImpl dSIListenerImpl = this.manager.getInternalListener(this.getComponentType(), this.getInstanceNumber());
            short[] sArray2 = dSIListenerImpl.removeAttributes(dSIListener, sArray);
            if (null != sArray2) {
                this.sendClrNotifications(sArray2);
            }
            LinkedList linkedList = this.getWrongAttributes(sArray, this.getAllAttributes());
            if (0 < linkedList.size()) {
                StringWriter stringWriter = new StringWriter();
                for (int i = 0; i < linkedList.size(); ++i) {
                    if (0 < stringWriter.toString().length()) {
                        stringWriter.write(", ");
                    }
                    stringWriter.write(String.valueOf(((Short)linkedList.get(i)).shortValue()));
                }
                throw new DSINonFatalException("warning clearing notifications in " + this.getClass().getName() + " - unknown attributes : " + stringWriter.toString());
            }
        }
        catch (NullPointerException nullPointerException) {
            throw new DSINonFatalException("failed clearing notifications in " + this.getClass().getName() + " - NullPointerException");
        }
    }

    public final void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        short[] sArray = new short[1];
        sArray[0] = s;
        this.clearNotification(sArray, dSIListener);
    }

    public final void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.clearNotification(this.getAllAttributes(), dSIListener);
    }

    private void clearNotification() throws DSIFatalException, DSINonFatalException {
        this.clearNotification(this.getAllAttributes(), null);
    }

    private void sendSetNotifications(short[] sArray) throws DSIFatalException, DSINonFatalException {
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            DSILog.getInstance().DEBUG("send set notifications ...");
        }
        try {
            DSIStream dSIStream = this.getStreamSend();
            dSIStream.init(this.getComponentType(), this.getInstanceNumber(), (short)3, (short)-28672, this.generateHandle());
            if (null != sArray) {
                dSIStream.addElement(sArray.length);
                for (int i = 0; i < sArray.length; ++i) {
                    dSIStream.addElement(sArray[i]);
                }
            } else {
                dSIStream.addElement(0);
            }
            this.sendStream(dSIStream, this.getChannelNumber());
        }
        catch (NullPointerException nullPointerException) {
            throw new DSIFatalException("failed sending notifications - sending stream object is null!");
        }
    }

    private void sendClrNotifications(short[] sArray) throws DSIFatalException, DSINonFatalException {
        try {
            DSIStream dSIStream = this.getStreamSend();
            dSIStream.init(this.getComponentType(), this.getInstanceNumber(), (short)3, (short)-28671, this.generateHandle());
            if (null != sArray) {
                dSIStream.addElement(sArray.length);
                for (int i = 0; i < sArray.length; ++i) {
                    dSIStream.addElement(sArray[i]);
                }
            } else {
                dSIStream.addElement(0);
            }
            this.sendStream(dSIStream, this.getChannelNumber());
        }
        catch (NullPointerException nullPointerException) {
            throw new DSIFatalException("failed sending notifications - sending stream object is null!");
        }
    }

    public final DSIChannel getChannel(int n) {
        try {
            return this.manager.getChannel(n);
        }
        catch (NullPointerException nullPointerException) {
            return null;
        }
    }

    public final short getComponentType() {
        return this.componentType;
    }

    public final int getInstanceNumber() {
        return this.instanceNumber;
    }

    public final String getName() {
        return this.getClass().getName();
    }

    public final String getShortName() {
        String string = this.getName();
        if (0 <= string.indexOf(".")) {
            string = string.substring(string.lastIndexOf(".") + 1);
        }
        if (string.endsWith("Impl")) {
            string = string.substring(0, string.length() - 4);
        }
        return string;
    }

    public abstract String getServiceAdapterVersion();

    protected int getLogLevel() {
        if (this.loglevel == -1) {
            this.loglevel = DSIProperties.getLogLevel();
        }
        return this.loglevel;
    }
}

