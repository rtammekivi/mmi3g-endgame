// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.dabtuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.dabtuner.AudioStatus;
import org.dsi.ifc.dabtuner.RadioText;
import org.dsi.ifc.dabtuner.DataServiceInfo;
import org.dsi.ifc.dabtuner.FrequencyInfo;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.DSIDABTunerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.dabtuner.AudioStatusImpl;
import com.harmanbecker.dsi.dabtuner.ComponentInfoImpl;
import com.harmanbecker.dsi.dabtuner.DataServiceInfoImpl;
import com.harmanbecker.dsi.dabtuner.EnsembleInfoImpl;
import com.harmanbecker.dsi.dabtuner.FrequencyInfoImpl;
import com.harmanbecker.dsi.dabtuner.RadioTextImpl;
import com.harmanbecker.dsi.dabtuner.ServiceInfoImpl;

public class DSIDABTunerListenerImpl extends DSIListenerImpl
{
    public DSIDABTunerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)43, 0);
    }
    
    public DSIDABTunerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)43, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateSelectedEnsemble(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedEnsemble(...)");
        }
        final EnsembleInfoImpl ensembleInfoImpl = new EnsembleInfoImpl();
        ensembleInfoImpl.decodePayload(dsiStream);
        final EnsembleInfoImpl ensembleInfoImpl2 = ensembleInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateSelectedEnsemble(ensembleInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedEnsemble' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedEnsemble' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedEnsemble' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedEnsemble!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateSelectedService(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedService(...)");
        }
        final ServiceInfoImpl serviceInfoImpl = new ServiceInfoImpl();
        serviceInfoImpl.decodePayload(dsiStream);
        final ServiceInfoImpl serviceInfoImpl2 = serviceInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateSelectedService(serviceInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedService!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateSelectedComponent(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedComponent(...)");
        }
        final ComponentInfoImpl componentInfoImpl = new ComponentInfoImpl();
        componentInfoImpl.decodePayload(dsiStream);
        final ComponentInfoImpl componentInfoImpl2 = componentInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateSelectedComponent(componentInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedComponent' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedComponent' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedComponent' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedComponent!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateSelectedFrequency(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedFrequency(...)");
        }
        final FrequencyInfoImpl frequencyInfoImpl = new FrequencyInfoImpl();
        frequencyInfoImpl.decodePayload(dsiStream);
        final FrequencyInfoImpl frequencyInfoImpl2 = frequencyInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateSelectedFrequency(frequencyInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedFrequency' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedFrequency' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedFrequency' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedFrequency!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateEnsembleList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEnsembleList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final EnsembleInfoImpl[] array = new EnsembleInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new EnsembleInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final EnsembleInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateEnsembleList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEnsembleList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEnsembleList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEnsembleList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEnsembleList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateServiceList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ServiceInfoImpl[] array = new ServiceInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ServiceInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ServiceInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateServiceList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateComponentList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateComponentList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ComponentInfoImpl[] array = new ComponentInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ComponentInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ComponentInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateComponentList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateComponentList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateComponentList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateComponentList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateComponentList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateDataServiceList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDataServiceList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final DataServiceInfoImpl[] array = new DataServiceInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new DataServiceInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final DataServiceInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateDataServiceList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDataServiceList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDataServiceList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDataServiceList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDataServiceList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateFrequencyList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFrequencyList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final FrequencyInfoImpl[] array = new FrequencyInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new FrequencyInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final FrequencyInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateFrequencyList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateFrequencyList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateFrequencyList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFrequencyList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateFrequencyList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateRadioText(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRadioText(...)");
        }
        final RadioTextImpl radioTextImpl = new RadioTextImpl();
        radioTextImpl.decodePayload(dsiStream);
        final RadioTextImpl radioTextImpl2 = radioTextImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateRadioText(radioTextImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRadioText' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRadioText' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRadioText' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRadioText!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateSyncStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSyncStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateSyncStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSyncStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSyncStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSyncStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSyncStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateQuality(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateQuality(...)");
        }
        short elementShort_;
        short elementShort = elementShort_ = dsiStream.getElementShort();
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateQuality(elementShort, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateQuality' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateQuality' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateQuality' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateQuality!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateDRCSwitchStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDRCSwitchStatus(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateDRCSwitchStatus(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDRCSwitchStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDRCSwitchStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDRCSwitchStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDRCSwitchStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateLinkingSwitchStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLinkingSwitchStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateLinkingSwitchStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLinkingSwitchStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLinkingSwitchStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLinkingSwitchStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLinkingSwitchStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateFrequencyTableSwitchStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFrequencyTableSwitchStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateFrequencyTableSwitchStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateFrequencyTableSwitchStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateFrequencyTableSwitchStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFrequencyTableSwitchStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateFrequencyTableSwitchStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateAnnouncementFilterSwitchStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAnnouncementFilterSwitchStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateAnnouncementFilterSwitchStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAnnouncementFilterSwitchStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAnnouncementFilterSwitchStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAnnouncementFilterSwitchStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAnnouncementFilterSwitchStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateAnnouncementStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAnnouncementStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateAnnouncementStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAnnouncementStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAnnouncementStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAnnouncementStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAnnouncementStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateLinkingStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLinkingStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateLinkingStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLinkingStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLinkingStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLinkingStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLinkingStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateLinkingUsageStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLinkingUsageStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateLinkingUsageStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLinkingUsageStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLinkingUsageStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLinkingUsageStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLinkingUsageStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateAudioStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAudioStatus(...)");
        }
        final AudioStatusImpl audioStatusImpl = new AudioStatusImpl();
        audioStatusImpl.decodePayload(dsiStream);
        final AudioStatusImpl audioStatusImpl2 = audioStatusImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateAudioStatus(audioStatusImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAudioStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAudioStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAudioStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAudioStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateDetectedDevice(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDetectedDevice(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateDetectedDevice(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDetectedDevice' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDetectedDevice' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDetectedDevice' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDetectedDevice!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void updateQualityInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateQualityInfo(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsidabTunerListener = (DSIDABTunerListener)iterator.next();
            try {
                if (null != dsidabTunerListener && this.isSetNotification(dsidabTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.updateQualityInfo(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateQualityInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateQualityInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateQualityInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateQualityInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIDABTunerListener dsidabTunerListener2 = dsidabTunerListener;
                if (null != dsidabTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void selectServiceStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectServiceStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsidabTunerListener = (DSIDABTunerListener)super.listeners.get(i);
                if (null != dsidabTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.selectServiceStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectServiceStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectServiceStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectServiceStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectServiceStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void seekServiceStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling seekServiceStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsidabTunerListener = (DSIDABTunerListener)super.listeners.get(i);
                if (null != dsidabTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.seekServiceStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'seekServiceStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'seekServiceStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'seekServiceStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of seekServiceStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void tuneEnsembleStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tuneEnsembleStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsidabTunerListener = (DSIDABTunerListener)super.listeners.get(i);
                if (null != dsidabTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.tuneEnsembleStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tuneEnsembleStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tuneEnsembleStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tuneEnsembleStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tuneEnsembleStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
    
    public void selectDataServiceStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectDataServiceStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIDABTunerListener dsidabTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsidabTunerListener = (DSIDABTunerListener)super.listeners.get(i);
                if (null != dsidabTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsidabTunerListener.selectDataServiceStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectDataServiceStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectDataServiceStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectDataServiceStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectDataServiceStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIDABTunerListener!", 0);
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
                    this.updateSelectedEnsemble(dsiStream);
                    break;
                }
                case 2: {
                    this.updateSelectedService(dsiStream);
                    break;
                }
                case 3: {
                    this.updateSelectedComponent(dsiStream);
                    break;
                }
                case 4: {
                    this.updateSelectedFrequency(dsiStream);
                    break;
                }
                case 5: {
                    this.updateEnsembleList(dsiStream);
                    break;
                }
                case 6: {
                    this.updateServiceList(dsiStream);
                    break;
                }
                case 7: {
                    this.updateComponentList(dsiStream);
                    break;
                }
                case 8: {
                    this.updateDataServiceList(dsiStream);
                    break;
                }
                case 9: {
                    this.updateFrequencyList(dsiStream);
                    break;
                }
                case 10: {
                    this.updateRadioText(dsiStream);
                    break;
                }
                case 11: {
                    this.updateSyncStatus(dsiStream);
                    break;
                }
                case 12: {
                    this.updateQuality(dsiStream);
                    break;
                }
                case 13: {
                    this.updateDRCSwitchStatus(dsiStream);
                    break;
                }
                case 14: {
                    this.updateLinkingSwitchStatus(dsiStream);
                    break;
                }
                case 15: {
                    this.updateFrequencyTableSwitchStatus(dsiStream);
                    break;
                }
                case 16: {
                    this.updateAnnouncementFilterSwitchStatus(dsiStream);
                    break;
                }
                case 17: {
                    this.updateAnnouncementStatus(dsiStream);
                    break;
                }
                case 18: {
                    this.updateLinkingStatus(dsiStream);
                    break;
                }
                case 19: {
                    this.updateLinkingUsageStatus(dsiStream);
                    break;
                }
                case 20: {
                    this.updateAudioStatus(dsiStream);
                    break;
                }
                case 21: {
                    this.updateDetectedDevice(dsiStream);
                    break;
                }
                case 22: {
                    this.updateQualityInfo(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIDABTuner listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.selectServiceStatus(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.seekServiceStatus(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.tuneEnsembleStatus(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.selectDataServiceStatus(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIDABTuner listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
