// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.tvbroadcast.storage;

import de.audi.atip.storage.StorageUtils;
import java.util.Arrays;
import java.io.InputStream;
import java.io.DataInputStream;
import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.io.DataOutputStream;
import java.io.ByteArrayOutputStream;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.ValueMissingException;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import de.audi.tghu.media.app.tvbroadcast.TVLogger;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.MediaStorage;
import org.dsi.ifc.tvtuner.ServiceInfo;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;

public class TVStorage
{
    private static final int DUMMY_MARKER = -1;
    public static final int DEFAULT_ASPECT_RATIO = 6;
    public static final int DEFAULT_DIVERSITY = 1;
    public static final int DEFAULT_TELETEXT_ZOOM = 2;
    private static final int[] PATH_TV;
    private static final int[] ADDRESS_IMAGE_RATIO;
    private static final int[] ADDRESS_DIVERSITY;
    private static final int[] ADDRESS_TT_ZOOM;
    private static final int[] ADDRESS_ACTIVE_SERVICE;
    private static final int[] ADDRESS_MEMORY_LIST_NAMES;
    private static final int[] ADDRESS_MEMORY_LIST_IDS;
    private static final int[] ADDRESS_MEMORY_LIST_TVTYPES;
    private static final int[] ADDRESS_MEMORY_LIST_NORMAREAS;
    private final StorageManager storage;
    private final LogChannel lc;
    private ServiceInfo activeService;
    
    public TVStorage(final MediaStorage mediaStorage, final TVContent tvContent) {
        this(mediaStorage.getStorageManager(), tvContent.logger);
    }
    
    public TVStorage(final StorageManager storage, final TVLogger tvLogger) {
        this.storage = storage;
        this.lc = tvLogger.storage;
    }
    
    public void setTunedService(final ServiceInfo activeService) {
        this.lc.log(10000000, 132222, activeService);
        if (TVUtil.equals(this.activeService, activeService)) {
            return;
        }
        this.activeService = activeService;
        try {
            final byte[] bytes = this.toByteArray(activeService);
            this.storage.setByteArray(TVStorage.ADDRESS_ACTIVE_SERVICE, bytes);
        }
        catch (final Exception ex) {
            this.lc.log(10000, 132223, activeService, ex);
        }
    }
    
    public ServiceInfo getTunedService() {
        ServiceInfo serviceInfo = this.activeService;
        if (serviceInfo == null) {
            try {
                byte[] byArray = this.storage.getByteArray(ADDRESS_ACTIVE_SERVICE);
                serviceInfo = this.toServiceInfo(byArray);
            }
            catch (ValueMissingException valueMissingException) {
                this.lc.log(1000000, 132224);
            }
            catch (NodeNotFoundException nodeNotFoundException) {
                this.lc.log(1000000, 132225);
            }
            catch (Exception exception) {
                this.lc.log(10000, 132226, (Throwable)exception);
            }
        }
        this.lc.log(10000000, 132227, (Object)serviceInfo);
        return serviceInfo;
    }
    
    public ServiceInfo[] loadMemoryList() {
        this.lc.log(10000000, 132228);
        try {
            final String[] stringArray = this.storage.getStringArray(TVStorage.ADDRESS_MEMORY_LIST_NAMES);
            final long[] longArray = this.storage.getLongArray(TVStorage.ADDRESS_MEMORY_LIST_IDS);
            final int[] intArray = this.storage.getIntArray(TVStorage.ADDRESS_MEMORY_LIST_TVTYPES);
            final int[] intArray2 = this.storage.getIntArray(TVStorage.ADDRESS_MEMORY_LIST_NORMAREAS);
            final ServiceInfo[] array = new ServiceInfo[120];
            for (int i = 0; i < 120; ++i) {
                if (longArray[i] == -1L) {
                    array[i] = null;
                }
                else {
                    array[i] = new ServiceInfo(stringArray[i], longArray[i], intArray[i], intArray2[i]);
                }
            }
            if (this.lc.getCurrentLogThreshold() == 100000000) {
                this.logVeryDebug("loadMemoryList", array);
            }
            return array;
        }
        catch (final NullPointerException ex) {
            this.lc.log(10000000, 132229);
            return this.createEmptyMemoryList();
        }
        catch (final NodeNotFoundException ex2) {
            this.lc.log(10000000, 132229);
            return this.createEmptyMemoryList();
        }
        catch (final ValueMissingException ex3) {
            this.lc.log(10000000, 132229);
            return this.createEmptyMemoryList();
        }
        catch (final Exception ex4) {
            this.lc.log(10000, 132230, ex4);
            return this.createEmptyMemoryList();
        }
    }
    
    public void saveMemoryList(ServiceInfo[] serviceInfoArray) {
        this.lc.log(10000000, 132231, (long)serviceInfoArray.length);
        String[] stringArray = new String[120];
        long[] lArray = new long[120];
        int[] nArray = new int[120];
        int[] nArray2 = new int[120];
        for (int i = 0; i < 120; ++i) {
            ServiceInfo serviceInfo = serviceInfoArray[i];
            if (serviceInfo != null) {
                stringArray[i] = serviceInfo.name;
                lArray[i] = serviceInfo.id;
                nArray[i] = serviceInfo.tvtype;
                nArray2[i] = serviceInfo.normArea;
                continue;
            }
            stringArray[i] = null;
            lArray[i] = -1L;
            nArray[i] = -1;
            nArray2[i] = -1;
        }
        if (this.lc.getCurrentLogThreshold() == 100000000) {
            this.logVeryDebug("saveMemoryList", serviceInfoArray);
        }
        try {
            this.storage.setStringArray(ADDRESS_MEMORY_LIST_NAMES, stringArray);
            this.storage.setLongArray(ADDRESS_MEMORY_LIST_IDS, lArray);
            this.storage.setIntArray(ADDRESS_MEMORY_LIST_TVTYPES, nArray);
            this.storage.setIntArray(ADDRESS_MEMORY_LIST_NORMAREAS, nArray2);
        }
        catch (Exception exception) {
            this.lc.log(10000, 132232, (Throwable)exception);
        }
    }
    
    public void removeMemoryList() {
        this.lc.log(10000000, 132233);
        this.saveMemoryList(this.createEmptyMemoryList());
    }
    
    public void saveAspectRatio(final int n) {
        this.save(TVStorage.ADDRESS_IMAGE_RATIO, n, "saveAspectRatio");
    }
    
    public int loadAspectRatio() {
        return this.load(TVStorage.ADDRESS_IMAGE_RATIO, 6, "loadAspectRatio");
    }
    
    public void saveDiversity(final int n) {
        this.save(TVStorage.ADDRESS_DIVERSITY, n, "saveDiversity");
    }
    
    public int loadDiversity() {
        return this.load(TVStorage.ADDRESS_DIVERSITY, 1, "loadDiversity");
    }
    
    public void saveTeletextZoom(final int n) {
        this.save(TVStorage.ADDRESS_TT_ZOOM, n, "saveTeletextZoom");
    }
    
    public int loadTeletextZoom() {
        return this.load(TVStorage.ADDRESS_TT_ZOOM, 2, "loadTeletextZoom");
    }
    
    byte[] toByteArray(final ServiceInfo serviceInfo) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        dataOutputStream.writeLong(serviceInfo.id);
        dataOutputStream.writeInt(serviceInfo.tvtype);
        dataOutputStream.writeInt(serviceInfo.normArea);
        dataOutputStream.writeUTF(serviceInfo.name);
        dataOutputStream.close();
        return byteArrayOutputStream.toByteArray();
    }
    
    ServiceInfo toServiceInfo(byte[] byArray) throws IOException {
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        DataInputStream dataInputStream = new DataInputStream(byteArrayInputStream);
        ServiceInfo serviceInfo = new ServiceInfo();
        serviceInfo.id = dataInputStream.readLong();
        serviceInfo.tvtype = dataInputStream.readInt();
        serviceInfo.normArea = dataInputStream.readInt();
        serviceInfo.name = dataInputStream.readUTF();
        dataInputStream.close();
        return serviceInfo;
    }
    
    private ServiceInfo[] createEmptyMemoryList() {
        final ServiceInfo[] array = new ServiceInfo[120];
        Arrays.fill(array, null);
        return array;
    }
    
    private int load(final int[] array, final int n, final String s) {
        int int1 = n;
        try {
            int1 = this.storage.getInt(array);
            this.lc.log(10000000, 132234, s, int1);
        }
        catch (final ValueMissingException ex) {
            this.lc.log(1000000, 132235, s, int1);
        }
        catch (final NodeNotFoundException ex2) {
            this.lc.log(1000000, 132236, s, int1);
        }
        catch (final Exception ex3) {
            this.lc.log(10000, 132237, s, ex3);
        }
        return int1;
    }
    
    private void save(final int[] array, final int n, final String s) {
        this.lc.log(10000000, 132238, s, n);
        try {
            this.storage.setInt(array, n);
        }
        catch (final Exception ex) {
            this.lc.log(10000, 132239, s, n, ex);
        }
    }
    
    private void logVeryDebug(final String s, final ServiceInfo[] array) {
        final StringBuffer sb = new StringBuffer(1000);
        sb.append('\n');
        for (int i = 0; i < array.length; ++i) {
            final ServiceInfo serviceInfo = array[i];
            if (serviceInfo != null) {
                sb.append("\n[");
                sb.append(i);
                sb.append("] ");
                sb.append(serviceInfo);
            }
        }
        sb.append('\n');
        this.lc.log(100000000, "TVStorage.%1() %2", s, sb);
    }
    
    static {
        PATH_TV = StorageUtils.append(MediaStorage.ROOT_NODE_CONTENT, 5);
        ADDRESS_IMAGE_RATIO = StorageUtils.append(TVStorage.PATH_TV, 2);
        ADDRESS_DIVERSITY = StorageUtils.append(TVStorage.PATH_TV, 4);
        ADDRESS_TT_ZOOM = StorageUtils.append(TVStorage.PATH_TV, 5);
        ADDRESS_ACTIVE_SERVICE = StorageUtils.append(TVStorage.PATH_TV, 6);
        ADDRESS_MEMORY_LIST_NAMES = StorageUtils.append(TVStorage.PATH_TV, 200);
        ADDRESS_MEMORY_LIST_IDS = StorageUtils.append(TVStorage.PATH_TV, 201);
        ADDRESS_MEMORY_LIST_TVTYPES = StorageUtils.append(TVStorage.PATH_TV, 202);
        ADDRESS_MEMORY_LIST_NORMAREAS = StorageUtils.append(TVStorage.PATH_TV, 203);
    }
}
