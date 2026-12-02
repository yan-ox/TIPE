#include "..//img_manage.h"
#include "..//basics.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

void print_mat_int(int** mat, int n, int m);
void free_mat_float(float** mat, int n);
void free_mat_int(int** mat, int n);

void apply_pixel(img* base, img* out, float mat[3][3], int x, int y);
void filter_image(img* base, img* out, float mat[3][3]);
char* create_newname(char* old);

char *create_newname(char *old) {
    const char *suffix = "_filtre.png";
    const char *dot = strrchr(old, '.');

    size_t base_len = (dot != NULL) ? (size_t)(dot - old) : strlen(old);
    size_t total = base_len + strlen(suffix) + 1;

    char *new = malloc(total);
    if (new == NULL) {
        return NULL;
    }

    memcpy(new, old, base_len);
    memcpy(new + base_len, suffix, strlen(suffix) + 1);

    return new;
}

void print_mat_int(int** mat, int n, int m){
    printf("{");
    for(int i = 0; i < n; i ++){
        printf("[");
        for(int j = 0; j < m; j ++){
            if(j + 1 == m){
                printf("%.d", mat[i][j]);
            } else {
                printf("%.d, ", mat[i][j]);
            }
        }
        if(i + 1 == n){
            printf("];\n");
        } else {
            printf("]");
        }
    }
    printf("}\n");
}

void free_mat_float(float** mat, int n){
    for(int i = 0; i < n; i ++){
        free(mat[i]);
    }
    free(mat);
}

void free_mat_int(int** mat, int n){
    for(int i = 0; i < n; i ++){
        free(mat[i]);
    }
    free(mat);
}

int clamp255(float v) {
    if (v < 0.0f) return 0;
    if (v > 255.0f) return 255;
    return (int)(v + 0.5f); // round to nearest
}

void apply_pixel(img* base, img* out, float mat[3][3], int x, int y){
    int p = ind(x, y, base->width);

    for (int k = 0; k < 3; k++) {
        float sum = 0.0f;

        for (int j = -1; j <= 1; j++) {
            for (int i = -1; i <= 1; i++) {
                int nx = x + i;
                int ny = y + j;

                int q = ind(nx, ny, base->width);
                float weight = mat[j + 1][i + 1];

                sum += weight * base->tab[q * base->channels + k];
            }
        }
        //printf("x: %d, y: %d, p + k: %d\nk: %d, value: %d\n", x, y, p+k, k, clamp255(sum));
        out->tab[p * out->channels + k] = clamp255(sum);
        //assert(x <= 3);
    }
}

void filter_image(img* base, img* out, float mat[3][3]){
    printf("base->width: %d, base->height: %d, ", base->width, base->height);
    printf("out->width: %d, out->height: %d\n", out->width, out->height);
    //assert(false);
    int cpt = 0;
    for(int x = 1; x < base->width - 1; x ++){
        for(int y = 1; y < base->height - 1; y ++){
            apply_pixel(base, out, mat, x, y);
            cpt ++;
        }
    }
    int peri = 2 * base->height + 2 * base->width - 4;
    int taille = base->width * base->height;
    printf("taille: %d, cpt: %d, peri: %d, meant: %d\n", taille, cpt, peri, taille - peri);
}

img* copy(img* image){
    /*Copy image
    */
    img* output = malloc(sizeof(img));  //New image initialisation
    output->width = image->width;
    output->height= image->height;
    output->channels = image->channels;
    size_t img_size = image->width * image->height * image->channels;
    output->tab = malloc(img_size * sizeof(unsigned char));
    //
    for (size_t i = 0; i < img_size; i ++){
        //Calculates the coordinates
        output->tab[i] = image->tab[i];
    }
    //
    return output;
}

int main(int argc, char* argv[]){
    float mat_test[3][3] = 
    {
        {1/16., 2/16., 1/16.},
        {2/16., 4/16., 2/16.},
        {1/16., 2/16., 1/16.}
    };
    assert(argc == 2 && "Invalid input: fichier.png/jpg");
    char* base_name = argv[1];
    //
    img* base = img_open(base_name);
    //
    // test
    /*
    img* img5x5 = malloc(sizeof(img));
    img5x5->channels = 3;
    img5x5->height = 5;
    img5x5->width = 5;
    int size = img5x5->width * img5x5->height;
    img5x5->tab = malloc(img5x5->channels * size * sizeof(unsigned char));
    for(int i = 0; i < size; i ++){
        for(int k = 0; k < img5x5->channels; k ++){
            img5x5->tab[i * img5x5->channels + k] = clamp255(255 / (k + 1));
        }
    }
    img* test_copy = copy(img5x5);
    savesupr_img(img5x5, "test.png");
    printf("base_save\n");
    filter_image(img5x5, test_copy, mat_test);
    savesupr_img(test_copy, "test_filtre.png");
    //assert(false);
    */
    //
    printf("base->width: %d, base->height: %d\n", base->width, base->height);
    //
    char * base_namev2 = malloc((strlen(base_name) - 4) * sizeof(char));
    for(int i = 0; i < strlen(base_name) - 4; i ++){
        base_namev2[i] = base_name[i];
    }
    char* new_name = create_newname(base_namev2);
    free(base_namev2);
    printf("newname\n");
    //
    img* out = copy(base);
    //
    filter_image(base, out, mat_test);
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