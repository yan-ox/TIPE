//main.c
/*
in ..\..\tests>
Compile line:
gcc ..\mine\main.c o\basics.o o\img_manage.o o\img_manage.o o\KNN.o -o main.exe
gcc ..\mine\main.c ..\mine\basics.c ..\mine\img_manage.c ..\mine\img_manage.c ..\mine\upscalers\up_KNN.c
*/

#include "img_manage.h"
#include "basics.h"
#include "filter.h"
#include "upscalers\up_KNN.h"

#include <stdlib.h>
#include <assert.h>

int main(int argc, char* argv[]){
    assert(argc == 4 && "Invalid input: file.png/jpg coef k");
    char* base_name = argv[1];
    float coef = atof(argv[2]);
    int k = atoi(argv[3]);
    //int f = atoi(argv[4]);
    img* base = img_open(base_name);
    img* filter1 = filter(base, 1);
    img* up = upscale_KNN(filter1, k, coef);
    img* filter2 = filter(up, 0);
    savesupr_img(filter2, "test_f.png");
    free_img(base);
    free_img(filter1);
    free_img(filter2);
    free_img(up);
}