/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.iconrenderer;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.iconrenderer.TextRenderingInfoImpl;
import java.io.IOException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.iconrenderer.DSIIconrendererListener;

public class DSIIconrendererListenerImpl
extends DSIListenerImpl {
    public DSIIconrendererListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)57, 0);
    }

    public DSIIconrendererListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)57, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void resourceIdForTMCEventIcon(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling resourceIdForTMCEventIcon(...)");
        }
        int n = dSIStream.getElementInt();
        DSIIconrendererListener dSIIconrendererListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIIconrendererListener = (DSIIconrendererListener)this.listeners.get(i);
                if (null != dSIIconrendererListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIIconrendererListener.resourceIdForTMCEventIcon(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'resourceIdForTMCEventIcon' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'resourceIdForTMCEventIcon' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'resourceIdForTMCEventIcon' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of resourceIdForTMCEventIcon!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIIconrendererListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void resourceIdForPOIIcon(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling resourceIdForPOIIcon(...)");
        }
        int n = dSIStream.getElementInt();
        DSIIconrendererListener dSIIconrendererListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIIconrendererListener = (DSIIconrendererListener)this.listeners.get(i);
                if (null != dSIIconrendererListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIIconrendererListener.resourceIdForPOIIcon(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'resourceIdForPOIIcon' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'resourceIdForPOIIcon' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'resourceIdForPOIIcon' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of resourceIdForPOIIcon!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIIconrendererListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void renderingInformationForRoadIcon(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling renderingInformationForRoadIcon(...)");
        }
        int n = dSIStream.getElementInt();
        TextRenderingInfoImpl textRenderingInfoImpl = new TextRenderingInfoImpl();
        textRenderingInfoImpl.decodePayload(dSIStream);
        DSIIconrendererListener dSIIconrendererListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIIconrendererListener = (DSIIconrendererListener)this.listeners.get(i);
                if (null != dSIIconrendererListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIIconrendererListener.renderingInformationForRoadIcon(n, textRenderingInfoImpl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'renderingInformationForRoadIcon' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'renderingInformationForRoadIcon' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'renderingInformationForRoadIcon' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of renderingInformationForRoadIcon!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIIconrendererListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void processNotification(DSIStream dSIStream) throws IOException {
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.resourceIdForTMCEventIcon(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.resourceIdForPOIIcon(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.renderingInformationForRoadIcon(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIIconrenderer listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

