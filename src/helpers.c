#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <helpers.h>


unsigned char *extract_file_contents(const char *fp)
{
        FILE *f = fopen(fp, "rb");
        if (!f) {
                perror("ERROR: FAILED TO OPEN FILE");
                return NULL;
        }

        if (fseek(f, 0, SEEK_END) != 0) {
                fclose(f);
                return NULL;
        }

        long offset = ftell(f);
        if (offset < 0) {
                fclose(f);
                return NULL;
        }

        if (fseek(f, 0, SEEK_SET) != 0) {
                fclose(f);
                return NULL;
        }

        size_t size = (size_t)offset;
        if (size == SIZE_MAX) {
                fclose(f);
                return NULL;
        }

        unsigned char *buf = malloc(size + 1);
        if (!buf) {
                fclose(f);
                return NULL;
        }

        size_t elems_read = (size > 0) ? fread(buf, 1, size, f) : 0;
        int read_err = ferror(f);
        if (read_err || (elems_read != size)) {
                free(buf);
                fclose(f);
                return NULL;
        }
        
        fclose(f);
        buf[size] = '\0';
        return buf;
}
