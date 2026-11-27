// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.sds;

import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import java.io.FileWriter;
import java.io.IOException;
import java.io.File;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.atip.hmi.model.BufferedListModel;

public class TLSFileHandler
{
    private static final String ROOT_PATH;
    private String currentServiceList;
    private String currentEnsembleList;
    private boolean fileReleased;
    private TSLComponentHandler tslComponentHandler;
    private TSLComponentHandler writtenTslComponentHandler;
    
    public TLSFileHandler() {
        this.currentServiceList = "";
        this.currentEnsembleList = "";
        this.fileReleased = true;
    }
    
    synchronized int writeFile(String string, final String s) {
        if (string == null) {
            string = "test.tsl";
        }
        else {
            string = TLSFileHandler.ROOT_PATH + string;
        }
        AbstractTuner.logTunerSDS.log(1000000, 65987, string, s);
        File file = new File(string);
        boolean b = false;
        try {
            b = !file.createNewFile();
        }
        catch (final IOException ex) {
            AbstractTuner.logTunerMain.log(10000, 65988, string, ex);
            return -2;
        }
        if (b && !file.delete()) {
            AbstractTuner.logTunerMain.log(10000, 65989, string);
            return -1;
        }
        FileWriter fileWriter = null;
        try {
            fileWriter = new FileWriter(file);
        }
        catch (final IOException ex2) {
            AbstractTuner.logTunerMain.log(10000, 65990, ex2);
            file = null;
            return -3;
        }
        try {
            fileWriter.write(s);
        }
        catch (final IOException ex3) {
            AbstractTuner.logTunerMain.log(10000, 65991, ex3);
            return -4;
        }
        try {
            fileWriter.close();
        }
        catch (final IOException ex4) {
            AbstractTuner.logTunerMain.log(10000, 65992, ex4);
            return -5;
        }
        this.writtenTslComponentHandler = this.tslComponentHandler;
        fileWriter = null;
        file = null;
        return 0;
    }
    
    private int fillInAmList(final ListModelApp listModelApp, final StringBuffer sb, int n) {
        final int length = listModelApp.getLength();
        final ListCell[] array = new ListCell[11];
        for (int i = 0; i < length; ++i) {
            listModelApp.getRow(i, array);
            final int value = ((IntegerListCell)array[1]).getValue();
            sb.append(n++);
            sb.append(";");
            sb.append(this.tslComponentHandler.getTSLComponentId(1, value, 0, -1, false));
            final int indexByStation = AbstractTuner.getMemoryState().getIndexByStation(AbstractTuner.getModelPool().memoryList, 0, (Station)((ObjectListCell)array[3]).value);
            if (indexByStation == -1) {
                sb.append(";;\"");
            }
            else {
                sb.append(";");
                sb.append(AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, indexByStation));
                sb.append(";\"");
            }
            sb.append(this.checkForSpecialCharacters(((TextListCell)array[0]).getText()));
            sb.append("\";0\n");
        }
        return n;
    }
    
    private int fillInEnsembles(EnsembleInfo[] ensembleInfoArray, StringBuffer stringBuffer, int n) {
        for (int i = 0; i < ensembleInfoArray.length; ++i) {
            if (ensembleInfoArray[i] == null) continue;
            stringBuffer.append(++n);
            stringBuffer.append(";");
            stringBuffer.append(ensembleInfoArray[i].getEnsID());
            stringBuffer.append(";\"");
            stringBuffer.append(ensembleInfoArray[i].getFullName());
            stringBuffer.append("\"\n");
        }
        return n;
    }
    
    String checkForSpecialCharacters(String string) {
        int n;
        StringBuffer stringBuffer;
        n = string.indexOf(92);
        if (n != -1) {
            stringBuffer = new StringBuffer();
            stringBuffer.append(string.substring(0, n));
            stringBuffer.append('\\');
            stringBuffer.append(string.substring(n));
            string = stringBuffer.toString();
            n = -1;
        }
        if ((n = string.indexOf(34)) != -1) {
            stringBuffer = new StringBuffer();
            stringBuffer.append(string.substring(0, n));
            stringBuffer.append('\\');
            stringBuffer.append(string.substring(n));
            string = stringBuffer.toString();
            n = -1;
        }
        return string;
    }
    
    void writeTSLCategoryContent(final EnsembleInfo[] array) {
        final StringBuffer sb = new StringBuffer(array.length + 4);
        sb.append("#TSL V1.0 UTF-8 de_DE;\n");
        sb.append("#Column1 ID\n");
        sb.append("#Column2 Ensemble_ID\n");
        sb.append("#Column3 Ortho\n");
        this.fillInEnsembles(array, sb, 0);
        this.currentEnsembleList = sb.toString();
    }
    
    void writeTSLSServiceContent() {
        int n = 1;
        this.tslComponentHandler = new TSLComponentHandler();
        final StringBuffer sb = new StringBuffer(30);
        sb.append("#TSL V1.0 UTF-8 de_DE;\n");
        sb.append("#Column1 ID\n");
        sb.append("#Column2 Station_ID\n");
        sb.append("#Column3 [VoiceTagID]\n");
        sb.append("#Column4 Ortho\n");
        sb.append("#Column5 Memory\n");
        final int activeTuner = AbstractTuner.getBandState().getActiveTuner();
        AbstractTuner.logTunerSDS.log(1000000, 65993, activeTuner);
        switch (activeTuner) {
            case 5: {
                final BufferedFolderListContentModel fullDABList = TunerProxyManager.getInstance().getDABTuner().getFullDABList();
                for (int length = fullDABList.getLength(), i = 0; i < length; ++i) {
                    final TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)fullDABList.getCell(i, 9)).value;
                    int n2;
                    long n3;
                    short n4;
                    int scidi;
                    String s;
                    switch (tunerObjectContainer.type) {
                        case 0:
                            final ServiceInfo dabService = tunerObjectContainer.getDABService();
                            n2 = dabService.EnsID;
                            n3 = dabService.SID;
                            n4 = dabService.EnsECC;
                            scidi = -1;
                            s = dabService.FullName;
                            break;
                        case 1: {
                            final ComponentInfo component = tunerObjectContainer.getComponent();
                            n2 = component.EnsID;
                            n3 = component.SID;
                            n4 = component.EnsECC;
                            scidi = component.SCIDI;
                            s = component.FullName;
                            break;
                        }
                        default: {
                            continue;
                        }
                    }
                    sb.append(n++);
                    sb.append(";");
                    sb.append(this.tslComponentHandler.getTSLComponentId(5, n2, n3, n4, scidi, -1, false));
                    final int indexByLongValue = AbstractTuner.getMemoryState().getIndexByLongValue(10064, 2, n3);
                    if (indexByLongValue == -1) {
                        sb.append(";;\"");
                    }
                    else {
                        final int intValueByIndex = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, indexByLongValue);
                        sb.append(";");
                        if (intValueByIndex != -1) {
                            sb.append(intValueByIndex);
                        }
                        sb.append(";\"");
                    }
                    if (s == null) {
                        s = "invalid name";
                    }
                    sb.append(this.checkForSpecialCharacters(s));
                    sb.append("\";0\n");
                }
                break;
            }
            case 1: {
                final int length2 = AbstractTuner.getModelPool().fmStationBufferedFolderList.getLength();
                final ListCell[] array = new ListCell[20];
                for (int j = 0; j < length2; ++j) {
                    AbstractTuner.getModelPool().fmStationBufferedFolderList.getRow(j, array);
                    final int value = ((IntegerListCell)array[9]).getValue();
                    final int value2 = ((IntegerListCell)array[8]).getValue();
                    sb.append(n++);
                    sb.append(";");
                    sb.append(this.tslComponentHandler.getTSLComponentId(1, value, value2, -1, false));
                    final int indexByStation = AbstractTuner.getMemoryState().getIndexByStation(AbstractTuner.getModelPool().memoryList, 0, (Station)((ObjectListCell)array[12]).value);
                    if (indexByStation == -1) {
                        sb.append(";;\"");
                    }
                    else {
                        final int intValueByIndex2 = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, indexByStation);
                        sb.append(";");
                        if (intValueByIndex2 != -1) {
                            sb.append(intValueByIndex2);
                        }
                        sb.append(";\"");
                    }
                    sb.append(this.checkForSpecialCharacters(((TextListCell)array[5]).getText()));
                    sb.append("\";0\n");
                }
                break;
            }
            case 3: {
                n = this.fillInAmList(AbstractTuner.getModelPool().lwStationList, sb, n);
                break;
            }
            case 4: {
                n = this.fillInAmList(AbstractTuner.getModelPool().swStationList, sb, n);
                break;
            }
            case 2: {
                n = this.fillInAmList(AbstractTuner.getModelPool().mwStationList, sb, n);
                break;
            }
            default:
        }
        final ListCell[] array2 = new ListCell[16];
        for (int length3 = AbstractTuner.getModelPool().memoryList.getLength(), k = 0; k < length3; ++k) {
            AbstractTuner.getModelPool().memoryList.getRow(k, array2);
            final int value3 = ((IntegerListCell)array2[1]).getValue();
            if (value3 == 8) {
                continue;
            }
            final int value4 = ((IntegerListCell)array2[3]).getValue();
            sb.append(n++);
            sb.append(";");
            if (value3 == 5) {
                final long componentId = ((LongListCell)array2[2]).getValue();
                final int ensembleId = ((IntegerListCell)array2[4]).getValue();
                sb.append(this.tslComponentHandler.getTSLComponentId(value3, ensembleId, componentId, (short)(-1), -1, value4, true));
            }
            else {
                final int componentId = (int)((LongListCell)array2[2]).getValue();
                final int ensembleId = ((IntegerListCell)array2[4]).getValue();
                sb.append(this.tslComponentHandler.getTSLComponentId(value3, componentId, ensembleId, value4, true));
            }
            sb.append(";");
            if (value4 != -1) {
                sb.append(value4);
            }
            sb.append(";\"");
            sb.append(this.checkForSpecialCharacters(((TextListCell)array2[0]).getText()));
            sb.append("\";1\n");
        }
        this.currentServiceList = sb.toString();
    }
    
    public synchronized int tuneStationById(final int n) {
        return this.writtenTslComponentHandler.tuneStationById(n);
    }
    
    public synchronized int tuneEnsembleById(final int n) {
        if (n < 0) {
            return -1;
        }
        TunerProxyManager.getInstance().getDABTuner().selectEnsemble(1, n, 0);
        return 0;
    }
    
    public String getCurrentServiceList() {
        return this.currentServiceList;
    }
    
    public String getCurrentEnsembleList() {
        return this.currentEnsembleList;
    }
    
    public boolean isFileReleased() {
        return this.fileReleased;
    }
    
    public void setFileReleased(final boolean fileReleased) {
        this.fileReleased = fileReleased;
    }
    
    static {
        ROOT_PATH = ((System.getProperty("os.name").indexOf("QNX") == -1) ? "C:\\" : "/tmp/");
    }
    
    static class TSLComponentHandler
    {
        TSLComponent[] dabComponents;
        TSLComponent[] fmComponents;
        TSLComponent[] memComponents;
        
        TSLComponentHandler() {
            this.dabComponents = new TSLComponent[250];
            this.fmComponents = new TSLComponent[64];
            this.memComponents = new TSLComponent[50];
        }
        
        public int getTSLComponentId(final int n, final int n2, final long n3, final short n4, final int n5, final int n6, final boolean b) {
            TSLComponent[] array;
            if (b) {
                array = this.memComponents;
            }
            else {
                array = this.dabComponents;
            }
            for (int i = 0; i < array.length; ++i) {
                if (array[i] == null) {
                    array[i] = new TSLComponent(n, n2, n3, n4, n5, n6, i, b);
                    return array[i].getTslId();
                }
                if (n2 == array[i].ensId && n3 == array[i].sId) {
                    return array[i].getTslId();
                }
            }
            array[0] = new TSLComponent(n, n2, n3, n4, n5, n6, 0, b);
            return array[0].getTslId();
        }
        
        public int getTSLComponentId(final int n, final int n2, final int n3, final int n4, final boolean b) {
            TSLComponent[] array;
            if (b) {
                array = this.memComponents;
            }
            else {
                array = this.fmComponents;
            }
            for (int i = 0; i < array.length; ++i) {
                if (array[i] == null) {
                    array[i] = new TSLComponent(n, n2, n3, n4, i, b);
                    return array[i].getTslId();
                }
                if (array[i].pi == 0) {
                    if (n3 == 0 && n2 == array[i].freq) {
                        return array[i].getTslId();
                    }
                }
                else {
                    if (n3 == 0) {
                        continue;
                    }
                    if (n3 == array[i].pi) {
                        return array[i].getTslId();
                    }
                }
            }
            array[0] = new TSLComponent(n, n2, n3, n4, 0, b);
            return array[0].getTslId();
        }
        
        public int tuneStationById(final int n) {
            if (n < 1000) {
                AbstractTuner.logTunerSDS.log(1000000, 65994);
            }
            else if (n < 10000) {
                AbstractTuner.logTunerSDS.log(1000000, 65995);
                for (int i = 0; i < this.fmComponents.length; ++i) {
                    if (this.fmComponents[i] != null && this.fmComponents[i].getTslId() == n) {
                        final Station station = new Station();
                        station.rds = (this.fmComponents[i].pi > 0);
                        station.frequency = this.fmComponents[i].freq;
                        station.pi = this.fmComponents[i].pi;
                        final int indexByStation = AbstractTuner.getMemoryState().getIndexByStation(AbstractTuner.getModelPool().fmStationBufferedFolderList, 0, station);
                        if (indexByStation == -1) {
                            AMFMTuner.getInstance().tuneStation(this.fmComponents[i].freq, this.fmComponents[i].pi, 1);
                        }
                        else {
                            this.setIgnoreSilentAbort(true);
                            ((ListListener)AMFMTuner.getInstance().getGUIHandler()).itemSelected(10152, indexByStation, 0);
                            AMFMTuner.getInstance().getGUIHandler().itemReleased(10152, indexByStation, 0);
                            this.setIgnoreSilentAbort(false);
                        }
                        return 0;
                    }
                }
            }
            else {
                AbstractTuner.logTunerSDS.log(1000000, 65996);
                final int indexByIntValue = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 3, n);
                if (indexByIntValue == -1) {
                    AbstractTuner.logTunerSDS.log(1000000, 65997);
                    for (int j = 0; j < this.memComponents.length; ++j) {
                        if (this.memComponents[j] != null && this.memComponents[j].getTslId() == n) {
                            if (this.memComponents[j].tunerComponent != 5 && this.memComponents[j].tunerComponent != 7) {
                                final int indexByIntValue2 = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 2, this.memComponents[j].freq);
                                if (indexByIntValue2 != -1) {
                                    this.setIgnoreSilentAbort(true);
                                    AppTuner.getInstance().itemSelected(10064, indexByIntValue2, 0);
                                    AppTuner.getInstance().itemReleased(10064, indexByIntValue2, 0);
                                    this.setIgnoreSilentAbort(false);
                                    return 0;
                                }
                                final int componentByFrequency = AbstractTuner.getBandState().getComponentByFrequency(this.memComponents[j].freq);
                                if (componentByFrequency == -1) {
                                    return -1;
                                }
                                AMFMTuner.getInstance().tuneStation(this.memComponents[j].freq, this.memComponents[j].pi, 1);
                                if (AbstractTuner.getBandState().getActiveTuner() != componentByFrequency) {
                                    switch (componentByFrequency) {
                                        case 1: {
                                            AMFMTuner.getActiveStationFM().pi = this.memComponents[j].pi;
                                            AMFMTuner.getActiveStationFM().frequency = this.memComponents[j].freq;
                                            break;
                                        }
                                        case 3: {
                                            AMFMTuner.getActiveStationLW().frequency = this.memComponents[j].freq;
                                            break;
                                        }
                                        default: {
                                            AMFMTuner.getActiveStationMW().frequency = this.memComponents[j].freq;
                                            break;
                                        }
                                    }
                                    AppTuner.getInstance().itemSelected(10006, componentByFrequency, 0);
                                }
                            }
                            else if (this.memComponents[j].tunerComponent == 5) {
                                final int indexByLongValue = AbstractTuner.getMemoryState().getIndexByLongValue(10064, 2, this.memComponents[j].sId);
                                if (indexByLongValue != -1) {
                                    this.setIgnoreSilentAbort(true);
                                    AppTuner.getInstance().itemSelected(10064, indexByLongValue, 0);
                                    AppTuner.getInstance().itemReleased(10064, indexByLongValue, 0);
                                    this.setIgnoreSilentAbort(false);
                                    return 0;
                                }
                                if (AbstractTuner.getBandState().getActiveTuner() != 5) {
                                    AppTuner.getInstance().itemSelected(10006, 5, 0);
                                }
                            }
                            return 0;
                        }
                    }
                    return -1;
                }
                AppTuner.getInstance().itemSelected(10064, indexByIntValue, 0);
                AppTuner.getInstance().itemReleased(10064, indexByIntValue, 0);
                return 0;
            }
            return -1;
        }
        
        public void setIgnoreSilentAbort(final boolean ignoreSilentAbort) {
            TunerProxyManager.getInstance().getSDSHandler().setIgnoreSilentAbort(ignoreSilentAbort);
        }
        
        class TSLComponent
        {
            static final int DAB_ADD = 0;
            static final int FM_ADD = 1000;
            static final int MEM_ADD = 10000;
            private int tslId;
            int tunerComponent;
            int freq;
            int pi;
            int ensId;
            short ensEcc;
            long sId;
            int scidi;
            int veId;
            int memComp;
            
            TSLComponent(final int tunerComponent, final int ensId, final long sId, final short ensEcc, final int scidi, final int veId, final int tslId, final boolean b) {
                this.tunerComponent = tunerComponent;
                this.ensId = ensId;
                this.sId = sId;
                this.veId = veId;
                this.ensEcc = ensEcc;
                this.scidi = scidi;
                if (b) {
                    this.tslId = tslId + 10000;
                }
                else {
                    this.tslId = tslId;
                }
            }
            
            TSLComponent(final int tunerComponent, final int freq, final int pi, final int veId, final int n, final boolean b) {
                this.tunerComponent = tunerComponent;
                this.veId = veId;
                this.pi = pi;
                this.freq = freq;
                if (b) {
                    this.tslId = n + 10000;
                }
                else {
                    this.tslId = n + 1000;
                }
            }
            
            public int getTslId() {
                return this.tslId;
            }
        }
    }
}
