/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.dab;

import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.FolderListModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.util.SimpleIntObjectMap;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.dab.AbstractDABListHandler;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.tghu.tuner.app.dab.GUIHandlerDAB;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;

public class DABStationListHandler
extends AbstractDABListHandler
implements IStationListHandler {
    private BufferedFolderListContentModel fullDABList = new BufferedFolderListContentModel(30);
    protected ComponentInfo blockedComponent = null;
    protected ServiceInfo blockedService = null;
    private DABTuner dabTuner;
    private SimpleIntObjectMap dummyFullEnsNames = new SimpleIntObjectMap();
    private SimpleIntObjectMap dummyFullServNames = new SimpleIntObjectMap();
    private SimpleIntObjectMap idMapping = new SimpleIntObjectMap();
    private ArrayList dummyObjects = new ArrayList();
    private ComponentInfo[] components;
    private EnsembleInfo[] ensembles;
    private ServiceInfo[] services;
    private ComponentInfo[] orgComponents;
    private EnsembleInfo[] orgEnsembles;
    private ServiceInfo[] orgServices;
    private boolean stationListBlocked = false;
    private boolean updateDuringBlock = false;
    private int ensCount = 1;
    private int nextRowId = 0;
    private int servCount = 1;
    private GUIHandlerDAB guiHandler;
    private LogChannel logDABList = Utilities.getLogChannel("App.Tuner.DAB.List");

    public DABStationListHandler(DABTuner dABTuner, GUIHandlerDAB gUIHandlerDAB) {
        this.dabTuner = dABTuner;
        this.guiHandler = gUIHandlerDAB;
        if (TunerConfiguration.isDABDoubleTuner()) {
            AbstractTuner.getModelPool().dabDoubleTunerChoice.setValue(TunerConfiguration.isDABDoubleTuner() ? 1 : 0);
        }
        AbstractTuner.getModelPool().dabStationBufferedFolderList.setContentModel(this.fullDABList);
        AbstractTuner.getModelPool().combiDABStationBufferedFolderList.setContentModel(this.fullDABList);
        this.fullDABList.setMaxColumns(13);
        this.fullDABList.setMaxRows(250);
        AbstractTuner.getModelPool().combiDABStationBufferedFolderList.setMaxColumns(13);
        AbstractTuner.getModelPool().combiDABStationBufferedFolderList.setMaxRows(250);
        AbstractTuner.getModelPool().dabStationBufferedFolderList.setFolderStates(AbstractTuner.getStorage().loadDABLM());
    }

    public void addItemToList(TunerObjectContainer tunerObjectContainer) {
        this.logDABList.log(1000000, "Setting internal sync state to MUTE_ENSEMBLE");
        this.dabTuner.setCurSyncState(2);
        switch (tunerObjectContainer.type) {
            case 0: {
                this.addServiceToList(tunerObjectContainer.getDABService());
                break;
            }
            case 1: {
                this.addComponentToList(tunerObjectContainer.getComponent());
                break;
            }
            default:
        }
    }

    public void blockList() {
        if (this.fullDABList.getLength() == 0) {
            return;
        }
        ((GUIHandlerDAB)this.dabTuner.getGUIHandler()).startDABListBlockTimer();
        if (this.stationListBlocked) {
            return;
        }
        this.logDABList.log(10000000, 65819);
        this.stationListBlocked = true;
        this.blockedComponent = null;
        this.blockedService = null;
    }

    private void sortEnsembles(EnsembleInfo[] ensembleInfoArray) {
        Arrays.sort(ensembleInfoArray, new EnsComp());
    }

    private void sortServices(ServiceInfo[] serviceInfoArray) {
        Arrays.sort(serviceInfoArray, new ServComp());
    }

    private void sortComponents(ComponentInfo[] componentInfoArray) {
        Arrays.sort(componentInfoArray, new CompComp());
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void buildFullList(boolean bl) {
        this.logDABList.log(1000000, 65820);
        if (this.stationListBlocked) {
            this.logDABList.log(1000000, 65821);
            return;
        }
        if (this.ensembles == null || this.services == null) {
            this.logDABList.log(1000000, 65822, (Object)this.ensembles, (Object)this.services);
            return;
        }
        synchronized (this.fullDABList) {
            SimpleIntObjectMap simpleIntObjectMap = new SimpleIntObjectMap();
            try {
                ListCell[] listCellArray;
                int n = 0;
                this.removeTmpItemsFromArrays();
                if (!this.containsListActiveEnsemble()) {
                    this.addActiveEnsembleToList();
                }
                if (!this.containsListActiveService()) {
                    this.addActiveServiceToList();
                }
                if (!this.containsListActiveComponent()) {
                    this.addActiveComponentToList();
                }
                this.sortEnsembles(this.ensembles);
                if (this.fullDABList.isTransactionRunning()) {
                    this.fullDABList.abortTransaction();
                }
                int n2 = -1;
                this.fullDABList.beginTransaction();
                this.fullDABList.clear();
                for (int i = 0; i < this.ensembles.length; ++i) {
                    if (this.ensembles[i] == null) {
                        continue;
                    }
                    TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(2, this.ensembles[i], n, 0);
                    int n3 = this.getRsForItem(tunerObjectContainer, true);
                    int n4 = this.getRsForItem(tunerObjectContainer, false);
                    int n5 = this.ensembles[i].EnsID;
                    ServiceInfo[] serviceInfoArray = this.getServicesByEnsemble(this.ensembles[i].EnsID, this.ensembles[i].EnsECC);
                    if (serviceInfoArray.length == 0) {
                        this.logDABList.log(10000000, 65823, (long)this.ensembles[i].EnsID);
                        for (int j = 0; j < this.services.length; ++j) {
                            this.logDABList.log(10000000, 65764, (Object)this.services[j]);
                        }
                        continue;
                    }
                    this.sortServices(serviceInfoArray);
                    ComponentInfo[] componentInfoArray;
                    listCellArray = new ListCell[13];
                    this.checkEnsembleNameConsistency(this.ensembles[i]);
                    int n6 = this.getRowIdByObjectContainer(tunerObjectContainer);
                    simpleIntObjectMap.add(n6, tunerObjectContainer);
                    listCellArray[6] = new TextListCell(this.ensembles[i].getFullName().trim());
                    listCellArray[12] = new TextListCell(this.ensembles[i].getShortName().trim());
                    listCellArray[7] = new IntegerListCell(-1, 10000000);
                    listCellArray[10] = new IntegerListCell(29);
                    listCellArray[11] = new IntegerListCell(30);
                    if (this.ensembles[i].EnsID == DABTuner.getActiveService().EnsID) {
                        listCellArray[8] = new IntegerListCell(this.dabTuner.getCurLinkState() == 2 ? 1 : 0, 2);
                    } else {
                        listCellArray[8] = new IntegerListCell(0);
                    }
                    listCellArray[5] = new IntegerListCell(2);
                    listCellArray[2] = new IntegerListCell(1);
                    listCellArray[9] = new ObjectListCell(tunerObjectContainer);
                    listCellArray[0] = new IntegerListCell(n6);
                    listCellArray[1] = new IntegerListCell(n5);
                    listCellArray[3] = new IntegerListCell(n3);
                    listCellArray[4] = new IntegerListCell(n4);
                    this.fullDABList.addRow(listCellArray);
                    ++n;
                    for (int j = 0; j < serviceInfoArray.length; ++j) {
                        if (serviceInfoArray[j] == null) {
                            continue;
                        }
                        tunerObjectContainer = new TunerObjectContainer(0, serviceInfoArray[j], n, 0);
                        int n7 = this.getRsForItem(tunerObjectContainer, false);
                        listCellArray = new ListCell[13];
                        this.checkServiceNameConsistency(serviceInfoArray[j]);
                        listCellArray[6] = new TextListCell(serviceInfoArray[j].getFullName().trim());
                        listCellArray[12] = new TextListCell(serviceInfoArray[j].getShortName().trim());
                        if (serviceInfoArray[j].EnsID == DABTuner.getActiveService().EnsID && serviceInfoArray[j].SID == DABTuner.getActiveService().SID) {
                            n2 = n;
                        }
                        n6 = this.getRowIdByObjectContainer(tunerObjectContainer);
                        simpleIntObjectMap.add(n6, tunerObjectContainer);
                        listCellArray[9] = new ObjectListCell(tunerObjectContainer);
                        componentInfoArray = this.getComponentsByService(this.ensembles[i].EnsID, this.ensembles[i].EnsECC, serviceInfoArray[j].getSID());
                        this.sortComponents(componentInfoArray);
                        if (serviceInfoArray[j].PTYCodes == null) {
                            serviceInfoArray[j].PTYCodes = new byte[0];
                        }
                        if (serviceInfoArray[j].PTYCodes.length == 0) {
                            listCellArray[7] = new IntegerListCell(0);
                        } else {
                            try {
                                listCellArray[7] = new IntegerListCell(serviceInfoArray[j].PTYCodes[0]);
                            }
                            catch (Exception exception) {
                                exception.printStackTrace();
                            }
                        }
                        listCellArray[0] = new IntegerListCell(n6);
                        listCellArray[1] = new IntegerListCell(n5);
                        listCellArray[2] = new IntegerListCell(0);
                        listCellArray[3] = new IntegerListCell(n7);
                        listCellArray[4] = new IntegerListCell(n7);
                        listCellArray[10] = new IntegerListCell(-1);
                        listCellArray[11] = new IntegerListCell(-1);
                        listCellArray[8] = new IntegerListCell(this.dabTuner.getCurLinkState() == 2 ? 1 : 0);
                        listCellArray[5] = new IntegerListCell(n7);
                        ++n;
                        this.fullDABList.addRow(listCellArray);
                        for (int k = 0; k < componentInfoArray.length; ++k) {
                            if (componentInfoArray[k] == null) {
                                continue;
                            }
                            if (componentInfoArray[k].EnsID == DABTuner.getActiveComponent().EnsID && componentInfoArray[k].SID == DABTuner.getActiveComponent().SID && componentInfoArray[k].SCIDI == DABTuner.getActiveComponent().SCIDI) {
                                n2 = n;
                            }
                            tunerObjectContainer = new TunerObjectContainer(1, componentInfoArray[k], n, -1);
                            n7 = this.getRsForItem(tunerObjectContainer, false);
                            n6 = this.getRowIdByObjectContainer(tunerObjectContainer);
                            simpleIntObjectMap.add(n6, tunerObjectContainer);
                            final ListCell[] listCellArray2 = new ListCell[13];
                            listCellArray2[6] = new TextListCell(componentInfoArray[k].getFullName());
                            listCellArray2[12] = new TextListCell(componentInfoArray[k].getShortName());
                            listCellArray2[8] = new IntegerListCell(0);
                            listCellArray2[0] = new IntegerListCell(n6);
                            listCellArray2[1] = new IntegerListCell(n5);
                            listCellArray2[2] = new IntegerListCell(0);
                            listCellArray2[3] = new IntegerListCell(2);
                            listCellArray2[4] = new IntegerListCell(0);
                            listCellArray2[9] = new ObjectListCell(tunerObjectContainer);
                            listCellArray2[5] = new IntegerListCell(n7);
                            listCellArray2[10] = new IntegerListCell(-1);
                            listCellArray2[11] = new IntegerListCell(-1);
                            listCellArray2[7] = new IntegerListCell(0);
                            this.fullDABList.addRow(listCellArray2);
                            ++n;
                        }
                    }
                }
                this.idMapping = simpleIntObjectMap;
                if (bl) {
                    this.fullDABList.addHint(1);
                    this.fullDABList.setSelected(n2);
                } else {
                    this.fullDABList.setSelected(n2);
                }
                this.fullDABList.endTransaction();
                if (bl) {
                    this.fullDABList.removeHint(1);
                }
            }
            catch (Exception exception) {
                this.fullDABList.abortTransaction();
                exception.printStackTrace();
            }
        }
        TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
        this.logDABList.log(1000000, 65824);
    }

    public EnsembleInfo getEnsembleById(int n) {
        for (int i = 0; i < this.ensembles.length; ++i) {
            if (this.ensembles[i] == null) continue;
            if (n == this.ensembles[i].EnsID) {
                return this.ensembles[i];
            }
        }
        return null;
    }

    public EnsembleInfo getEnsembleById(int n, int n2) {
        if (this.ensembles != null) {
            AbstractTuner.logTunerDd.log(10000000, "getEnsembleById ensid: %1, ensEcc %2", (long)n, (long)n2);
            for (int i = 0; i < this.ensembles.length; ++i) {
                if (this.ensembles[i] == null) continue;
                if (n == this.ensembles[i].EnsID && n2 == this.ensembles[i].EnsECC) {
                    AbstractTuner.logTunerDd.log(10000000, "getEnsembleById, found: %1", (Object)this.ensembles[i]);
                    return this.ensembles[i];
                }
            }
        }
        EnsembleInfo ensembleInfo = new EnsembleInfo();
        int n3 = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 4, n);
        if (n3 != -1) {
            ensembleInfo.FullName = this.getStringValueByIndex(10064, 9, n3);
            ensembleInfo.AbbreviationMatrix = this.getIntValueByIndex(10064, 6, n3);
            ensembleInfo.ShortName = Utilities.getShortName(ensembleInfo.FullName, ensembleInfo.AbbreviationMatrix);
        } else {
            String[] stringArray = this.getDummyEnsembleName(DABTuner.getActiveService().EnsID);
            ensembleInfo.FullName = stringArray[0];
            ensembleInfo.ShortName = stringArray[1];
        }
        ensembleInfo.EnsID = DABTuner.getActiveService().EnsID;
        ensembleInfo.EnsECC = DABTuner.getActiveService().EnsECC;
        return ensembleInfo;
    }

    public BufferedFolderListContentModel getFullDABList() {
        return this.fullDABList;
    }

    public void handleSelectedItem(TunerObjectContainer tunerObjectContainer) {
        ComponentInfo componentInfo;
        switch (tunerObjectContainer.type) {
            case 1: {
                componentInfo = tunerObjectContainer.getComponent();
                this.dabTuner.selectService(3, componentInfo.SID, componentInfo.EnsID, componentInfo.EnsECC, componentInfo.SCIDI);
                break;
            }
            case 0: {
                ServiceInfo serviceInfo = tunerObjectContainer.getDABService();
                this.dabTuner.selectService(2, serviceInfo.SID, serviceInfo.EnsID, serviceInfo.EnsECC, -1);
                break;
            }
        }
        this.highlightItem(tunerObjectContainer, false);
    }

    public void removeContainerFromDummys(TunerObjectContainer tunerObjectContainer) {
        if (this.isContainedInDummyList(tunerObjectContainer)) {
            this.dummyObjects.remove(tunerObjectContainer);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void highlightItem(TunerObjectContainer tunerObjectContainer, boolean bl) {
        this.logDABList.log(1000000, "highlightItemEntered");
        int n = -1;
        this.logDABList.log(10000000, 65825, (Object)tunerObjectContainer);
        synchronized (this.fullDABList) {
            switch (tunerObjectContainer.type) {
                case 0: {
                    n = this.getIndexByService(0, tunerObjectContainer.getDABService(), this.fullDABList);
                    break;
                }
                case 1: {
                    n = this.getIndexByComponent(0, tunerObjectContainer.getComponent(), this.fullDABList);
                    break;
                }
                case 2: {
                    n = this.getIndexByEnsemble(0, tunerObjectContainer.getEnsemble(), this.fullDABList);
                    break;
                }
                default:
            }
            if (n == -1) {
                this.logDABList.log(1000000, 65826, (Object)tunerObjectContainer);
                this.addItemToList(tunerObjectContainer);
                this.guiHandler.flushModelGroup();
                return;
            }
            this.unblockList(true);
            this.buildFullList(bl);
        }
        this.guiHandler.flushModelGroup();
        this.logDABList.log(1000000, "highlightItemLeft");
    }

    public void init() {
    }

    public boolean isListBlocked() {
        return this.stationListBlocked;
    }

    public void itemSelected(int n, int n2, int n3) {
        FolderListModelApp folderListModelApp = (FolderListModelApp)AbstractTuner.getModelPool().getModel(n);
        ObjectListCell objectListCell = (ObjectListCell)folderListModelApp.getCell(n2, 9);
        if (n3 != 1) {
            AppTuner.getInstance().startListLongPessTimer(n, n2);
        }
        TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)objectListCell.value;
        int n4 = DABTuner.getActiveService().EnsID;
        short s = DABTuner.getActiveService().EnsECC;
        long l = DABTuner.getActiveService().SID;
        boolean bl = true;
        boolean bl2 = true;
        TunerObjectContainer tunerObjectContainer2 = (TunerObjectContainer)objectListCell.value;
        switch (tunerObjectContainer2.type) {
            case 0:
                ServiceInfo serviceInfo = (ServiceInfo)tunerObjectContainer2.object;
                if (DABTuner.getActiveComponent().EnsID > 0) {
                    if (serviceInfo.EnsID == n4 && serviceInfo.EnsECC == s) {
                        bl2 = false;
                    }
                    if (serviceInfo.SID == l && serviceInfo.EnsID == n4 && serviceInfo.EnsECC == s) {
                        bl = false;
                    }
                }
                break;
            case 1:
                ComponentInfo componentInfo = (ComponentInfo)tunerObjectContainer2.object;
                if (componentInfo.EnsID == n4 && componentInfo.EnsECC == s) {
                    bl2 = false;
                }
                bl = true;
                break;
            default:
        }
        if (bl2) {
            this.dabTuner.setSyncState(4);
            this.dabTuner.setIgnoreSyncState(true);
        }
        GUIHandlerDAB gUIHandlerDAB = (GUIHandlerDAB)this.dabTuner.getGUIHandler();
        gUIHandlerDAB.setActiveTunerObject(tunerObjectContainer, false);
        this.highlightItem(tunerObjectContainer, n3 == 0);
        this.blockList();
        if (bl) {
            this.dabTuner.tune(objectListCell.value);
        }
    }

    public void setComponentValues(ComponentInfo componentInfo) {
        if (componentInfo.getFullName() == null) {
            componentInfo.FullName = componentInfo.ShortName;
        }
        AbstractTuner.getModelPool().dabStationNameLabel.setText(componentInfo.getFullName());
        if (AbstractTuner.getModelPool().bandChoice.getValue() == 5 && !componentInfo.IsPrimaryService) {
            if (componentInfo.getShortName() != null) {
                AbstractTuner.getModelPool().combiStationNameLabel.setText(componentInfo.getShortName());
            } else if (componentInfo.getFullName() != null) {
                AbstractTuner.getModelPool().combiStationNameLabel.setText(componentInfo.getFullName());
            } else {
                AbstractTuner.getModelPool().combiStationNameLabel.setText("Component");
            }
        }
        if (componentInfo.SCIDI != DABTuner.getActiveComponent().SCIDI) {
            this.dabTuner.restartRadioTextTimer();
            AbstractTuner.getModelPool().funcDABTextChoice.setStatus(-2);
            AbstractTuner.getModelPool().funcDABTextChoice.setStatus(0);
            AbstractTuner.getModelPool().funcDABTextLabel.setText("");
        }
        DABTuner.setActiveComponent(componentInfo);
        TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
        tunerObjectContainer.object = componentInfo;
        tunerObjectContainer.type = 1;
        this.highlightItem(tunerObjectContainer, false);
    }

    public void setComponents(ComponentInfo[] componentInfoArray) {
        if (this.components == null) {
            this.stationListBlocked = false;
        }
        this.components = componentInfoArray;
        this.orgComponents = componentInfoArray;
        if (this.stationListBlocked) {
            this.updateDuringBlock = true;
            return;
        }
        this.buildFullList(false);
        this.guiHandler.flushModelGroup();
    }

    public void setEnsembles(EnsembleInfo[] ensembleInfoArray) {
        this.ensembles = ensembleInfoArray;
        this.orgEnsembles = ensembleInfoArray;
        if (this.stationListBlocked) {
            this.updateDuringBlock = true;
            return;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setLinkingState(int n) {
        int n2 = -1;
        int n4;
        int n3 = 0;
        AbstractTuner.logTunerHMI.log(10000000, " Set linking state: %1 ", (long)n);
        synchronized (this.fullDABList) {
            switch (n) {
                case 1: {
                    n2 = this.getIndexByService(0, DABTuner.getActiveService(), this.fullDABList);
                    if (!(n2 == -1)) {
                        this.fullDABList.beginTransaction();
                        if (this.dabTuner.getCurSyncState() == 4 || this.dabTuner.getIgnoreSyncState()) {
                            n4 = 5;
                        } else {
                            n4 = 4;
                            n3 = 1;
                        }
                        this.setIntValueByIndex(8, n2, 0);
                        this.setIntValueByIndex(5, n2, n4);
                        AbstractTuner.logTunerHMI.log(10000000, " Set linking state: record set line %1: %2 ", (long)n2, (long)n4);
                        int n5 = this.fullDABList.getFolderIndex(DABTuner.getActiveService().EnsID);
                        this.setIntValueByIndex(4, n5, n3);
                        this.setIntValueByIndex(8, n5, 0);
                        this.fullDABList.endTransaction();
                        this.guiHandler.flushModelGroup();
                    }
                    break;
                }
                case 2: {
                    n2 = this.getIndexByService(0, DABTuner.getActiveService(), this.fullDABList);
                    if (!(n2 == -1)) {
                        n4 = 3;
                        this.fullDABList.beginTransaction();
                        this.setIntValueByIndex(8, n2, 1);
                        this.setIntValueByIndex(5, n2, n4);
                        int n7 = this.fullDABList.getFolderIndex(DABTuner.getActiveService().EnsID);
                        this.setIntValueByIndex(8, n7, 1);
                        this.setIntValueByIndex(4, n7, 0);
                        this.fullDABList.endTransaction();
                        this.guiHandler.flushModelGroup();
                    }
                    break;
                }
                default:
            }
        }
        this.dabTuner.updateVolumelock();
    }

    public void setServices(ServiceInfo[] serviceInfoArray) {
        this.services = serviceInfoArray;
        this.orgServices = serviceInfoArray;
        if (this.stationListBlocked) {
            this.updateDuringBlock = true;
        }
    }

    private int getRSForEnsembleBySyncState(EnsembleInfo ensembleInfo, int n, int n2) {
        int n3 = 0;
        if (n2 != 2 && ensembleInfo.EnsID == DABTuner.getActiveService().EnsID && ensembleInfo.EnsECC == DABTuner.getActiveService().EnsECC) {
            switch (n) {
                case 1: 
                case 2: 
                case 3: {
                    n3 = 1;
                    break;
                }
                case 4: {
                    n3 = 0;
                    break;
                }
                default: {
                    n3 = 0;
                }
            }
        }
        this.logDABList.log(10000000, "getRSForEnsembleBySyncState %1: %2", (Object)ensembleInfo, (long)n3);
        return n3;
    }

    private int getRSForServiceBySyncState(ServiceInfo serviceInfo, int n, int n2) {
        int n3 = 5;
        if (serviceInfo.EnsID == DABTuner.getActiveService().EnsID && serviceInfo.EnsECC == DABTuner.getActiveService().EnsECC) {
            switch (n) {
                case 1: 
                case 2: {
                    if (serviceInfo.SID == DABTuner.getActiveService().SID) {
                        if (n2 == 2) {
                            n3 = 3;
                            break;
                        }
                        n3 = 4;
                        break;
                    }
                    n3 = 4;
                    break;
                }
                case 4: {
                    n3 = 5;
                    break;
                }
                case 3: {
                    if (serviceInfo.SID == DABTuner.getActiveService().SID && DABTuner.getActiveComponent().SCIDI == 0) {
                        if (n2 == 2) {
                            n3 = 3;
                            break;
                        }
                        n3 = 4;
                        break;
                    }
                    n3 = 5;
                    break;
                }
                default: {
                    n3 = 5;
                }
            }
        }
        this.logDABList.log(10000000, "getRSForServiceBySyncState %1: %2", (Object)serviceInfo, (long)n3);
        return n3;
    }

    private int getRSForComponentBySyncState(ComponentInfo componentInfo, int n) {
        int n2 = 7;
        if (componentInfo.EnsID == DABTuner.getActiveService().EnsID && componentInfo.EnsECC == DABTuner.getActiveService().EnsECC) {
            switch (n) {
                case 2: {
                    n2 = 6;
                    break;
                }
                case 1: {
                    n2 = 6;
                    break;
                }
                case 4: {
                    n2 = 7;
                    break;
                }
                case 3: {
                    if (componentInfo.SID == DABTuner.getActiveComponent().SID) {
                        n2 = 6;
                        break;
                    }
                    n2 = 7;
                    break;
                }
                default: {
                    n2 = 7;
                }
            }
        }
        this.logDABList.log(10000000, "getRSForComponentBySyncState %1: %2", (Object)componentInfo, (long)n2);
        return n2;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setSyncState(int n) {
        int n2 = this.fullDABList.getLength();
        if (n2 == 0) {
            return;
        }
        AbstractTuner.logTunerHMI.log(10000000, 65827, (long)n);
        int n3 = this.dabTuner.getCurLinkState();
        synchronized (this.fullDABList) {
            this.fullDABList.beginTransaction();
            block8: for (int i = 0; i < n2; ++i) {
                TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)this.fullDABList.getCell((int)i, (int)9)).value;
                switch (tunerObjectContainer.type) {
                    case 2: {
                        int n4 = this.getRSForEnsembleBySyncState(tunerObjectContainer.getEnsemble(), n, n3);
                        this.setIntValueByIndex(4, i, n4);
                        continue block8;
                    }
                    case 0: {
                        int n4 = this.getRSForServiceBySyncState(tunerObjectContainer.getDABService(), n, n3);
                        this.setIntValueByIndex(5, i, n4);
                        AbstractTuner.logTunerHMI.log(10000000, "Service: Set record set line %1: %2 ", (long)i, (long)n4);
                        continue block8;
                    }
                    case 1: {
                        int n4 = this.getRSForComponentBySyncState(tunerObjectContainer.getComponent(), n);
                        this.setIntValueByIndex(5, i, n4);
                        AbstractTuner.logTunerHMI.log(10000000, "Component: Set record set line %1: %2 ", (long)i, (long)n4);
                        continue block8;
                    }
                    default: {
                        continue block8;
                    }
                }
            }
            this.fullDABList.endTransaction();
            this.guiHandler.flushModelGroup();
        }
    }

    public void unblockList(boolean bl) {
        this.logDABList.log(10000000, 65828);
        if (this.stationListBlocked) {
            this.stationListBlocked = false;
            if (!bl) {
                ((GUIHandlerDAB)this.dabTuner.getGUIHandler()).cancelDABListBlockTimer();
                if (this.updateDuringBlock) {
                    if (!TunerStatus.scanModeIsActive && !this.dabTuner.selectOrSeekRunning) {
                        DABTuner.setActiveComponent(DABTuner.getBufferedComponent());
                        DABTuner.setActiveService(DABTuner.getBufferedService());
                        this.buildFullList(false);
                        this.guiHandler.flushModelGroup();
                    }
                    this.updateDuringBlock = false;
                }
            } else {
                this.updateDuringBlock = false;
                DABTuner.setActiveComponent(DABTuner.getBufferedComponent());
                DABTuner.setActiveService(DABTuner.getBufferedService());
                DABTuner.setActiveEnsemble(DABTuner.getBufferedEnsemble());
            }
        }
    }

    public String getNameForService(final ServiceInfo serviceInfo) {
        String text;
        final int indexByService = this.getIndexByService(0, serviceInfo, this.fullDABList);
        if (indexByService != -1) {
            text = ((TextListCell)this.fullDABList.getCell(indexByService, 6)).getText();
        }
        else {
            text = this.getDummyServiceName((int)serviceInfo.SID)[0];
        }
        if (text == null) {
            text = "";
        }
        return text;
    }

    public String[] getNameForEnsemble(EnsembleInfo ensembleInfo) {
        String[] stringArray = new String[2];
        TunerObjectContainer tunerObjectContainer;
        int n = this.getIndexByEnsemble(0, ensembleInfo, this.fullDABList);
        if (n != -1) {
            tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)this.fullDABList.getCell((int)n, (int)9)).value;
            stringArray[0] = tunerObjectContainer.getEnsemble().FullName;
            stringArray[1] = tunerObjectContainer.getEnsemble().ShortName;
        } else {
            stringArray = this.getDummyEnsembleName(ensembleInfo.EnsID);
        }
        return stringArray;
    }

    protected ComponentInfo[] getComponentsByService(int n, int n2, long l) {
        if (this.components == null) {
            return new ComponentInfo[0];
        }
        ArrayList arrayList = new ArrayList(3);
        for (int i = 0; i < this.components.length; ++i) {
            if (this.components[i] == null) continue;
            if (this.components[i].EnsID == n && this.components[i].EnsECC == n2 && this.components[i].SID == l) {
                arrayList.add(this.components[i]);
            }
        }
        return (ComponentInfo[])(Object)arrayList.toArray(new ComponentInfo[arrayList.size()]);
    }

    protected String[] getDummyComponentName(int n) {
        String[] stringArray = new String[2];
        stringArray[0] = "Component ";
        stringArray[1] = "Comp ";
        return stringArray;
    }

    protected String[] getDummyEnsembleName(int n) {
        String[] stringArray = null;
        int n2 = -1;
        if (n != 0) {
            n2 = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 4, n);
        }
        if (n2 != -1) {
            stringArray = new String[2];
            stringArray[0] = ((TextListCell)AbstractTuner.getModelPool().memoryList.getCell(n2, 9)).getText();
            stringArray[1] = Utilities.getShortName(stringArray[0], ((IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(n2, 6)).getValue());
            if (stringArray[0] == null) {
                stringArray = null;
            }
        } else {
            stringArray = (String[])(Object)this.dummyFullEnsNames.get(n);
        }
        if (stringArray == null) {
            stringArray = new String[2];
            stringArray[0] = "Ensemble " + this.ensCount;
            stringArray[1] = "Ens " + this.ensCount;
            this.dummyFullEnsNames.add(n, stringArray);
            ++this.ensCount;
        }
        return stringArray;
    }

    void setDummyEnsembleName(int n, String[] stringArray) {
        this.dummyFullEnsNames.add(n, stringArray);
    }

    void setDummyServiceName(int n, String[] stringArray) {
        this.dummyFullServNames.add(n, stringArray);
    }

    protected String[] getDummyServiceName(int n) {
        int n2 = -1;
        String[] stringArray;
        if (n != 0) {
            n2 = AbstractTuner.getMemoryState().getIndexByLongValue(10064, 2, n);
        }
        if (n2 == -1) {
            stringArray = (String[])(Object)this.dummyFullServNames.get(n);
            if (stringArray == null) {
                stringArray = new String[2];
                stringArray[0] = "Service " + this.servCount;
                stringArray[1] = "Serv " + this.servCount;
                this.dummyFullServNames.add(n, stringArray);
                ++this.servCount;
            }
        } else {
            stringArray = new String[2];
            stringArray[0] = ((TextListCell)AbstractTuner.getModelPool().memoryList.getCell(n2, 0)).getText();
            int n3 = ((IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(n2, 5)).getValue();
            stringArray[1] = Utilities.getShortName(stringArray[0], n3);
        }
        return stringArray;
    }

    protected ServiceInfo getEnsemble(int n) {
        switch (n) {
            case 1: {
                if (DABTuner.getActiveService() == null) {
                    return this.getFirstServiceByEnsemble(-1, 0);
                }
                for (int i = 0; i < this.ensembles.length; ++i) {
                    if (!(DABTuner.getActiveService().EnsID != this.ensembles[i].EnsID || DABTuner.getActiveService().EnsECC != this.ensembles[i].EnsECC)) {
                        if (i == this.ensembles.length - 1) {
                            return this.getFirstServiceByEnsemble(this.ensembles[0].EnsID, this.ensembles[0].EnsECC);
                        }
                        return this.getFirstServiceByEnsemble(this.ensembles[i + 1].EnsID, this.ensembles[i + 1].EnsECC);
                    }
                }
                break;
            }
            case 2: {
                if (DABTuner.getActiveService() == null) {
                    return this.getFirstServiceByEnsemble(-1, 0);
                }
                for (int i = 0; i < this.ensembles.length; ++i) {
                    if (!(DABTuner.getActiveService().EnsID != this.ensembles[i].EnsID || DABTuner.getActiveService().EnsECC != this.ensembles[i].EnsECC)) {
                        if (i == 0) {
                            return this.getFirstServiceByEnsemble(this.ensembles[this.ensembles.length - 1].EnsID, this.ensembles[this.ensembles.length - 1].EnsECC);
                        }
                        return this.getFirstServiceByEnsemble(this.ensembles[i - 1].EnsID, this.ensembles[i - 1].EnsECC);
                    }
                }
                break;
            }
            default: {
                if (this.services.length > 0) {
                    return this.services[0];
                }
                break;
            }
        }
        return null;
    }

    protected ServiceInfo getFirstServiceByEnsemble(int n, int n2) {
        if (n == -1 && this.services != null && this.services.length > 0) {
            return this.services[0];
        }
        for (int i = 0; i < this.services.length; ++i) {
            if (!(this.services[i].EnsID != n || this.services[i].EnsECC != n2)) {
                return this.services[i];
            }
        }
        return null;
    }

    protected ServiceInfo getService(long l, int n, long l2) {
        if (this.services == null) {
            return this.getDummyService(l, n);
        }
        for (int i = 0; i < this.services.length; ++i) {
            if (this.services[i] == null) continue;
            if ((long)this.services[i].EnsID == l2 && this.services[i].EnsECC == n && this.services[i].SID == l) {
                return this.services[i];
            }
        }
        return this.getDummyService(l, n);
    }

    protected ServiceInfo[] getServicesByEnsemble(int n, int n2) {
        if (this.services == null) {
            return new ServiceInfo[0];
        }
        ArrayList arrayList = new ArrayList(20);
        for (int i = 0; i < this.services.length; ++i) {
            if (this.services[i] == null) continue;
            if (this.services[i].EnsID == n && this.services[i].EnsECC == n2) {
                arrayList.add(this.services[i]);
            }
        }
        return (ServiceInfo[])(Object)arrayList.toArray(new ServiceInfo[arrayList.size()]);
    }

    protected void setIntValueByIndex(int n, int n2, int n3) {
        IntegerListCell integerListCell = (IntegerListCell)this.fullDABList.getCell(n2, n);
        integerListCell.setValue(n3);
        this.fullDABList.setCell(n2, n, integerListCell);
    }

    protected void tuneNextObjectFromList(final int n, final boolean b, final boolean b2) {
        final int length = this.fullDABList.getLength();
        if (length == 0 || length == 1) {
            return;
        }
        int selected = this.fullDABList.getSelected();
        AbstractTuner.logTunerHMI.log(100000000, 65829, selected);
        if (selected == -1) {
            selected = 0;
        }
        TunerObjectContainer tunerObjectContainer = null;
        int n2 = 0;
        switch (n) {
            case 1: {
                for (int n3 = 0; n3 < length; ++n3) {
                    if (n2 != 0) {
                        break;
                    }
                    if (selected >= length - 1) {
                        selected = 0;
                    }
                    ++selected;
                    AbstractTuner.logTunerHMI.log(100000000, 65830, selected);
                    tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)this.fullDABList.getCell(selected, 9)).value;
                    if (tunerObjectContainer == null) {
                        continue;
                    }
                    switch (tunerObjectContainer.type) {
                        case 2: {
                            AbstractTuner.logTunerHMI.log(100000000, 65831);
                            break;
                        }
                        case 0: {
                            if (b) {
                                final int index = this.getIndexByService(0, tunerObjectContainer.getDABService(), AbstractTuner.getModelPool().dabStationBufferedFolderList);
                                if (index == -1) {
                                    break;
                                }
                            }
                            n2 = 1;
                            break;
                        }
                        default: {
                            if (b) {
                                final int index = this.getIndexByComponent(0, tunerObjectContainer.getComponent(), AbstractTuner.getModelPool().dabStationBufferedFolderList);
                                if (index == -1) {
                                    break;
                                }
                            }
                            n2 = 1;
                            break;
                        }
                    }
                }
                break;
            }
            case 2: {
                for (int n4 = 0; n4 < length; ++n4) {
                    if (n2 != 0) {
                        break;
                    }
                    if (selected == 0) {
                        selected = length;
                    }
                    --selected;
                    AbstractTuner.logTunerHMI.log(100000000, 65830, selected);
                    tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)this.fullDABList.getCell(selected, 9)).value;
                    if (tunerObjectContainer == null) {
                        return;
                    }
                    switch (tunerObjectContainer.type) {
                        case 2: {
                            AbstractTuner.logTunerHMI.log(100000000, 65831);
                            break;
                        }
                        case 0: {
                            if (b) {
                                final int index = this.getIndexByService(0, tunerObjectContainer.getDABService(), AbstractTuner.getModelPool().dabStationBufferedFolderList);
                                if (index == -1) {
                                    break;
                                }
                            }
                            n2 = 1;
                            break;
                        }
                        default: {
                            if (b) {
                                final int index = this.getIndexByComponent(0, tunerObjectContainer.getComponent(), AbstractTuner.getModelPool().dabStationBufferedFolderList);
                                if (index == -1) {
                                    break;
                                }
                            }
                            n2 = 1;
                            break;
                        }
                    }
                }
                break;
            }
            default:
        }
        if (n2 != 0) {
            this.highlightItem(tunerObjectContainer, b2);
            ComponentInfo component;
            switch (tunerObjectContainer.type) {
                case 1: {
                    component = tunerObjectContainer.getComponent();
                    if (component == null) {
                        return;
                    }
                    this.dabTuner.selectService(3, component.SID, component.EnsID, component.EnsECC, component.SCIDI);
                    this.guiHandler.setActiveTunerObject(new TunerObjectContainer(1, component, 0, 0), true);
                    break;
                }
                default: {
                    final ServiceInfo dabService = tunerObjectContainer.getDABService();
                    if (dabService == null) {
                        return;
                    }
                    this.dabTuner.selectService(2, dabService.SID, dabService.EnsID, dabService.EnsECC, 0);
                    this.guiHandler.setActiveTunerObject(new TunerObjectContainer(0, dabService, 0, 0), true);
                }
            }
        }
    }

    private void addActiveComponentToList() {
        if (DABTuner.getActiveComponent() != null && this.components != null) {
            ComponentInfo[] componentInfoArray = new ComponentInfo[this.components.length + 1];
            System.arraycopy((Object)this.components, 0, (Object)componentInfoArray, 0, this.components.length);
            componentInfoArray[this.components.length] = DABTuner.getActiveComponent();
            this.components = componentInfoArray;
            TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(1, DABTuner.getActiveComponent(), 0, 0);
            if (!this.isContainedInDummyList(tunerObjectContainer)) {
                this.dummyObjects.add(tunerObjectContainer);
            }
        } else {
            this.addDummyComponentToList();
        }
    }

    private boolean isContainedInDummyList(TunerObjectContainer tunerObjectContainer) {
        TunerObjectContainer[] tunerObjectContainerArray = (TunerObjectContainer[])(Object)this.dummyObjects.toArray(new TunerObjectContainer[0]);
        boolean bl = false;
        for (int i = 0; i < tunerObjectContainerArray.length; ++i) {
            if (AbstractListHandler.compareTunerObjects(tunerObjectContainerArray[i], tunerObjectContainer)) {
                bl = true;
                break;
            }
        }
        return bl;
    }

    private void addActiveEnsembleToList() {
        if (DABTuner.getActiveEnsemble() != null) {
            EnsembleInfo[] ensembleInfoArray = new EnsembleInfo[this.ensembles.length + 1];
            System.arraycopy((Object)this.ensembles, 0, (Object)ensembleInfoArray, 0, this.ensembles.length);
            ensembleInfoArray[this.ensembles.length] = DABTuner.getActiveEnsemble();
            this.ensembles = ensembleInfoArray;
            TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(2, DABTuner.getActiveEnsemble(), 0, 0);
            if (!this.isContainedInDummyList(tunerObjectContainer)) {
                this.dummyObjects.add(tunerObjectContainer);
            }
        } else if (this.ensembles.length == 0) {
            this.addDummyEnsembleToList();
        }
    }

    private void addActiveServiceToList() {
        if (DABTuner.getActiveService() != null && this.services != null) {
            ServiceInfo[] serviceInfoArray = new ServiceInfo[this.services.length + 1];
            System.arraycopy((Object)this.services, 0, (Object)serviceInfoArray, 0, this.services.length);
            serviceInfoArray[this.services.length] = DABTuner.getActiveService();
            this.services = serviceInfoArray;
            TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(0, DABTuner.getActiveService(), 0, 0);
            if (!this.isContainedInDummyList(tunerObjectContainer)) {
                this.dummyObjects.add(tunerObjectContainer);
            }
        } else if (this.services.length == 0) {
            this.addDummyServiceToList();
        }
    }

    private void addServiceToList(ServiceInfo serviceInfo) {
        DABTuner.setActiveService(serviceInfo);
        DABTuner.setActiveComponent(new ComponentInfo());
        EnsembleInfo ensembleInfo = this.getEnsembleById(serviceInfo.EnsID, serviceInfo.EnsECC);
        if (ensembleInfo == null) {
            ListModelApp listModelApp = AbstractTuner.getModelPool().memoryList;
            ListCell[] listCellArray = new ListCell[16];
            for (int i = 0; i < listModelApp.getLength(); ++i) {
                int n;
                listModelApp.getRow(i, listCellArray);
                if (!(listCellArray[4] == null || (n = ((IntegerListCell)listCellArray[4]).getValue()) != serviceInfo.EnsID || ((IntegerListCell)listCellArray[1]).getValue() != 5)) {
                    ensembleInfo = new EnsembleInfo();
                    ensembleInfo.EnsECC = serviceInfo.EnsECC;
                    ensembleInfo.EnsID = serviceInfo.EnsID;
                    ensembleInfo.FullName = ((TextListCell)listCellArray[9]).getText();
                    ensembleInfo.AbbreviationMatrix = ((IntegerListCell)listCellArray[6]).getValue();
                    ensembleInfo.ShortName = Utilities.getShortName(ensembleInfo.FullName, ensembleInfo.AbbreviationMatrix);
                    break;
                }
            }
            if (ensembleInfo == null) {
                DABTuner.setActiveEnsemble(this.getDummyEnsemble());
            } else {
                DABTuner.setActiveEnsemble(ensembleInfo);
            }
        } else {
            DABTuner.setActiveEnsemble(ensembleInfo);
        }
        this.buildFullList(false);
    }

    private void addComponentToList(ComponentInfo componentInfo) {
        TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(1, componentInfo, 0, 0);
        if (!this.isContainedInDummyList(tunerObjectContainer)) {
            this.dummyObjects.add(tunerObjectContainer);
        }
        this.buildFullList(false);
    }

    private void addDummyComponentToList() {
        String[] stringArray = this.getDummyComponentName(0);
        this.components = new ComponentInfo[1];
        this.components[0] = new ComponentInfo();
        this.components[0].EnsID = 0;
        this.components[0].FullName = stringArray[0];
        this.components[0].ShortName = stringArray[1];
        this.dummyObjects.add(new TunerObjectContainer(1, this.components[0], 0, 0));
    }

    private EnsembleInfo getDummyEnsemble() {
        EnsembleInfo ensembleInfo = new EnsembleInfo();
        String[] stringArray = this.getDummyEnsembleName(0);
        ensembleInfo.FullName = stringArray[0];
        ensembleInfo.ShortName = stringArray[1];
        return ensembleInfo;
    }

    private ServiceInfo getDummyService(long l, long l2) {
        ServiceInfo serviceInfo = new ServiceInfo();
        String[] stringArray = this.getDummyServiceName((int)l);
        serviceInfo.FullName = stringArray[0];
        serviceInfo.ShortName = stringArray[1];
        return serviceInfo;
    }

    private void addDummyEnsembleToList() {
        this.ensembles = new EnsembleInfo[1];
        this.ensembles[0] = this.getDummyEnsemble();
        DABTuner.setActiveEnsemble(this.ensembles[0]);
        this.dummyObjects.add(new TunerObjectContainer(2, DABTuner.getActiveEnsemble(), 0, 0));
    }

    private void addDummyServiceToList() {
        String[] stringArray = this.getDummyServiceName(0);
        this.services = new ServiceInfo[1];
        this.services[0] = new ServiceInfo();
        this.services[0].EnsID = 0;
        this.services[0].PTYCodes = new byte[0];
        this.services[0].FullName = stringArray[0];
        this.services[0].ShortName = stringArray[1];
        DABTuner.setActiveService(this.services[0]);
        this.dummyObjects.add(new TunerObjectContainer(0, DABTuner.getActiveService(), 0, 0));
    }

    private void checkEnsembleNameConsistency(EnsembleInfo ensembleInfo) {
        if (ensembleInfo.FullName.equals("")) {
            if (ensembleInfo.ShortName.trim().equals("")) {
                String[] stringArray = this.getDummyEnsembleName(ensembleInfo.EnsID);
                ensembleInfo.FullName = stringArray[0];
                ensembleInfo.ShortName = stringArray[1];
            } else {
                ensembleInfo.FullName = ensembleInfo.ShortName;
            }
        }
    }

    private void checkServiceNameConsistency(ServiceInfo serviceInfo) {
        if (serviceInfo.FullName.equals("")) {
            if (serviceInfo.ShortName.trim().equals("")) {
                String[] stringArray = this.getDummyServiceName((int)serviceInfo.SID);
                serviceInfo.FullName = stringArray[0];
                serviceInfo.ShortName = stringArray[1];
            } else {
                serviceInfo.FullName = serviceInfo.ShortName;
            }
        }
    }

    private boolean containsListActiveComponent() {
        if (DABTuner.getActiveComponent() != null && this.components != null) {
            if (DABTuner.getActiveComponent().EnsID == 0 && DABTuner.getActiveComponent().SID == 0L && DABTuner.getActiveComponent().SCIDI == 0) {
                return true;
            }
            for (int i = 0; i < this.components.length; ++i) {
                if (this.components[i] == null) continue;
                if (this.components[i].EnsID == DABTuner.getActiveComponent().EnsID && this.components[i].SID == DABTuner.getActiveComponent().SID && this.components[i].EnsECC == DABTuner.getActiveComponent().EnsECC && this.components[i].SCIDI == DABTuner.getActiveComponent().SCIDI) {
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    private boolean containsListActiveEnsemble() {
        boolean bl = false;
        if (DABTuner.getActiveEnsemble() != null) {
            for (int i = 0; i < this.ensembles.length; ++i) {
                if (this.ensembles[i] == null) continue;
                if (this.ensembles[i].EnsID == DABTuner.getActiveEnsemble().EnsID && this.ensembles[i].EnsECC == DABTuner.getActiveEnsemble().EnsECC) {
                    bl = true;
                    break;
                }
            }
        }
        this.logDABList.log(1000000, 65832, bl);
        return bl;
    }

    private boolean containsListActiveService() {
        boolean bl = false;
        if (DABTuner.getActiveService() != null) {
            for (int i = 0; i < this.services.length; ++i) {
                if (this.services[i] == null) continue;
                if (this.services[i].EnsID == DABTuner.getActiveService().EnsID && this.services[i].EnsECC == DABTuner.getActiveService().EnsECC && this.services[i].SID == DABTuner.getActiveService().SID) {
                    bl = true;
                    break;
                }
            }
        }
        this.logDABList.log(1000000, 65833, bl);
        return bl;
    }

    private int getRsForItem(TunerObjectContainer tunerObjectContainer, boolean bl) {
        int n = 0;
        switch (tunerObjectContainer.type) {
            case 0: {
                ServiceInfo serviceInfo = (ServiceInfo)tunerObjectContainer.object;
                int n2 = this.dabTuner.getCurLinkState();
                int n3 = this.dabTuner.getCurSyncState();
                if (this.dabTuner.getIgnoreSyncState()) {
                    this.logDABList.log(1000000, "getRsForItem: ignoreSyncState");
                    n3 = 4;
                    n2 = 1;
                }
                if (serviceInfo.EnsID == DABTuner.getActiveService().EnsID && serviceInfo.EnsECC == DABTuner.getActiveService().EnsECC) {
                    if (serviceInfo.SID == DABTuner.getActiveService().SID) {
                        if (n3 == 4) {
                            if (n2 != 1) {
                                n = 3;
                            }
                            else {
                                n = 5;
                            }
                        }
                        else if (n2 != 1) {
                            n = 3;
                        }
                        else {
                            n = 4;
                        }
                    }
                    else if (n3 == 3 || n3 == 4) {
                        n = 5;
                    }
                    else {
                        n = 4;
                    }
                }
                else {
                    n = 5;
                }
            }
            break;
            case 2: {
                EnsembleInfo ensembleInfo = (EnsembleInfo)tunerObjectContainer.object;
                int n4 = this.dabTuner.getCurSyncState();
                int n5 = this.dabTuner.getCurLinkState();
                if (this.dabTuner.getIgnoreSyncState()) {
                    this.logDABList.log(1000000, "getRsForItem: ignoreSyncState");
                    n4 = 4;
                    n5 = 1;
                }
                if (bl) {
                    n = 2;
                }
                else if (DABTuner.getActiveService() == null) {
                    n = 0;
                }
                else if (ensembleInfo.EnsID == DABTuner.getActiveService().EnsID && ensembleInfo.EnsECC == DABTuner.getActiveService().EnsECC) {
                    if (n5 != 1) {
                        n = 0;
                    }
                    else if (n4 != 4) {
                        n = 1;
                    }
                    else {
                        n = 0;
                    }
                }
                else {
                    n = 0;
                }
            }
            break;
            case 1: {
                ComponentInfo componentInfo = (ComponentInfo)tunerObjectContainer.object;
                int n6 = this.dabTuner.getCurSyncState();
                if (this.dabTuner.getIgnoreSyncState()) {
                    this.logDABList.log(1000000, "getRsForItem: ignoreSyncState");
                    n6 = 4;
                }
                if (componentInfo.EnsID != DABTuner.getActiveService().EnsID) {
                    n = 7;
                }
                else if (n6 == 3) {
                    if (componentInfo.EnsECC == DABTuner.getActiveService().EnsECC && componentInfo.SID == DABTuner.getActiveService().SID) {
                        n = 6;
                    }
                    else {
                        n = 7;
                    }
                }
                else if (n6 != 4) {
                    n = 6;
                }
                else {
                    n = 7;
                }
            }
            break;
            default:
        }
        this.logDABList.log(1000000, 65834, (Object)tunerObjectContainer, (long)n);
        return n;
    }

    private int getRowIdByObjectContainer(TunerObjectContainer tunerObjectContainer) {
        Object[] objectArray = this.idMapping.getValues();
        int n2 = -1;
        for (int n = 0; n < objectArray.length; ++n) {
            TunerObjectContainer tunerObjectContainer2 = (TunerObjectContainer)objectArray[n];
            if (tunerObjectContainer.type == tunerObjectContainer2.type) {
                switch (tunerObjectContainer.type) {
                    case 2:
                        EnsembleInfo ensembleInfo = (EnsembleInfo)tunerObjectContainer.object;
                        EnsembleInfo ensembleInfo2 = (EnsembleInfo)tunerObjectContainer2.object;
                        if (!(ensembleInfo.EnsID != ensembleInfo2.EnsID || ensembleInfo.EnsECC != ensembleInfo2.EnsECC)) {
                            n2 = n;
                        }
                        break;
                    case 0:
                        ServiceInfo serviceInfo = (ServiceInfo)tunerObjectContainer.object;
                        ServiceInfo serviceInfo2 = (ServiceInfo)tunerObjectContainer2.object;
                        if (!(serviceInfo.EnsID != serviceInfo2.EnsID || serviceInfo.EnsECC != serviceInfo2.EnsECC || serviceInfo.SID != serviceInfo2.SID)) {
                            n2 = n;
                        }
                        break;
                    case 1:
                        ComponentInfo componentInfo = (ComponentInfo)tunerObjectContainer.object;
                        ComponentInfo componentInfo2 = (ComponentInfo)tunerObjectContainer2.object;
                        if (!(componentInfo.EnsID != componentInfo2.EnsID || componentInfo.EnsECC != componentInfo2.EnsECC || componentInfo.SID != componentInfo2.SID || componentInfo.SCIDI != componentInfo2.SCIDI)) {
                            n2 = n;
                        }
                        break;
                    default:
                }
                if (n2 != -1) break;
            }
        }
        if (n2 == -1) {
            int n = this.nextRowId++;
            this.idMapping.add(n, tunerObjectContainer);
            return n;
        }
        int[] nArray = this.idMapping.getKeys();
        return nArray[n2];
    }

    private void removeTmpItemsFromArrays() {
        this.ensembles = this.orgEnsembles;
        this.services = this.orgServices;
        this.components = this.orgComponents;
        this.dummyObjects.clear();
    }

    private void removeTmpItemsFromList(int n, boolean bl) {
    }

    public EnsembleInfo[] getEnsembles() {
        return this.ensembles;
    }

    class EnsComp
    implements Comparator {
        EnsComp() {
        }

        public int compare(Object object, Object object2) {
            if (object == null) {
                return -1;
            }
            if (object2 == null) {
                return 1;
            }
            String string = ((EnsembleInfo)object).FullName;
            String string2 = ((EnsembleInfo)object2).FullName;
            return string.compareToIgnoreCase(string2);
        }
    }

    class ServComp
    implements Comparator {
        ServComp() {
        }

        public int compare(Object object, Object object2) {
            if (object == null) {
                return -1;
            }
            if (object2 == null) {
                return 1;
            }
            String string = ((ServiceInfo)object).FullName;
            String string2 = ((ServiceInfo)object2).FullName;
            return string.compareToIgnoreCase(string2);
        }
    }

    class CompComp
    implements Comparator {
        CompComp() {
        }

        public int compare(Object object, Object object2) {
            if (object == null) {
                return -1;
            }
            if (object2 == null) {
                return 1;
            }
            String string = ((ComponentInfo)object).FullName;
            String string2 = ((ComponentInfo)object2).FullName;
            return string.compareToIgnoreCase(string2);
        }
    }
}

