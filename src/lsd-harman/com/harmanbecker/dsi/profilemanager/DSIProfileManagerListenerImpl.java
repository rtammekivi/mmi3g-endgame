// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.profilemanager;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.profilemanager.ProfileInfo;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.profilemanager.DSIProfileManagerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.profilemanager.ProfileInfoImpl;

public class DSIProfileManagerListenerImpl extends DSIListenerImpl
{
    public DSIProfileManagerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)42, 0);
    }
    
    public DSIProfileManagerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)42, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateActiveProfile(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveProfile(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateActiveProfile(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveProfile' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveProfile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveProfile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveProfile!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateHomeProfile(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateHomeProfile(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateHomeProfile(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateHomeProfile' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateHomeProfile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateHomeProfile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateHomeProfile!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateProfileInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateProfileInfo(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ProfileInfoImpl[] array = new ProfileInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ProfileInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ProfileInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateProfileInfo(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateProfileInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateProfileInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateProfileInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateProfileInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateDownloadCount(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDownloadCount(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateDownloadCount(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDownloadCount' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDownloadCount' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDownloadCount' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDownloadCount!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateDeviceConnected(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDeviceConnected(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateDeviceConnected(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDeviceConnected' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDeviceConnected' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDeviceConnected' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDeviceConnected!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateDownloadActive(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDownloadActive(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateDownloadActive(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDownloadActive' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDownloadActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDownloadActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDownloadActive!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateMaxLocalEntries(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxLocalEntries(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateMaxLocalEntries(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMaxLocalEntries' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMaxLocalEntries' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxLocalEntries' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMaxLocalEntries!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateMaxPhoneEntries(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxPhoneEntries(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateMaxPhoneEntries(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMaxPhoneEntries' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMaxPhoneEntries' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxPhoneEntries' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMaxPhoneEntries!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateMaxTopDestEntries(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxTopDestEntries(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateMaxTopDestEntries(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMaxTopDestEntries' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMaxTopDestEntries' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxTopDestEntries' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMaxTopDestEntries!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void updateMaxPhoneCacheSize(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxPhoneCacheSize(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiProfileManagerListener = (DSIProfileManagerListener)iterator.next();
            try {
                if (null != dsiProfileManagerListener && this.isSetNotification(dsiProfileManagerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.updateMaxPhoneCacheSize(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMaxPhoneCacheSize' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMaxPhoneCacheSize' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxPhoneCacheSize' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMaxPhoneCacheSize!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIProfileManagerListener dsiProfileManagerListener2 = dsiProfileManagerListener;
                if (null != dsiProfileManagerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener2.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void newDeviceConnected(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling newDeviceConnected(...)");
        }
        final String elementString = dsiStream.getElementString();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.newDeviceConnected(elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'newDeviceConnected' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'newDeviceConnected' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'newDeviceConnected' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of newDeviceConnected!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void downloadToProfileResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling downloadToProfileResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.downloadToProfileResult(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'downloadToProfileResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'downloadToProfileResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'downloadToProfileResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of downloadToProfileResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void restartDownloadResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling restartDownloadResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.restartDownloadResult(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'restartDownloadResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'restartDownloadResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'restartDownloadResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of restartDownloadResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void downloadFinished(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling downloadFinished(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        final long elementLong3 = dsiStream.getElementLong();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.downloadFinished(elementInt, elementLong, elementLong2, elementLong3);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'downloadFinished' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'downloadFinished' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'downloadFinished' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of downloadFinished!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void deviceReconnect(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deviceReconnect(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.deviceReconnect(elementLong, elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deviceReconnect' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deviceReconnect' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deviceReconnect' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deviceReconnect!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void selectActiveProfileResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectActiveProfileResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.selectActiveProfileResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectActiveProfileResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectActiveProfileResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectActiveProfileResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectActiveProfileResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void setPINresult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setPINresult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.setPINresult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setPINresult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setPINresult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setPINresult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setPINresult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void savePINresult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling savePINresult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.savePINresult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'savePINresult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'savePINresult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'savePINresult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of savePINresult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void setProfileNameResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setProfileNameResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.setProfileNameResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setProfileNameResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setProfileNameResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setProfileNameResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setProfileNameResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void deleteProfilesResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteProfilesResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.deleteProfilesResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteProfilesResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteProfilesResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteProfilesResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteProfilesResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void moveHomeProfileResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling moveHomeProfileResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.moveHomeProfileResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'moveHomeProfileResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'moveHomeProfileResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'moveHomeProfileResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of moveHomeProfileResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
    
    public void entryMeterResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling entryMeterResult(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        final long elementLong3 = dsiStream.getElementLong();
        DSIProfileManagerListener dsiProfileManagerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiProfileManagerListener = (DSIProfileManagerListener)super.listeners.get(i);
                if (null != dsiProfileManagerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiProfileManagerListener.entryMeterResult(elementLong, elementLong2, elementLong3);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'entryMeterResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'entryMeterResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'entryMeterResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of entryMeterResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIProfileManagerListener!", 0);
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
                    this.updateActiveProfile(dsiStream);
                    break;
                }
                case 2: {
                    this.updateHomeProfile(dsiStream);
                    break;
                }
                case 3: {
                    this.updateProfileInfo(dsiStream);
                    break;
                }
                case 4: {
                    this.updateDownloadCount(dsiStream);
                    break;
                }
                case 5: {
                    this.updateDeviceConnected(dsiStream);
                    break;
                }
                case 6: {
                    this.updateDownloadActive(dsiStream);
                    break;
                }
                case 7: {
                    this.updateMaxLocalEntries(dsiStream);
                    break;
                }
                case 8: {
                    this.updateMaxPhoneEntries(dsiStream);
                    break;
                }
                case 9: {
                    this.updateMaxTopDestEntries(dsiStream);
                    break;
                }
                case 10: {
                    this.updateMaxPhoneCacheSize(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIProfileManager listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.newDeviceConnected(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.downloadToProfileResult(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.restartDownloadResult(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.downloadFinished(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.deviceReconnect(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.selectActiveProfileResult(dsiStream);
                        break;
                    }
                    case 2006: {
                        this.setPINresult(dsiStream);
                        break;
                    }
                    case 2007: {
                        this.savePINresult(dsiStream);
                        break;
                    }
                    case 2008: {
                        this.setProfileNameResult(dsiStream);
                        break;
                    }
                    case 2009: {
                        this.deleteProfilesResult(dsiStream);
                        break;
                    }
                    case 2010: {
                        this.moveHomeProfileResult(dsiStream);
                        break;
                    }
                    case 2011: {
                        this.entryMeterResult(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIProfileManager listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
