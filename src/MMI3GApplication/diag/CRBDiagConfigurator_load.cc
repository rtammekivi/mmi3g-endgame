/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .rodata=0x09a24bdc memcpy=0x08049910 sprintf=0x0804bf58 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CRBDiagConfigurator.h"
#include "diagConfigFile.h"
#include "diagConvert.h"

struct SRBDiagConnectionRecord {
    short m_source;
    unsigned short m_output;
    short m_target;
    unsigned short m_function;
    short m_channel;
};

struct SRBDiagTriggerRecord {
    short m_block;
    unsigned short m_function;
};

int CRBDiagConfigurator::load(FILE *file)
{
    if (!file) {
        char text[] = "Invalid pointer to configuration file!";
        error(text);
        return isValid();
    }
    unsigned short tag;
    if (!diagReadShort(&tag, file)) {
        char text[] = "can't read data from config file!";
        error(text);
        return isValid();
    }
    if (tag != TagConfiguration) {
        char text[] = "Invalid start of configuration found!";
        error(text);
        return isValid();
    }
    for (;;) {
        if (!diagReadShort(&tag, file)) {
            error("can't read data from config file!(2)");
            return isValid();
        }
        if (tag == TagConfigurationEnd)
            break;
        switch (tag) {
        case TagCalculate: {
            int values[2];
            char *name = 0;
            if (!fread(values, 4, 2, file))
                return readError(1);
            if (!diagReadString(&name, file))
                return readError(2);
            CRBDiagBlock *block = m_factory->createCalculate(values[0], values[1], name);
            m_blocks.append(block);
            break;
        }
        case TagCalculateRange: {
            int values[5];
            char *name = 0;
            if (!fread(values, 4, 5, file))
                return readError(4);
            if (!diagReadString(&name, file))
                return readError(5);
            CRBDiagBlock *block = m_factory->createCalculate(values[0], values[1], values[2], values[3], values[4], name);
            m_blocks.append(block);
            break;
        }
        case TagCollector: {
            char *name = 0;
            if (!diagReadString(&name, file))
                return readError(6);
            CRBDiagBlock *block = m_factory->createCollector(name);
            m_blocks.append(block);
            break;
        }
        case TagTextCollector: {
            char *text = 0;
            char *name = 0;
            if (!diagReadString(&text, file))
                return readError(7);
            if (!diagReadString(&name, file))
                return readError(8);
            CRBDiagBlock *block = m_factory->createCollector(text, name);
            m_blocks.append(block);
            break;
        }
        case TagConst: {
            int values[2];
            char *name = 0;
            if (!fread(values, 4, 2, file))
                return readError(9);
            if (!diagReadString(&name, file))
                return readError(10);
            CRBDiagBlock *block = m_factory->createConst(values[0], values[1], name);
            m_blocks.append(block);
            break;
        }
        case TagDebug: {
            char level;
            char *name = 0;
            if (!fread(&level, 1, 1, file))
                return readError(11);
            if (!diagReadString(&name, file))
                return readError(12);
            CRBDiagBlock *block = m_factory->createDebug(level, name);
            m_blocks.append(block);
            break;
        }
        case TagFormat: {
            int function;
            unsigned short count = 0;
            short *values = 0;
            char *name = 0;
            if (!fread(&function, 4, 1, file))
                return readError(13);
            if (!diagReadShorts(&values, &count, file))
                return readError(14);
            if (!diagReadString(&name, file))
                return readError(15);
            if (!count) {
                char text[512];
                sprintf(text, "read error in Block %s for param selector", name ? name : "Format");
                error(text);
                return isValid();
            }
            int *formats = new int[count];
            for (int i = 0; i < count; i++)
                formats[i] = values[i];
            CRBDiagBlock *block = m_factory->createFormat(function, count, formats, name);
            m_blocks.append(block);
            delete[] values;
            break;
        }
        case TagIOSub: {
            int values[4];
            char hasSecond;
            char *name = 0;
            if (!fread(values, 4, 4, file))
                return readError(16);
            if (!fread(&hasSecond, 1, 1, file))
                return readError(17);
            if (!diagReadString(&name, file))
                return readError(18);
            CRBDiagBlock *block = m_factory->createIOSub(values[0], values[1], values[2], values[3], hasSecond != 0, name);
            m_blocks.append(block);
            break;
        }
        case TagLength: {
            int length;
            char *name = 0;
            if (!fread(&length, 4, 1, file))
                return readError(19);
            if (!diagReadString(&name, file))
                return readError(20);
            CRBDiagBlock *block = m_factory->createLength(length, name);
            m_blocks.append(block);
            break;
        }
        case TagMessageInfo: {
            char *name = 0;
            if (!diagReadString(&name, file))
                return readError(49);
            CRBDiagBlock *block = m_factory->createMessageInfo(name);
            m_blocks.append(block);
            break;
        }
        case TagNextLayer: {
            char *processor = 0;
            char *name = 0;
            if (!diagReadString(&processor, file))
                return readError(21);
            if (!diagReadString(&name, file))
                return readError(22);
            CDiagNextLayer *next = 0;
            if (m_nextLayers)
                next = m_nextLayers->find(processor);
            if (!next) {
                char text[512];
                sprintf(text, "cannot find configuration for processor %s", processor);
                error(text);
                return isValid();
            }
            CRBDiagBlock *block = m_factory->createNextLayer(next, name);
            m_blocks.append(block);
            break;
        }
        case TagPass: {
            char *name = 0;
            if (!diagReadString(&name, file))
                return readError(23);
            CRBDiagBlock *block = m_factory->createPass(name);
            m_blocks.append(block);
            break;
        }
        case TagQueue: {
            char size;
            char *name = 0;
            if (!fread(&size, 1, 1, file))
                return readError(24);
            if (!diagReadString(&name, file))
                return readError(25);
            CRBDiagBlock *block = m_factory->createQueue(size, name);
            m_blocks.append(block);
            break;
        }
        case TagSelect: {
            int inputs[2];
            unsigned short count = 0;
            short *values = 0;
            short target;
            char *name = 0;
            if (!fread(inputs, 4, 2, file))
                return readError(26);
            if (!diagReadShorts(&values, &count, file))
                return readError(27);
            if (!fread(&target, 2, 1, file))
                return readError(28);
            if (!diagReadString(&name, file))
                return readError(29);
            int *selection = new int[count];
            for (int i = 0; i < count; i++)
                selection[i] = values[i];
            delete[] values;
            CRBDiagBlock *block = m_factory->createSelect(inputs[0], inputs[1], count, selection, target, name);
            m_blocks.append(block);
            break;
        }
        case TagServiceBlock: {
            char flags[2];
            char *name = 0;
            if (!fread(flags, 1, 2, file))
                return readError(30);
            if (!diagReadString(&name, file))
                return readError(31);
            CRBDiagBlock *block = m_factory->createService(flags[0] != 0, flags[1] != 0, name);
            m_blocks.append(block);
            break;
        }
        case TagTable: {
            short sizes[2];
            unsigned short count = 0;
            int *cells = 0;
            char *name = 0;
            if (!fread(sizes, 2, 2, file))
                return readError(32);
            if (!diagReadLongs(&cells, &count, file))
                return readError(33);
            if (!diagReadString(&name, file))
                return readError(34);
            CRBDiagBlock *block = m_factory->createTable(sizes[0], sizes[1], count, cells, name);
            m_blocks.append(block);
            break;
        }
        case TagComponent: {
            int values[2];
            char *name = 0;
            if (!fread(values, 4, 2, file))
                return readError(35);
            if (!diagReadString(&name, file))
                return readError(36);
            CRBDiagBlock *block = m_factory->createComponent(values[0], values[1], name);
            m_blocks.append(block);
            break;
        }
        case TagTimer: {
            char *name = 0;
            if (!diagReadString(&name, file))
                return readError(37);
            CRBDiagBlock *block = m_factory->createTimer(name);
            m_blocks.append(block);
            break;
        }
        case TagConnection: {
            SRBDiagConnectionRecord record;
            CDiagParameters *connectionValues = 0;
            CDiagParameters *values = 0;
            if (!fread(&record, 2, 5, file))
                return readError(38);
            CRBDiagBlock *&source = m_blocks[record.m_source];
            CRBDiagBlock *&target = m_blocks[record.m_target];
            m_factory->connect(source, record.m_output, target, record.m_function, record.m_channel, connectionValues,
                               values);
            break;
        }
        case TagValueConnection: {
            SRBDiagConnectionRecord record;
            int connectionValue;
            int value;
            char isOverride;
            char hasConnectionValue;
            char hasValue;
            CDiagParameters *connectionValues = 0;
            CDiagParameters *values = 0;
            if (!fread(&record, 2, 5, file))
                return readError(39);
            if (!fread(&connectionValue, 4, 1, file))
                return readError(40);
            if (!fread(&hasConnectionValue, 1, 1, file))
                return readError(41);
            if (!fread(&value, 4, 1, file))
                return readError(42);
            if (!fread(&hasValue, 1, 1, file))
                return readError(43);
            if (!fread(&isOverride, 1, 1, file))
                return readError(44);
            if (hasConnectionValue) {
                connectionValues = createParameters(0, isOverride != 0);
                diagAppend(connectionValue, 0, &connectionValues);
            }
            if (hasValue) {
                values = createParameters(0, 0);
                values->append(value);
            }
            CRBDiagBlock *&source = m_blocks[record.m_source];
            CRBDiagBlock *&target = m_blocks[record.m_target];
            m_factory->connect(source, record.m_output, target, record.m_function, record.m_channel, connectionValues,
                               values);
            break;
        }
        case TagService: {
            unsigned id;
            unsigned char size;
            SRBDiagTriggerRecord record;
            if (!fread(&id, 4, 1, file))
                return readError(45);
            if (!fread(&size, 1, 1, file))
                return readError(45);
            if (!fread(&record, 2, 2, file))
                return readError(46);
            CRBDiagBlock *&block = m_blocks[record.m_block];
            if (!m_factory->mapService(id, size, block, record.m_function)) {
                char text[512];
                sprintf(text, "cannot map service id 0x%X (size %d byte(s))", id, size);
                error(text);
                return isValid();
            }
            break;
        }
        case TagDefaultTrigger: {
            SRBDiagTriggerRecord record;
            if (!fread(&record, 2, 2, file))
                return readError(47);
            CRBDiagBlock *&block = m_blocks[record.m_block];
            if (!m_factory->setDefaultTrigger(block, record.m_function)) {
                error("cannot set default trigger (maybe you defined more than one?)");
                return isValid();
            }
            break;
        }
        case TagInitialTrigger: {
            SRBDiagTriggerRecord record;
            if (!fread(&record, 2, 2, file))
                return readError(48);
            CRBDiagBlock *&block = m_blocks[record.m_block];
            if (!m_factory->setInitialTrigger(block, record.m_function)) {
                error("cannot set initial trigger (maybe you defined more than one?)");
                return isValid();
            }
            break;
        }
        default: {
            char text[512];
            sprintf(text, "Invalid Block found: 0x%X = %s", tag,
                    tag == 0   ? "eParam"
                    : tag == 1 ? "eCfgList   "
                    : tag == 2 ? "eCfgListEnd"
                    : tag == 3 ? "eCfg       "
                    : tag == 4 ? "eCfgEnd    "
                    : tag == 5 ? "eFileEnd   "
                               : "invalid tag found!");
            error(text);
            return isValid();
        }
        }
    }
    return isValid();
}
