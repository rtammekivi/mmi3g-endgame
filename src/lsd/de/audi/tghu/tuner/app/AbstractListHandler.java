/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.Utilities;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.StationInfo;

public abstract class AbstractListHandler {
    public int getIndexByObjectContainer(ListModelApp listModelApp, int n, TunerObjectContainer tunerObjectContainer) {
        if (listModelApp == null) {
            return -1;
        }
        int n2 = listModelApp.getLength();
        for (int i = 0; i < n2; ++i) {
            ObjectListCell objectListCell = (ObjectListCell)listModelApp.getCell(i, n);
            TunerObjectContainer tunerObjectContainer2 = (TunerObjectContainer)objectListCell.value;
            if (tunerObjectContainer.equals(tunerObjectContainer2)) {
                return i;
            }
        }
        return -1;
    }

    public static boolean checkRegionalisation(Station station, Station station2) {
        int n = station.pi & 0xF0FF;
        int n2 = station2.pi & 0xF0FF;
        if (n == n2 && station.frequency == station2.frequency) {
            return true;
        }
        return false;
    }

    public int getIndexByStation(ListModelApp listModelApp, int n, Station station) {
        if (listModelApp == null) {
            return -1;
        }
        if (n < 0 || station == null) {
            return -1;
        }
        if (station.getFrequency() <= 0L) {
            return -1;
        }
        int n2 = -1;
        int n3 = listModelApp.getID();
        if (n3 == 10152) {
            n2 = 12;
        } else if (n3 == 10064 || n3 == 10016) {
            n2 = 7;
        } else {
            n2 = 3;
        }
        int n4 = listModelApp.getLength();
        if (n4 == 0) {
            return -1;
        }
        for (int i = 0; i < n4; ++i) {
            try {
                ObjectListCell objectListCell = (ObjectListCell)listModelApp.getCell(i, n2);
                Object object = objectListCell.value;
                if (object instanceof Station) {
                    if (AbstractListHandler.compareStation(station, (Station)object)) {
                        return i;
                    }
                } else if (object instanceof TunerObjectContainer) {
                    TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)object;
                    if (tunerObjectContainer.type == 3 && AbstractListHandler.compareStation(station, tunerObjectContainer.getAMFMService())) {
                        return i;
                    }
                }
            }
            catch (ClassCastException classCastException) {
                classCastException.printStackTrace();
                return -1;
            }
        }
        return -1;
    }

    public int getIndexByStationHD(ListModelApp listModelApp, int n, Station station, int n2) {
        if (listModelApp == null) {
            return -1;
        }
        if (n < 0 || station == null || n >= listModelApp.getLength()) {
            return -1;
        }
        if (station.getFrequency() <= 0L) {
            return -1;
        }
        int n3 = -1;
        int n4 = -1;
        int n5 = listModelApp.getID();
        if (n5 == 10152) {
            n3 = 12;
            n4 = 16;
        } else if (n5 == 10064 || n5 == 10016) {
            n3 = 7;
            n4 = 14;
        } else {
            n3 = 3;
            n4 = 7;
        }
        int n6 = listModelApp.getLength();
        if (n6 == 0) {
            return -1;
        }
        for (int i = n; i < n6; ++i) {
            try {
                ObjectListCell objectListCell = (ObjectListCell)listModelApp.getCell(i, n3);
                Object object = objectListCell.value;
                if (object instanceof Station) {
                    if (AbstractListHandler.compareStation(station, (Station)object)) {
                        int n7 = ((IntegerListCell)listModelApp.getCell(i, n4)).getValue();
                        if (n2 == 1 || n2 == 0) {
                            if (n7 == 0 || n7 == 1) {
                                return i;
                            }
                        } else if (n2 == n7) {
                            return i;
                        }
                    }
                } else if (object instanceof TunerObjectContainer) {
                    TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)object;
                    if (tunerObjectContainer.type == 3 && AbstractListHandler.compareStation(station, tunerObjectContainer.getAMFMService())) {
                        int n8 = ((IntegerListCell)listModelApp.getCell(i, n4)).getValue();
                        if (n2 == 1 || n2 == 0) {
                            if (n8 == 0 || n8 == 1) {
                                return i;
                            }
                        } else if (n2 == n8) {
                            return i;
                        }
                    }
                }
            }
            catch (ClassCastException classCastException) {
                classCastException.printStackTrace();
                return -1;
            }
        }
        return -1;
    }

    public int getIndexByIntValue(int n, int n2, int n3) {
        if (n <= 0 || n2 < 0) {
            return -1;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp == null) {
            return -1;
        }
        int n4 = listModelApp.getLength();
        if (n4 == 0) {
            return -1;
        }
        for (int i = 0; i < n4; ++i) {
            try {
                IntegerListCell integerListCell = (IntegerListCell)listModelApp.getCell(i, n2);
                if (n3 == integerListCell.getValue()) {
                    return i;
                }
            }
            catch (ClassCastException classCastException) {
                return -1;
            }
        }
        return -1;
    }

    public int getIndexByLongValue(int n, int n2, long l) {
        if (n <= 0 || n2 < 0) {
            return -1;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp == null) {
            return -1;
        }
        int n3 = listModelApp.getLength();
        if (n3 == 0) {
            return -1;
        }
        for (int i = 0; i < n3; ++i) {
            try {
                LongListCell longListCell = (LongListCell)listModelApp.getCell(i, n2);
                if (l == longListCell.getValue()) {
                    return i;
                }
            }
            catch (ClassCastException classCastException) {
                return -1;
            }
        }
        return -1;
    }

    public int getIndexByStringValue(int n, int n2, String string) {
        if (n <= 0 || n2 < 0) {
            return -1;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp == null) {
            return -1;
        }
        int n3 = listModelApp.getLength();
        if (n3 == 0) {
            return -1;
        }
        for (int i = 0; i < n3; ++i) {
            try {
                TextListCell textListCell = (TextListCell)listModelApp.getCell(i, n2);
                if (string.equals(textListCell.getText())) {
                    return i;
                }
            }
            catch (ClassCastException classCastException) {
                return -1;
            }
        }
        return -1;
    }

    public int getIntValueByIndex(int n, int n2, int n3) {
        if (n <= 0 || n2 < 0 || n3 < 0) {
            return -1;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp.getLength() == 0) {
            return -1;
        }
        try {
            IntegerListCell integerListCell = (IntegerListCell)listModelApp.getCell(n3, n2);
            if (integerListCell == null) {
                return -1;
            }
            return integerListCell.getValue();
        }
        catch (ClassCastException classCastException) {
            return -1;
        }
    }

    public long getLongValueByIndex(int n, int n2, int n3) {
        if (n <= 0 || n2 < 0 || n3 < 0) {
            return -1L;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp.getLength() == 0) {
            return -1L;
        }
        try {
            LongListCell longListCell = (LongListCell)listModelApp.getCell(n3, n2);
            if (longListCell == null) {
                return -1L;
            }
            return longListCell.getValue();
        }
        catch (ClassCastException classCastException) {
            return -1L;
        }
    }

    public String getStringValueByIndex(int n, int n2, int n3) {
        if (n <= 0 || n2 < 0 || n3 < 0) {
            return null;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp.getLength() == 0) {
            return null;
        }
        try {
            TextListCell textListCell = (TextListCell)listModelApp.getCell(n3, n2);
            if (textListCell == null) {
                return null;
            }
            return textListCell.getText();
        }
        catch (ClassCastException classCastException) {
            return null;
        }
    }

    public void setIntValueByIndex(int n, int n2, int n3, int n4) {
        if (n <= 0 || n2 < 0 || n3 < 0) {
            return;
        }
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        if (listModelApp.getLength() == 0) {
            return;
        }
        try {
            IntegerListCell integerListCell = (IntegerListCell)listModelApp.getCell(n3, n2);
            integerListCell.setValue(n4);
            listModelApp.setCell(n3, n2, integerListCell);
        }
        catch (ClassCastException classCastException) {
            return;
        }
    }

    public int getRowIndexByIntValue(int n, int n2, int n3, int n4) {
        IntegerListCell integerListCell;
        if (n <= 0 || n2 < 0 || n3 < 0) {
            return -1;
        }
        int n5 = 0;
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        int n6 = listModelApp.getLength();
        for (n5 = n3; n5 < n6; ++n5) {
            integerListCell = (IntegerListCell)listModelApp.getCell(n5, n2);
            if (integerListCell.getValue() == n4) {
                return n5;
            }
        }
        return -1;
    }

    public int getRowIndexByStringValue(int n, int n2, int n3, String string) {
        TextListCell textListCell;
        if (n <= 0 || n2 < 0 || n3 < 0) {
            return -1;
        }
        int n4 = 0;
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n));
        int n5 = listModelApp.getLength();
        for (n4 = n3; n4 < n5; ++n4) {
            textListCell = (TextListCell)listModelApp.getCell(n4, n2);
            if (textListCell.getText().equals(string)) {
                return n4;
            }
        }
        return -1;
    }

    public String getStationName(Station station) {
        if (station.getName().equals("") || !station.rds) {
            StringBuffer stringBuffer = new StringBuffer(3);
            stringBuffer.append(Utilities.kHzToMHz(station.frequency));
            stringBuffer.append(" ");
            switch (station.waveband) {
                case 1: {
                    stringBuffer.append("MHz");
                    break;
                }
                default: {
                    stringBuffer.append("kHz");
                }
            }
            return stringBuffer.toString();
        }
        return station.getName();
    }

    public static boolean compareTunerObjects(TunerObjectContainer tunerObjectContainer, TunerObjectContainer tunerObjectContainer2) {
        if (tunerObjectContainer == null || tunerObjectContainer2 == null) {
            return false;
        }
        if (tunerObjectContainer.type == tunerObjectContainer2.type) {
            switch (tunerObjectContainer.type) {
                case 3: {
                    Station station = tunerObjectContainer.getAMFMService();
                    Station station2 = tunerObjectContainer2.getAMFMService();
                    return AbstractListHandler.compareStation(station, station2);
                }
                case 4: {
                    CategoryInfo categoryInfo = tunerObjectContainer.getSDARSCategory();
                    CategoryInfo categoryInfo2 = tunerObjectContainer2.getSDARSCategory();
                    if (categoryInfo.CategoryNumber == categoryInfo2.CategoryNumber) {
                        return true;
                    }
                }
                break;
                case 5: {
                    StationInfo stationInfo = tunerObjectContainer.getSDARSService();
                    StationInfo stationInfo2 = tunerObjectContainer2.getSDARSService();
                    if (stationInfo.SID == stationInfo2.SID) {
                        return true;
                    }
                }
                break;
                case 2: {
                    EnsembleInfo ensembleInfo = tunerObjectContainer.getEnsemble();
                    EnsembleInfo ensembleInfo2 = tunerObjectContainer2.getEnsemble();
                    if (ensembleInfo.EnsID == ensembleInfo2.EnsID && ensembleInfo.EnsECC == ensembleInfo2.EnsECC) {
                        return true;
                    }
                }
                break;
                case 0: {
                    ServiceInfo serviceInfo = tunerObjectContainer.getDABService();
                    ServiceInfo serviceInfo2 = tunerObjectContainer2.getDABService();
                    if (serviceInfo.EnsID == serviceInfo2.EnsID && serviceInfo.EnsECC == serviceInfo2.EnsECC && serviceInfo.SID == serviceInfo2.SID) {
                        return true;
                    }
                }
                break;
                case 1: {
                    ComponentInfo componentInfo = tunerObjectContainer.getComponent();
                    ComponentInfo componentInfo2 = tunerObjectContainer2.getComponent();
                    if (componentInfo.EnsID == componentInfo2.EnsID && componentInfo.EnsECC == componentInfo2.EnsECC && componentInfo.SID == componentInfo2.SID && componentInfo.SCIDI == componentInfo2.SCIDI) {
                        return true;
                    }
                }
                break;
                default: {
                    return false;
                }
            }
        }
        return false;
    }

    public static boolean compareStation(Station station, Station station2) {
        if (station == null || station2 == null) {
            return false;
        }
        if (station.rds && station2.rds && !Utilities.isNAR()) {
            if (station.pi > 0) {
                if (station2.pi > 0) {
                    if (station.pi == station2.pi) {
                        return true;
                    }
                    return AbstractListHandler.checkRegionalisation(station, station2);
                }
                return false;
            }
            if (station2.pi > 0) {
                return false;
            }
        } else if (station.frequency == station2.frequency) {
            return true;
        }
        return false;
    }
}

