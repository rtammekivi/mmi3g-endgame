// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.swdlselection;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.swdlselection.ConfigInfo;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.swdlselection.LameClient;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.swdlselection.ConfigInfoImpl;
import com.harmanbecker.dsi.swdlselection.LameClientImpl;

public class DSISwdlSelectionListenerImpl extends DSIListenerImpl
{
    public DSISwdlSelectionListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)49, 0);
    }
    
    public DSISwdlSelectionListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)49, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateLameClients(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLameClients(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final LameClientImpl[] array = new LameClientImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new LameClientImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final LameClientImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateLameClients(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLameClients' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLameClients' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLameClients' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLameClients!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSoftwareEnabling(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoftwareEnabling(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateSoftwareEnabling(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSoftwareEnabling' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSoftwareEnabling' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoftwareEnabling' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSoftwareEnabling!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateIllegalFSCs(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateIllegalFSCs(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateIllegalFSCs(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateIllegalFSCs' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateIllegalFSCs' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateIllegalFSCs' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateIllegalFSCs!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateAreFSCsSigned(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAreFSCsSigned(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateAreFSCsSigned(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAreFSCsSigned' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAreFSCsSigned' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAreFSCsSigned' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAreFSCsSigned!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateLimitedLifetime(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLimitedLifetime(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateLimitedLifetime(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLimitedLifetime' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLimitedLifetime' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLimitedLifetime' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLimitedLifetime!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEngineering(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEngineering(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateEngineering(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEngineering' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEngineering' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEngineering' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEngineering!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateUserSwdl(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateUserSwdl(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateUserSwdl(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateUserSwdl' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateUserSwdl' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateUserSwdl' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateUserSwdl!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRingNotOK(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRingNotOK(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateRingNotOK(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRingNotOK' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRingNotOK' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRingNotOK' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRingNotOK!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEndDownload(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEndDownload(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateEndDownload(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEndDownload' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEndDownload' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEndDownload' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEndDownload!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateConfigCheck(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateConfigCheck(...)");
        }
        final ConfigInfoImpl configInfoImpl = new ConfigInfoImpl();
        configInfoImpl.decodePayload(dsiStream);
        final ConfigInfoImpl configInfoImpl2 = configInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateConfigCheck(configInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateConfigCheck' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateConfigCheck' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateConfigCheck' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateConfigCheck!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateConfigPrepare(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateConfigPrepare(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateConfigPrepare(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateConfigPrepare' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateConfigPrepare' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateConfigPrepare' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateConfigPrepare!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateConfigFinalize(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateConfigFinalize(...)");
        }
        final ConfigInfoImpl configInfoImpl = new ConfigInfoImpl();
        configInfoImpl.decodePayload(dsiStream);
        final ConfigInfoImpl configInfoImpl2 = configInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateConfigFinalize(configInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateConfigFinalize' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateConfigFinalize' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateConfigFinalize' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateConfigFinalize!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateInsertedSDCards(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateInsertedSDCards(...)");
        }
        byte elementByte_;
        byte elementByte = elementByte_ = dsiStream.getElementByte();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlSelectionListener = (DSISwdlSelectionListener)iterator.next();
            try {
                if (null != dsiSwdlSelectionListener && this.isSetNotification(dsiSwdlSelectionListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.updateInsertedSDCards(elementByte, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateInsertedSDCards' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateInsertedSDCards' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateInsertedSDCards' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateInsertedSDCards!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlSelectionListener dsiSwdlSelectionListener2 = dsiSwdlSelectionListener;
                if (null != dsiSwdlSelectionListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void getMedia(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getMedia(...)");
        }
        final int[] elementIntArray = dsiStream.getElementIntArray();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.getMedia(elementIntArray);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getMedia' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getMedia' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getMedia' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getMedia!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void storeNfsIpAddress(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling storeNfsIpAddress(...)");
        }
        final String elementString = dsiStream.getElementString();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.storeNfsIpAddress(elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'storeNfsIpAddress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'storeNfsIpAddress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'storeNfsIpAddress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of storeNfsIpAddress!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void setMedium(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setMedium(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        final String[] elementStringArray = dsiStream.getElementStringArray();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.setMedium(elementInt, elementString, elementStringArray);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setMedium' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setMedium' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setMedium' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setMedium!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void setRelease(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setRelease(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.setRelease(elementInt, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setRelease' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setRelease' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setRelease' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setRelease!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void getUserDefinedAllowed(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getUserDefinedAllowed(...)");
        }
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.getUserDefinedAllowed(elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getUserDefinedAllowed' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getUserDefinedAllowed' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getUserDefinedAllowed' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getUserDefinedAllowed!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void setTargetLanguage(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setTargetLanguage(...)");
        }
        final short elementShort = dsiStream.getElementShort();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.setTargetLanguage(elementShort);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setTargetLanguage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setTargetLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setTargetLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setTargetLanguage!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void getIncompatibleDevices(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getIncompatibleDevices(...)");
        }
        final String[] elementStringArray = dsiStream.getElementStringArray();
        final String[] elementStringArray2 = dsiStream.getElementStringArray();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.getIncompatibleDevices(elementStringArray, elementStringArray2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getIncompatibleDevices' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getIncompatibleDevices' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getIncompatibleDevices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getIncompatibleDevices!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void checkConsistency(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling checkConsistency(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.checkConsistency(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'checkConsistency' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'checkConsistency' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'checkConsistency' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of checkConsistency!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void startVersionUpload(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling startVersionUpload(...)");
        }
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.startVersionUpload(elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'startVersionUpload' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'startVersionUpload' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'startVersionUpload' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of startVersionUpload!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void encryptFile(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling encryptFile(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.encryptFile(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'encryptFile' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'encryptFile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'encryptFile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of encryptFile!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void checkSignature(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling checkSignature(...)");
        }
        final boolean elementBoolean = dsiStream.getElementBoolean();
        final String elementString = dsiStream.getElementString();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.checkSignature(elementBoolean, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'checkSignature' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'checkSignature' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'checkSignature' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of checkSignature!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void getPublicKey(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getPublicKey(...)");
        }
        final short[] elementShortArray = dsiStream.getElementShortArray();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.getPublicKey(elementShortArray, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getPublicKey' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getPublicKey' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getPublicKey' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getPublicKey!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void checkSingleFsc(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling checkSingleFsc(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.checkSingleFsc(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'checkSingleFsc' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'checkSingleFsc' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'checkSingleFsc' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of checkSingleFsc!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void decryptFile(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling decryptFile(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.decryptFile(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'decryptFile' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'decryptFile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'decryptFile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of decryptFile!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void checkConsistencyEx(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling checkConsistencyEx(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        final String elementString = dsiStream.getElementString();
        final int elementInt2 = dsiStream.getElementInt();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.checkConsistencyEx(elementInt, elementBoolean, elementString, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'checkConsistencyEx' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'checkConsistencyEx' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'checkConsistencyEx' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of checkConsistencyEx!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void abortSetMedium(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling abortSetMedium(...)");
        }
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.abortSetMedium();
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'abortSetMedium' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'abortSetMedium' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'abortSetMedium' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of abortSetMedium!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void abortSetRelease(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling abortSetRelease(...)");
        }
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.abortSetRelease();
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'abortSetRelease' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'abortSetRelease' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'abortSetRelease' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of abortSetRelease!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void getFinalizeTargets(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getFinalizeTargets(...)");
        }
        final int[] elementIntArray = dsiStream.getElementIntArray();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.getFinalizeTargets(elementIntArray);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getFinalizeTargets' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getFinalizeTargets' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getFinalizeTargets' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getFinalizeTargets!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void setFinalizeTarget(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setFinalizeTarget(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        final long elementLong3 = dsiStream.getElementLong();
        DSISwdlSelectionListener dsiSwdlSelectionListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlSelectionListener = (DSISwdlSelectionListener)super.listeners.get(i);
                if (null != dsiSwdlSelectionListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlSelectionListener.setFinalizeTarget(elementInt, elementLong, elementLong2, elementLong3);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setFinalizeTarget' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setFinalizeTarget' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setFinalizeTarget' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setFinalizeTarget!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlSelectionListener!", 0);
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
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void processNotification(final DSIStream dsiStream) throws IOException {
        if (null != dsiStream) {
            switch (dsiStream.getSubType()) {
                case 1: {
                    this.updateLameClients(dsiStream);
                    break;
                }
                case 2: {
                    this.updateSoftwareEnabling(dsiStream);
                    break;
                }
                case 3: {
                    this.updateIllegalFSCs(dsiStream);
                    break;
                }
                case 4: {
                    this.updateAreFSCsSigned(dsiStream);
                    break;
                }
                case 5: {
                    this.updateLimitedLifetime(dsiStream);
                    break;
                }
                case 6: {
                    this.updateEngineering(dsiStream);
                    break;
                }
                case 7: {
                    this.updateUserSwdl(dsiStream);
                    break;
                }
                case 8: {
                    this.updateRingNotOK(dsiStream);
                    break;
                }
                case 9: {
                    this.updateEndDownload(dsiStream);
                    break;
                }
                case 10: {
                    this.updateConfigCheck(dsiStream);
                    break;
                }
                case 11: {
                    this.updateConfigPrepare(dsiStream);
                    break;
                }
                case 12: {
                    this.updateConfigFinalize(dsiStream);
                    break;
                }
                case 13: {
                    this.updateInsertedSDCards(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISwdlSelection listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream dsiStream) {
        if (null != dsiStream) {
            try {
                switch (dsiStream.getSubType()) {
                    case 2000: {
                        this.getMedia(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.storeNfsIpAddress(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.setMedium(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.setRelease(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.getUserDefinedAllowed(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.setTargetLanguage(dsiStream);
                        break;
                    }
                    case 2006: {
                        this.getIncompatibleDevices(dsiStream);
                        break;
                    }
                    case 2007: {
                        this.checkConsistency(dsiStream);
                        break;
                    }
                    case 2008: {
                        this.startVersionUpload(dsiStream);
                        break;
                    }
                    case 2009: {
                        this.encryptFile(dsiStream);
                        break;
                    }
                    case 2010: {
                        this.checkSignature(dsiStream);
                        break;
                    }
                    case 2011: {
                        this.getPublicKey(dsiStream);
                        break;
                    }
                    case 2012: {
                        this.checkSingleFsc(dsiStream);
                        break;
                    }
                    case 2013: {
                        this.decryptFile(dsiStream);
                        break;
                    }
                    case 2014: {
                        this.checkConsistencyEx(dsiStream);
                        break;
                    }
                    case 2015: {
                        this.abortSetMedium(dsiStream);
                        break;
                    }
                    case 2016: {
                        this.abortSetRelease(dsiStream);
                        break;
                    }
                    case 2017: {
                        this.getFinalizeTargets(dsiStream);
                        break;
                    }
                    case 2018: {
                        this.setFinalizeTarget(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISwdlSelection listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
                        break;
                    }
                }
            }
            catch (final DSINonFatalException ex) {
                this.ERR(8011, ex.getMessage());
            }
            catch (final DSIFatalException ex2) {
                this.ERR(8012, ex2.getMessage());
            }
            catch (final IOException ex3) {
                this.ERR(8013, ex3.getMessage());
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
