// filter.c
/*
in ..\..\tests>
Compile line:
gcc ..\mine\filter.c o\basics.o o\img_manage.o -o filter.exe
in ..\..\tests\o>
Compile line:
gcc ..\..\mine\filter.c basics.o img_manage.o -o filter.o
*/

#include "img_manage.h"
#include "basics.h"
#include "filter.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

char *create_newname(char *old) {
    const char *suffix = "_filtre.png";
    const char *dot = strrchr(old, '.');
    //
    size_t base_len = (dot != NULL) ? (size_t)(dot - old) : strlen(old);
    size_t total = base_len + strlen(suffix) + 1;
    //
    char *new = malloc(total);
    if (new == NULL) {
        return NULL;
    }
    //
    memcpy(new, old, base_len);
    memcpy(new + base_len, suffix, strlen(suffix) + 1);
    //
    return new;
}

void apply_pixel(img* base, img* out, float* mat[3], int x, int y){
    int p = ind(x, y, base->width);
    //
    for (int k = 0; k < 3; k++) {
        float sum = 0.0f;
        //
        for (int j = -1; j <= 1; j++) {
            for (int i = -1; i <= 1; i++) {
                int nx = x + i;
                int ny = y + j;
                //
                int q = ind(nx, ny, base->width);
                float weight = mat[j + 1][i + 1];
                //
                sum += weight * base->tab[q * base->channels + k];
            }
        }
        out->tab[p * out->channels + k] = clamp255(sum);
    }
}

void filter_image(img* base, img* out, float* mat[3]){
    for(int x = 1; x < base->width - 1; x ++){
        for(int y = 1; y < base->height - 1; y ++){
            apply_pixel(base, out, mat, x, y);
        }
    }
}

img* filter(img* input, int type){
    /*
    Used to filter the image with a given type
    Can be used in other C files
    */
    float** conv_mat = malloc(3 * sizeof(float*));
    for(int i = 0; i < 3; i ++){
        conv_mat[i] = malloc(3 * sizeof(float));
    }
    // choose the filter type
    if (type == 0){
        float temp[3][3] = 
        {
            {1/16., 2/16., 1/16.},
            {2/16., 4/16., 2/16.},
            {1/16., 2/16., 1/16.}
        };
        for(int i = 0; i < 3; i ++){
            for(int j = 0; j < 3; j ++){
                conv_mat[i][j] = temp[i][j];
            }
        }
    } else if (type == 1){
        float temp[3][3] = 
        {
            {0, -1, 0},
            {-1, 5, -1},
            {0, -1, 0}
        };
        for(int i = 0; i < 3; i ++){
            for(int j = 0; j < 3; j ++){
                conv_mat[i][j] = temp[i][j];
            }
        }
    } else {assert(1 && "Filter type from 0 to 1");}
    // filter
    img* out = copy(input);
    filter_image(input, out, conv_mat);
    // free
    for (int i = 0; i < 3; i ++){
        free(conv_mat[i]);
    }
    free(conv_mat);
    return out;
}

int main(int argc, char* argv[]){
    assert(argc == 3 && "Invalid input: fichier.png/jpg type");
    char* base_name = argv[1];
    int type = atoi(argv[2]);
    //
    img* base = img_open(base_name);
    //
    char * base_namev2 = malloc((strlen(base_name) - 4) * sizeof(char));
    for(int i = 0; i < strlen(base_name) - 4; i ++){
        base_namev2[i] = base_name[i];
    }
    char* new_name = create_newname(base_namev2);
    free(base_namev2);
    printf("newname\n");
    //
    img* out = filter(base, type);
    printf("filter\n");
    //
    savesupr_img(out, new_name);
    printf("save\n");
    //
    free_img(base);
    free_img(out);
    free(new_name);
    printf("free\n");
}