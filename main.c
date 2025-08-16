#include <stdio.h>
#include <stdlib.h>

extern void sort_asm(int* arr, int size);

typedef struct {
    int* data;
    int size;
} arr_struct;

arr_struct read_from_file(char* file_name) {
    FILE *file = fopen(file_name, "r");
    if(file == NULL) {
        printf("some error in opening file(read)\n");
        exit(1);
    }

    char* buffer = (char*) calloc(1024, sizeof(char));
    int* buffer_arr = (int*) calloc(1024, sizeof(int));
    int counter = 0;

    while(fgets(buffer, 1024, file)) {
        buffer_arr[counter] = atoi(buffer);
        counter++;
    }

    int* arr = (int*) calloc(counter, sizeof(int));
    for(int i=0; i < counter; i++) {
        arr[i] = buffer_arr[i];
    }

    free(buffer);
    free(buffer_arr);

    arr_struct temp;
    temp.size = counter;
    temp.data = arr;

    return temp;
}

void write_to_file(char* file_name, arr_struct arr) {
    FILE *file = fopen(file_name, "w");
    if(file == NULL) {
        printf("some error in opening file(write)\n");
        exit(1);
    }

    for(int i=0; i < arr.size; i++) {
        fprintf(file, "%i\n", arr.data[i]);
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    arr_struct arr = read_from_file(argv[1]);
    sort_asm(arr.data, arr.size);
    write_to_file(argv[2], arr);

    free(arr.data);
}