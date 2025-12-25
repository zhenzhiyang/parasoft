/*
 * (C) Copyright Parasoft Corporation 1998 - 2023.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Generated during instrumentation. DO NOT MODIFY. */
#include "asmtool_extraction_addresses.c"
/* ------------------------------------------------ */

extern void asmtool_DumpBlock(void);

void asmtool_DumpBlock() {
    size_t result, buffer_size;
    const char *from, *to;
    FILE* output;
    unsigned int address_counter = 0;
    result = 0;
    init_extraction_addresses();
    output = fopen(outputFile, "w+b");
    if (output) {
        for (; address_counter < num_addresses; ++address_counter) {
            from = (const char*)(extraction_start_addresses[address_counter]);
            to = (const char*)(extraction_end_addresses[address_counter]);
            if (from < to) {
                buffer_size = to - from;
                result = fwrite(from, 1, buffer_size, output);
                if (result != buffer_size) {
                    if (ferror(output)) {
                        perror("Following error occurred while trying to write the dump file");
                    } else {
                        printf("Unknown problem occurred while trying to write the dump file\n");
                    }
                }
            } else {
                printf("Error: target block extraction range is not correct\n");
                return;
            }
        }
        fclose(output);
    } else {
        perror("Following error occurred while trying to open the dump file for writing");
        return;
    }
}

#ifdef __cplusplus
}
#endif
