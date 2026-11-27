// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.addressbook;

import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.addressbook.ADBEntry;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.addressbook.ADBDataSetImpl;
import com.harmanbecker.dsi.addressbook.ADBEntryImpl;
import com.harmanbecker.dsi.addressbook.ADBResolvedNumberImpl;

public class DSIAddressbookListenerImpl extends DSIListenerImpl
{
    public DSIAddressbookListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)23, 0);
    }
    
    public DSIAddressbookListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)23, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateNewEntryAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNewEntryAvailable(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiAddressbookListener = (DSIAddressbookListener)iterator.next();
            try {
                if (null != dsiAddressbookListener && this.isSetNotification(dsiAddressbookListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.updateNewEntryAvailable(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNewEntryAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNewEntryAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNewEntryAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNewEntryAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAddressbookListener dsiAddressbookListener2 = dsiAddressbookListener;
                if (null != dsiAddressbookListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener2.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void updateViewSize(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewSize(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiAddressbookListener = (DSIAddressbookListener)iterator.next();
            try {
                if (null != dsiAddressbookListener && this.isSetNotification(dsiAddressbookListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.updateViewSize(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewSize' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewSize' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewSize' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewSize!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAddressbookListener dsiAddressbookListener2 = dsiAddressbookListener;
                if (null != dsiAddressbookListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener2.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void updateViewSize2nd(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewSize2nd(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiAddressbookListener = (DSIAddressbookListener)iterator.next();
            try {
                if (null != dsiAddressbookListener && this.isSetNotification(dsiAddressbookListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.updateViewSize2nd(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewSize2nd' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewSize2nd' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewSize2nd' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewSize2nd!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAddressbookListener dsiAddressbookListener2 = dsiAddressbookListener;
                if (null != dsiAddressbookListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener2.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void updateNewTopDestinationEntryAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNewTopDestinationEntryAvailable(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiAddressbookListener = (DSIAddressbookListener)iterator.next();
            try {
                if (null != dsiAddressbookListener && this.isSetNotification(dsiAddressbookListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.updateNewTopDestinationEntryAvailable(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNewTopDestinationEntryAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNewTopDestinationEntryAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNewTopDestinationEntryAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNewTopDestinationEntryAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAddressbookListener dsiAddressbookListener2 = dsiAddressbookListener;
                if (null != dsiAddressbookListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener2.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void updateAdbState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAdbState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiAddressbookListener = (DSIAddressbookListener)iterator.next();
            try {
                if (null != dsiAddressbookListener && this.isSetNotification(dsiAddressbookListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.updateAdbState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAdbState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAdbState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAdbState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAdbState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAddressbookListener dsiAddressbookListener2 = dsiAddressbookListener;
                if (null != dsiAddressbookListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener2.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void insertEntryResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling insertEntryResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ADBEntryImpl adbEntryImpl = new ADBEntryImpl();
        adbEntryImpl.decodePayload(dsiStream);
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.insertEntryResult(elementInt, adbEntryImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'insertEntryResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'insertEntryResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'insertEntryResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of insertEntryResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void getEntryResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getEntryResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ADBEntryImpl adbEntryImpl = new ADBEntryImpl();
        adbEntryImpl.decodePayload(dsiStream);
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.getEntryResult(elementInt, adbEntryImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getEntryResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getEntryResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getEntryResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getEntryResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void updateEntryResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEntryResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ADBEntryImpl adbEntryImpl = new ADBEntryImpl();
        adbEntryImpl.decodePayload(dsiStream);
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.updateEntryResult(elementInt, adbEntryImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEntryResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEntryResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEntryResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEntryResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void deleteEntryResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteEntryResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.deleteEntryResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteEntryResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteEntryResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteEntryResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteEntryResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void deleteAllResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteAllResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.deleteAllResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteAllResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteAllResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteAllResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteAllResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void viewResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling viewResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.viewResult(elementInt, array);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'viewResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'viewResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'viewResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of viewResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void invalidData(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling invalidData(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.invalidData(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'invalidData' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'invalidData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'invalidData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of invalidData!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void spellerResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling spellerResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final long elementLong = dsiStream.getElementLong();
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.spellerResult(elementInt, array, elementLong, elementString, elementString2, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'spellerResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'spellerResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'spellerResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of spellerResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void getAllVoiceTagsResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getAllVoiceTagsResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long[] elementLongArray = dsiStream.getElementLongArray();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.getAllVoiceTagsResult(elementInt, elementLongArray);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getAllVoiceTagsResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getAllVoiceTagsResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getAllVoiceTagsResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getAllVoiceTagsResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void deleteVoiceTagsResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteVoiceTagsResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.deleteVoiceTagsResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteVoiceTagsResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteVoiceTagsResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteVoiceTagsResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteVoiceTagsResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void lockTEFResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling lockTEFResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.lockTEFResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'lockTEFResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'lockTEFResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'lockTEFResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of lockTEFResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void getEntriesOfListResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getEntriesOfListResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.getEntriesOfListResult(elementInt, array);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getEntriesOfListResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getEntriesOfListResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getEntriesOfListResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getEntriesOfListResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void resolvePhoneNumbersResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling resolvePhoneNumbersResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ADBResolvedNumberImpl[] array = new ADBResolvedNumberImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ADBResolvedNumberImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final int elementInt2 = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.resolvePhoneNumbersResult(array, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'resolvePhoneNumbersResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'resolvePhoneNumbersResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'resolvePhoneNumbersResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of resolvePhoneNumbersResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void viewResult2nd(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling viewResult2nd(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.viewResult2nd(elementInt, array);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'viewResult2nd' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'viewResult2nd' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'viewResult2nd' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of viewResult2nd!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void spellerResult2nd(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling spellerResult2nd(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final long elementLong = dsiStream.getElementLong();
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.spellerResult2nd(elementInt, array, elementLong, elementString, elementString2, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'spellerResult2nd' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'spellerResult2nd' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'spellerResult2nd' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of spellerResult2nd!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void deleteCustomerDataResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteCustomerDataResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.deleteCustomerDataResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteCustomerDataResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteCustomerDataResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteCustomerDataResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteCustomerDataResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void resetToFactorySettingsResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling resetToFactorySettingsResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.resetToFactorySettingsResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'resetToFactorySettingsResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'resetToFactorySettingsResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'resetToFactorySettingsResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of resetToFactorySettingsResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void setSortOrderResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setSortOrderResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.setSortOrderResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setSortOrderResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setSortOrderResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setSortOrderResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setSortOrderResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void createBackupFileResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling createBackupFileResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.createBackupFileResult(elementString, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'createBackupFileResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'createBackupFileResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'createBackupFileResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of createBackupFileResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void importBackupFileResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling importBackupFileResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.importBackupFileResult(elementString, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'importBackupFileResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'importBackupFileResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'importBackupFileResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of importBackupFileResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void getListOfEntryIDsResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getListOfEntryIDsResult(...)");
        }
        final long[] elementLongArray = dsiStream.getElementLongArray();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.getListOfEntryIDsResult(elementLongArray);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getListOfEntryIDsResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getListOfEntryIDsResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getListOfEntryIDsResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getListOfEntryIDsResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void getEntireEntriesOfListResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getEntireEntriesOfListResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ADBEntryImpl[] array = new ADBEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ADBEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(j);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.getEntireEntriesOfListResult(array);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getEntireEntriesOfListResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getEntireEntriesOfListResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getEntireEntriesOfListResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getEntireEntriesOfListResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
    
    public void deleteAllOppResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteAllOppResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAddressbookListener dsiAddressbookListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiAddressbookListener = (DSIAddressbookListener)super.listeners.get(i);
                if (null != dsiAddressbookListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiAddressbookListener.deleteAllOppResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteAllOppResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteAllOppResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteAllOppResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteAllOppResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAddressbookListener!", 0);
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
                    this.updateNewEntryAvailable(dsiStream);
                    break;
                }
                case 2: {
                    this.updateViewSize(dsiStream);
                    break;
                }
                case 3: {
                    this.updateViewSize2nd(dsiStream);
                    break;
                }
                case 4: {
                    this.updateNewTopDestinationEntryAvailable(dsiStream);
                    break;
                }
                case 5: {
                    this.updateAdbState(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIAddressbook listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream sortOrderResult) {
        if (null != sortOrderResult) {
            try {
                switch (sortOrderResult.getSubType()) {
                    case 2000: {
                        this.insertEntryResult(sortOrderResult);
                        break;
                    }
                    case 2001: {
                        this.getEntryResult(sortOrderResult);
                        break;
                    }
                    case 2002: {
                        this.updateEntryResult(sortOrderResult);
                        break;
                    }
                    case 2003: {
                        this.deleteEntryResult(sortOrderResult);
                        break;
                    }
                    case 2004: {
                        this.deleteAllResult(sortOrderResult);
                        break;
                    }
                    case 2005: {
                        this.viewResult(sortOrderResult);
                        break;
                    }
                    case 2006: {
                        this.invalidData(sortOrderResult);
                        break;
                    }
                    case 2007: {
                        this.spellerResult(sortOrderResult);
                        break;
                    }
                    case 2008: {
                        this.getAllVoiceTagsResult(sortOrderResult);
                        break;
                    }
                    case 2009: {
                        this.deleteVoiceTagsResult(sortOrderResult);
                        break;
                    }
                    case 2010: {
                        this.lockTEFResult(sortOrderResult);
                        break;
                    }
                    case 2011: {
                        this.getEntriesOfListResult(sortOrderResult);
                        break;
                    }
                    case 2012: {
                        this.resolvePhoneNumbersResult(sortOrderResult);
                        break;
                    }
                    case 2013: {
                        this.viewResult2nd(sortOrderResult);
                        break;
                    }
                    case 2014: {
                        this.spellerResult2nd(sortOrderResult);
                        break;
                    }
                    case 2015: {
                        this.deleteCustomerDataResult(sortOrderResult);
                        break;
                    }
                    case 2016: {
                        this.resetToFactorySettingsResult(sortOrderResult);
                        break;
                    }
                    case 2017: {
                        this.setSortOrderResult(sortOrderResult);
                        break;
                    }
                    case 2018: {
                        this.createBackupFileResult(sortOrderResult);
                        break;
                    }
                    case 2019: {
                        this.importBackupFileResult(sortOrderResult);
                        break;
                    }
                    case 2020: {
                        this.getListOfEntryIDsResult(sortOrderResult);
                        break;
                    }
                    case 2021: {
                        this.getEntireEntriesOfListResult(sortOrderResult);
                        break;
                    }
                    case 2022: {
                        this.deleteAllOppResult(sortOrderResult);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIAddressbook listener error : unhandled response type " + String.valueOf(sortOrderResult.getSubType()));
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
