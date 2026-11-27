// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.swdlprogress;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.swdlprogress.GeneralProgress;
import org.dsi.ifc.swdlprogress.DSISwdlProgressListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.swdlprogress.DeviceOverviewProgressImpl;
import com.harmanbecker.dsi.swdlprogress.GeneralProgressImpl;

public class DSISwdlProgressListenerImpl extends DSIListenerImpl
{
    public DSISwdlProgressListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)48, 0);
    }
    
    public DSISwdlProgressListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)48, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateGeneralProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateGeneralProgress(...)");
        }
        final GeneralProgressImpl generalProgressImpl = new GeneralProgressImpl();
        generalProgressImpl.decodePayload(dsiStream);
        final GeneralProgressImpl generalProgressImpl2 = generalProgressImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlProgressListener = (DSISwdlProgressListener)iterator.next();
            try {
                if (null != dsiSwdlProgressListener && this.isSetNotification(dsiSwdlProgressListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.updateGeneralProgress(generalProgressImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateGeneralProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateGeneralProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateGeneralProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateGeneralProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlProgressListener dsiSwdlProgressListener2 = dsiSwdlProgressListener;
                if (null != dsiSwdlProgressListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void updateDevicesOverviewProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDevicesOverviewProgress(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final DeviceOverviewProgressImpl[] array = new DeviceOverviewProgressImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new DeviceOverviewProgressImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final DeviceOverviewProgressImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlProgressListener = (DSISwdlProgressListener)iterator.next();
            try {
                if (null != dsiSwdlProgressListener && this.isSetNotification(dsiSwdlProgressListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.updateDevicesOverviewProgress(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDevicesOverviewProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDevicesOverviewProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDevicesOverviewProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDevicesOverviewProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlProgressListener dsiSwdlProgressListener2 = dsiSwdlProgressListener;
                if (null != dsiSwdlProgressListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void updateTriggerPanel(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTriggerPanel(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlProgressListener = (DSISwdlProgressListener)iterator.next();
            try {
                if (null != dsiSwdlProgressListener && this.isSetNotification(dsiSwdlProgressListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.updateTriggerPanel(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTriggerPanel' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTriggerPanel' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTriggerPanel' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTriggerPanel!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlProgressListener dsiSwdlProgressListener2 = dsiSwdlProgressListener;
                if (null != dsiSwdlProgressListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void updateLostDevices(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLostDevices(...)");
        }
        String[] elementStringArray_;
        String[] elementStringArray = elementStringArray_ = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlProgressListener = (DSISwdlProgressListener)iterator.next();
            try {
                if (null != dsiSwdlProgressListener && this.isSetNotification(dsiSwdlProgressListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.updateLostDevices(elementStringArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLostDevices' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLostDevices' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLostDevices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLostDevices!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlProgressListener dsiSwdlProgressListener2 = dsiSwdlProgressListener;
                if (null != dsiSwdlProgressListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void updateOverviewStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateOverviewStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlProgressListener = (DSISwdlProgressListener)iterator.next();
            try {
                if (null != dsiSwdlProgressListener && this.isSetNotification(dsiSwdlProgressListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.updateOverviewStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateOverviewStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateOverviewStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateOverviewStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateOverviewStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlProgressListener dsiSwdlProgressListener2 = dsiSwdlProgressListener;
                if (null != dsiSwdlProgressListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void updateActiveDevices(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveDevices(...)");
        }
        String[] elementStringArray_;
        String[] elementStringArray = elementStringArray_ = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiSwdlProgressListener = (DSISwdlProgressListener)iterator.next();
            try {
                if (null != dsiSwdlProgressListener && this.isSetNotification(dsiSwdlProgressListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.updateActiveDevices(elementStringArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveDevices' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveDevices' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveDevices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveDevices!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISwdlProgressListener dsiSwdlProgressListener2 = dsiSwdlProgressListener;
                if (null != dsiSwdlProgressListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void getStaticProgressDetails(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getStaticProgressDetails(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final short elementShort = dsiStream.getElementShort();
        final String elementString = dsiStream.getElementString();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlProgressListener = (DSISwdlProgressListener)super.listeners.get(i);
                if (null != dsiSwdlProgressListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.getStaticProgressDetails(elementInt, elementInt2, elementShort, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getStaticProgressDetails' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getStaticProgressDetails' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getStaticProgressDetails' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getStaticProgressDetails!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void getDynamicProgressDetails(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getDynamicProgressDetails(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final byte elementByte = dsiStream.getElementByte();
        final String elementString = dsiStream.getElementString();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlProgressListener = (DSISwdlProgressListener)super.listeners.get(i);
                if (null != dsiSwdlProgressListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.getDynamicProgressDetails(elementInt, elementByte, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getDynamicProgressDetails' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getDynamicProgressDetails' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getDynamicProgressDetails' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getDynamicProgressDetails!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void indicatePopUp(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling indicatePopUp(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        final byte elementByte = dsiStream.getElementByte();
        final int elementInt2 = dsiStream.getElementInt();
        final int elementInt3 = dsiStream.getElementInt();
        final String elementString2 = dsiStream.getElementString();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlProgressListener = (DSISwdlProgressListener)super.listeners.get(i);
                if (null != dsiSwdlProgressListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.indicatePopUp(elementInt, elementString, elementByte, elementInt2, elementInt3, elementString2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'indicatePopUp' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'indicatePopUp' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'indicatePopUp' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of indicatePopUp!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
    
    public void indicateDismissPopUp(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling indicateDismissPopUp(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        DSISwdlProgressListener dsiSwdlProgressListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiSwdlProgressListener = (DSISwdlProgressListener)super.listeners.get(i);
                if (null != dsiSwdlProgressListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiSwdlProgressListener.indicateDismissPopUp(elementInt, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'indicateDismissPopUp' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'indicateDismissPopUp' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'indicateDismissPopUp' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of indicateDismissPopUp!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlProgressListener!", 0);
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
                    this.updateGeneralProgress(dsiStream);
                    break;
                }
                case 2: {
                    this.updateDevicesOverviewProgress(dsiStream);
                    break;
                }
                case 3: {
                    this.updateTriggerPanel(dsiStream);
                    break;
                }
                case 4: {
                    this.updateLostDevices(dsiStream);
                    break;
                }
                case 5: {
                    this.updateOverviewStatus(dsiStream);
                    break;
                }
                case 6: {
                    this.updateActiveDevices(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISwdlProgress listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.getStaticProgressDetails(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.getDynamicProgressDetails(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.indicatePopUp(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.indicateDismissPopUp(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISwdlProgress listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
