/* cflags: -gcc=2.95 -qnx -O1 -fno-delayed-branch */
#include "qdb_client.h"

int qdb_printmsg(FILE *fp, qdb_result_t *res, int format)
{
    int rows, cols, r, c;
    void *cell;
    const char *sep;

    if ((rows = qdb_rows(res)) == -1 || (cols = qdb_columns(res)) == -1)
        return -1;
    if (rows == 0 || cols == 0)
        return 0;
    switch (format) {
    case 0:
        fprintf(fp, "Rows: %d  Cols: %d\n", rows, cols);
        if (qdb_getresultinfo(res, 2) > 0) {
            fprintf(fp, "Names:\t");
            for (c = 0; c < cols; c++)
                fprintf(fp, "+%s", qdb_column_name(res, c));
            fprintf(fp, "+\n");
        }
        for (r = 0; r < rows; r++) {
            fprintf(fp, "%05d:\t", r);
            for (c = 0; c < cols; c++) {
                cell = qdb_cell(res, r, c);
                switch (qdb_cell_type(res, r, c)) {
                case QDB_NULL:
                    fprintf(fp, "|[NULL]");
                    break;
                case 1:
                    fprintf(fp, "|%lld", *(long long *)cell);
                    break;
                case 2:
                    fprintf(fp, "|%f", *(double *)cell);
                    break;
                case 3:
                    fprintf(fp, "|%s", (char *)cell);
                    break;
                case QDB_BLOB:
                    fprintf(fp, "|[BLOBDATA]");
                    break;
                default:
                    fprintf(fp, "|[UNKNOWN]");
                    break;
                }
            }
            fprintf(fp, "|\n");
        }
        break;
    case 1:
    case 3:
        fprintf(fp, "<table%s>\n", format == 1 ? " border=1" : " border wide");
        if (qdb_getresultinfo(res, 2) > 0) {
            fprintf(fp, "\t<tr>\n");
            for (c = 0; c < cols; c++) {
                switch (qdb_cell_type(res, 0, c)) {
                case QDB_NULL:
                    fprintf(fp, "\t\t<th>%s (null)</th>\n", qdb_column_name(res, c));
                    break;
                case 1:
                    fprintf(fp, "\t\t<th>%s (int)</th>\n", qdb_column_name(res, c));
                    break;
                case 2:
                    fprintf(fp, "\t\t<th>%s (real)</th>\n", qdb_column_name(res, c));
                    break;
                case 3:
                    fprintf(fp, "\t\t<th>%s (text)</th>\n", qdb_column_name(res, c));
                    break;
                case QDB_BLOB:
                    fprintf(fp, "\t\t<th>%s (blob)</th>\n", qdb_column_name(res, c));
                    break;
                default:
                    fprintf(fp, "\t\t<th>%s (unsupported)</th>\n", qdb_column_name(res, c));
                    break;
                }
            }
            fprintf(fp, "\t</tr>\n");
        }
        for (r = 0; r < rows; r++) {
            fprintf(fp, "\t<tr>\n");
            for (c = 0; c < cols; c++) {
                fprintf(fp, "\t\t<td>");
                cell = qdb_cell(res, r, c);
                switch (qdb_cell_type(res, r, c)) {
                case QDB_NULL:
                    fprintf(fp, "[NULL]");
                    break;
                case 1:
                    fprintf(fp, "%lld", *(long long *)cell);
                    break;
                case 2:
                    fprintf(fp, "%f", *(double *)cell);
                    break;
                case 3:
                    fprintf(fp, qdb_fmt_s, (char *)cell);
                    break;
                case QDB_BLOB:
                    fprintf(fp, "[BLOBDATA]");
                    break;
                default:
                    fprintf(fp, "[UNKNOWN]");
                    break;
                }
                fprintf(fp, "</td>\n");
            }
            fprintf(fp, "\t</tr>\n");
        }
        fprintf(fp, "</table>\n");
        break;
    case 4:
        for (r = 0; r < rows; r++) {
            for (c = 0; c < cols; c++) {
                sep = c != cols - 1 ? "\t" : "\n";
                cell = qdb_cell(res, r, c);
                switch (qdb_cell_type(res, r, c)) {
                case QDB_NULL:
                    fprintf(fp, "[NULL]%s", sep);
                    break;
                case 1:
                    fprintf(fp, "%lld%s", *(long long *)cell, sep);
                    break;
                case 2:
                    fprintf(fp, "%f%s", *(double *)cell, sep);
                    break;
                case 3:
                    fprintf(fp, "%s%s", (char *)cell, sep);
                    break;
                case QDB_BLOB:
                    fprintf(fp, "[BLOBDATA]%s", sep);
                    break;
                }
            }
        }
        break;
    default:
        errno = EINVAL;
        return -1;
    }
    return rows;
}
