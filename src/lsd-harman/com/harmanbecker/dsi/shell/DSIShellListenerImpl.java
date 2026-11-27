/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.shell;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.shell.DSIShellListener;

public class DSIShellListenerImpl
extends DSIListenerImpl {
    public DSIShellListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)2000, 0);
    }

    public DSIShellListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)2000, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void componentState(final DSIStream dsiStream) throws DSINonFatalException, DSIFatalException, IOException {
        if (DSILog.checkLogLevelDebug(this.getLogLevel())) {
            this.DBG("calling componentState(...)");
        }
        final short elementShort = dsiStream.getElementShort();
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIShellListener dsiShellListener;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiShellListener = (DSIShellListener)super.listeners.get(i);
                if (null != dsiShellListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiShellListener.componentState(elementShort, elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'componentState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'componentState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'componentState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of componentState! (" + t.getMessage() + ")");
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIShellListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException! (" + t2.getMessage() + ")");
                    }
                }
            }
        }
    }

    public void processNotification(DSIStream dSIStream) {
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.componentState(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIShell listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
                        break;
                    }
                }
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.ERR(8011, dSINonFatalException.getMessage());
            }
            catch (DSIFatalException dSIFatalException) {
                this.ERR(8012, dSIFatalException.getMessage());
            }
            catch (IOException iOException) {
                this.ERR(8013, iOException.getMessage());
            }
        }
    }

    public boolean processStream(DSIStream dSIStream) throws IOException {
        if (this.componentType != dSIStream.getComponentType()) {
            return false;
        }
        if (this.instance != dSIStream.getInstanceNumber()) {
            return false;
        }
        return super.processStream(dSIStream);
    }
}

