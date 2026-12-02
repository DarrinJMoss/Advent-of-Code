#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <ctype.h>

#include "utils.h"

#define MAX_NUM 999

#define NUMBER_OF_LARGEST   3
#define NUMBER_OF_SMALLEST  3

typedef struct {
    uint16_t idx;
    uint16_t val;
} IdEntry;


int main(int argc, char *argv[]) {

    assert(argc > 1);

    FILE* f = fopen(argv[1], "rb");
    if (f == NULL) {
        return 1;
    }

    uint16_t ids[MAX_NUM] = {0};

    uint16_t small_search_list[MAX_NUM] = {0};
    uint16_t small_search_cursor        = 0;

    IdEntry largest_list[NUMBER_OF_LARGEST] = {0};


    // GET LARGEST NUMBER ****************************************************************
    uint16_t current_num = 0;
    for (;;) {

        int next_char = fgetc(f);
        
        if (next_char == '\n' || next_char == EOF) {
            if (ids[current_num] == 0) {
                small_search_list[small_search_cursor] = current_num;
                small_search_cursor++;
            }

            ids[current_num] += 1;

            for (int i = 0; i < NUMBER_OF_LARGEST; i++) {

                if (ids[current_num] > largest_list[i].val) {

                    if (largest_list[i].idx != current_num) {

                        for (int j = NUMBER_OF_LARGEST - 1; j > i; j--) {
                            largest_list[j] = largest_list[j - 1];
                        }

                        largest_list[i].idx = current_num;
                    }

                    largest_list[i].val = ids[current_num];

                    break;
                }
            }

            current_num = 0;

            if (next_char == EOF) {
                break;
            }

        }
        else if (isdigit(next_char)) {
            current_num *= 10;
            current_num += next_char & 0b01111;
        }

    }

    fclose(f);

    // GET SMALLEST NUMBER ****************************************************************
    IdEntry smallest_list[NUMBER_OF_SMALLEST] = {0};
    for (;;) {
        if (small_search_cursor == 0xFFFF) {
            break;
        }

        for (int i = 0; i < NUMBER_OF_SMALLEST; i++) {
            uint16_t this_idx = small_search_list[small_search_cursor];
            uint16_t this_val = ids[small_search_list[small_search_cursor]];

            if (smallest_list[i].val == 0) {
                smallest_list[i].val = this_val;
                smallest_list[i].idx = this_idx;
                break;
            }

            if (smallest_list[i].val > this_val) {
                for (int j = NUMBER_OF_SMALLEST - 1; j > i; j--) {
                    smallest_list[j] = smallest_list[j - 1];
                }
                smallest_list[i].val = this_val;
                smallest_list[i].idx = this_idx;

                break;
            }
        }

        small_search_cursor--;
    }

    unsigned int largest_multiplied = 1;
    for (int i = 0; i < NUMBER_OF_LARGEST; i++) {
        printf("Largest[%d]: IDX = %u, VAL = %u\n", i, largest_list[i].idx, largest_list[i].val);
        largest_multiplied *= largest_list[i].idx;
    }

    printf("The three multiplied: %u\n", largest_multiplied);

    unsigned int smallest_multiplied = 1;
    for (int i = 0; i < NUMBER_OF_LARGEST; i++) {
        printf("Smallest[%d]: IDX = %u, VAL = %u\n", i, smallest_list[i].idx, smallest_list[i].val);
        smallest_multiplied *= smallest_list[i].idx;
    }

    printf("The three multiplied: %u\n", smallest_multiplied);

    return 0;
}