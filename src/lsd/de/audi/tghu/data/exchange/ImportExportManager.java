// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.data.exchange;

import de.audi.tghu.data.csv.CSVWriter;
import de.audi.tghu.data.csv.CSVReader;
import de.audi.atip.util.SimpleIntObjectMap;
import java.io.File;
import de.audi.atip.log.LogChannel;
import java.util.ArrayList;

public class ImportExportManager
{
    private final ArrayList serviceList;
    private final LogChannel lc;
    
    public ImportExportManager(final LogChannel lc) {
        this.serviceList = new ArrayList();
        this.lc = lc;
    }
    
    public void addService(final DataImportExport dataImportExport) {
        this.lc.log(10000000, 2032049, dataImportExport, dataImportExport.getApplicationID());
        this.serviceList.add(dataImportExport);
    }
    
    public void removeService(final DataImportExport dataImportExport) {
        this.lc.log(10000000, 2032050, dataImportExport.getApplicationID());
        this.serviceList.remove(dataImportExport);
    }
    
    public boolean importFromCSV(final File file) {
        this.lc.log(10000000, 2032051, file);
        try {
            final SimpleIntObjectMap simpleIntObjectMap = new SimpleIntObjectMap(20);
            this.lc.log(10000000, 2032052);
            final CSVReader csvReader = new CSVReader(file);
            String[] line;
            while ((line = csvReader.readLine()) != null) {
                try {
                    final ExchangeRecord exchangeRecord = new ExchangeRecord(line);
                    ExchangeData o = (ExchangeData)simpleIntObjectMap.get(exchangeRecord.app);
                    if (o == null) {
                        o = new ExchangeData(exchangeRecord.app);
                        simpleIntObjectMap.add(exchangeRecord.app, o);
                    }
                    o.add(exchangeRecord);
                }
                catch (final Exception ex) {
                    this.lc.log(10000, 2032053, this.toString(line), ex);
                }
            }
            this.lc.log(10000000, 2032054);
            boolean b = true;
            int i = 0;
            int n = this.serviceList.size();
            for (; i < n; ++i) {
                final DataImportExport dataImportExport = (DataImportExport)this.serviceList.get(i);
                final int applicationID = dataImportExport.getApplicationID();
                final ExchangeData exchangeData = (ExchangeData)simpleIntObjectMap.get(applicationID);
                if (exchangeData == null) {
                    this.lc.log(1000000, 2032055, applicationID);
                }
                else {
                    this.lc.log(10000000, 2032056, exchangeData.size(), applicationID);
                    final boolean importData = dataImportExport.importData(exchangeData);
                    b = (b && importData);
                }
            }
            this.lc.log(10000000, 2032057);
            return b;
        }
        catch (final Exception ex2) {
            this.lc.log(10000, 2032058, file, ex2);
            return false;
        }
    }
    
    public boolean exportToCSV(final File file) {
        this.lc.log(10000000, 2032059, file);
        try {
            final CSVWriter csvWriter = new CSVWriter(file);
            final ExchangeData[] array = new ExchangeData[this.serviceList.size()];
            for (int i = 0; i < array.length; ++i) {
                final DataImportExport dataImportExport = (DataImportExport)this.serviceList.get(i);
                array[i] = new ExchangeData(dataImportExport.getApplicationID());
                this.lc.log(10000000, 2032060, array[i].app);
                dataImportExport.exportData(array[i]);
            }
            for (int j = 0; j < array.length; ++j) {
                final ExchangeRecord[] sortedRecords = array[j].getSortedRecords();
                this.lc.log(10000000, 2032061, sortedRecords.length, array[j].app);
                for (int k = 0; k < sortedRecords.length; ++k) {
                    csvWriter.writeLine(sortedRecords[k].toCSV());
                }
            }
            csvWriter.close();
            this.lc.log(10000000, 2032062);
            return true;
        }
        catch (final Exception ex) {
            this.lc.log(10000, 2032063, file, ex);
            return false;
        }
    }
    
    private String toString(final Object[] array) {
        if (array == null) {
            return "null";
        }
        final StringBuffer sb = new StringBuffer();
        for (int i = 0; i < array.length; ++i) {
            sb.append(',');
            sb.append(array[i]);
        }
        return sb.substring(1);
    }
}
