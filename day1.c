#include <stdio.h>
#include <stdlib.h>
#include <sys/select.h>

#define INPUT_LENTH 2010
#define DICT_SIZE 2010

typedef struct {
    int keys[DICT_SIZE];
    int values[DICT_SIZE];
    int size;
} dict;

void insert_el(dict* d, int key)
{
    for (int i = 0; i < d->size; i++) {
        if (d->keys[i] == key) {
            d->values[i]++;
            return;
        }
    }

    if (d->size < DICT_SIZE) {
        d->keys[d->size] = key;
        d->values[d->size] = 1;
        d->size++;
    }
}

void print_dict(dict* d)
{
    printf("{\n");
    for (int i = 0; i < d->size; i++) {
        printf("%d: %d,\n", d->keys[i], d->values[i]);
    }

    printf("}\n");
}

void read_input(char* file_name, int numbers[])
{
    FILE* fptr;
    char buffer[7];
    fptr = fopen(file_name, "r");

    if (fptr == NULL) {
        printf("Error opening the file\n");
        return;
    }
    int numb;
    int i = 0;
    while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
        numb = atoi(buffer);
        numbers[i] = numb;
        i++;
    }
}

void swap(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selection_sort(dict* d1, int len_array)
{
    for (int i = 0; i < len_array; i++) {

        int max = d1->values[i];
        int pos_max = i;
        for (int j = i; j < d1->size; j++) {
            if (d1->values[j] > max) {
                max = d1->values[j];
                pos_max = j;
            }
        }
        swap(&d1->values[i], &d1->values[pos_max]);
        swap(&d1->keys[i], &d1->keys[pos_max]);
    }
}

int main()
{
    int numbers[INPUT_LENTH];
    char* input_file_name = "day1_input.txt";
    read_input(input_file_name, numbers);

    dict d1;
    for (int i = 0; i < INPUT_LENTH; i++) {
        insert_el(&d1, numbers[i]);
    }
    print_dict(&d1);
    selection_sort(&d1, INPUT_LENTH);

    int result = 1;
    for (int i = 0; i < 3; i++) {
        printf("%d->%d\n", d1.keys[i], d1.values[i]);
        result *= d1.keys[i];
    }

    int result_part2 = 1;
    for (int i = d1.size - 1; i > d1.size - 4; i--) {
        result_part2 *= d1.keys[i];
    }

    printf("Result: %d\n", result);
    printf("Result part2: %d\n", result_part2);

    return 0;
}
