// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc;

import java.io.IOException;
import java.util.StringTokenizer;
import java.io.Reader;
import java.io.BufferedReader;
import java.io.InputStream;
import java.io.InputStreamReader;

public class EventMappingProvider
{
    private static final String EVENT_SUBCATEGORY_MAPPING_FILE_NAME = "de/audi/tghu/info/app/tmc/resources/event_subcategory_mapping.csv";
    private static final String EVENT_ICON_MAPPING_FILE_NAME = "de/audi/tghu/info/app/tmc/resources/event_icon_mapping.csv";
    private static final int MAX_EVENT_CODE = 2500;
    private byte[] eventSubcategoryMapping;
    private byte[] eventIconMapping;
    
    public EventMappingProvider() {
        this.eventSubcategoryMapping = new byte[2500];
        this.eventIconMapping = new byte[2500];
    }
    
    public void printEventSubcategoryMapping() {
        System.out.println("Event-Subcategory Mapping: ");
        final int length = this.eventSubcategoryMapping.length;
        System.out.print("\n{ ");
        for (int i = 0; i < length; ++i) {
            System.out.print(this.eventSubcategoryMapping[i] + ", ");
        }
        System.out.println(" }");
    }
    
    public void printEventIconMapping() {
        System.out.println("Event-Icon Mapping: ");
        final int length = this.eventIconMapping.length;
        System.out.print("\n{ ");
        for (int i = 0; i < length; ++i) {
            System.out.print(this.eventIconMapping[i] + ", ");
        }
        System.out.println(" }");
    }
    
    public void createEventSubcategoryMappingFromFile() {
        final ClassLoader classLoader = this.getClass().getClassLoader();
        if (classLoader == null) {
            ClassLoader.getSystemClassLoader();
        }
        final InputStream inputStream = classLoader.getResourceAsStream("de/audi/tghu/info/app/tmc/resources/event_subcategory_mapping.csv");
        final BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(inputStream));
        String line;
        StringTokenizer stringTokenizer = null;
        byte b = 1;
        try {
            while ((line = bufferedReader.readLine()) != null) {
                stringTokenizer = new StringTokenizer(line, ";");
                if (stringTokenizer.hasMoreTokens()) {
                    stringTokenizer.nextToken();
                }
                while (stringTokenizer.hasMoreTokens()) {
                    try {
                        final short index = Short.parseShort(stringTokenizer.nextToken());
                        this.eventSubcategoryMapping[index] = b;
                    }
                    catch (final NumberFormatException ex) {
                        ex.printStackTrace();
                    }
                }
                ++b;
            }
        }
        catch (final IOException ex2) {
            ex2.printStackTrace();
        }
    }
    
    public void createEventIconMappingFromFile() {
        final ClassLoader classLoader = this.getClass().getClassLoader();
        if (classLoader == null) {
            ClassLoader.getSystemClassLoader();
        }
        final InputStream inputStream = classLoader.getResourceAsStream("de/audi/tghu/info/app/tmc/resources/event_icon_mapping.csv");
        final BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(inputStream));
        String line;
        StringTokenizer stringTokenizer = null;
        byte b = 1;
        try {
            while ((line = bufferedReader.readLine()) != null) {
                stringTokenizer = new StringTokenizer(line, ";");
                if (stringTokenizer.hasMoreTokens()) {
                    stringTokenizer.nextToken();
                }
                while (stringTokenizer.hasMoreTokens()) {
                    try {
                        final short index = Short.parseShort(stringTokenizer.nextToken());
                        this.eventIconMapping[index] = b;
                    }
                    catch (final NumberFormatException ex) {
                        ex.printStackTrace();
                    }
                }
                ++b;
            }
        }
        catch (final IOException ex2) {
            ex2.printStackTrace();
        }
    }
    
    public static void main(final String[] array) {
        final EventMappingProvider eventMappingProvider = new EventMappingProvider();
        eventMappingProvider.createEventSubcategoryMappingFromFile();
        eventMappingProvider.printEventSubcategoryMapping();
        eventMappingProvider.createEventIconMappingFromFile();
        eventMappingProvider.printEventIconMapping();
    }
}
