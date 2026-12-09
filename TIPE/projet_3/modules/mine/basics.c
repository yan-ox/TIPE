// basics.c
/*
in ..\tests\o>
Compile line:
gcc ..\..\mine\basics.c img_manage.o -c -o basics.o
*/

#include "img_manage.h"
#include "basics.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


char* add_string(char* a, char* b){
    /*Concatenate two strings, the returning value is stocked in the pile*/
    int na = strlen(a);
    int nb = strlen(b);
    char *result = malloc((na + nb + 1)*sizeof(char));
    for (int i = 0; i < na; i++){       // Concatenates the first string
        result[i] = a[i];
    }
    for (int i = na; i < na + nb; i++){ // Concatenates the second string
        result[i] = b[i-na];
    }
    result[na + nb] = '\0';
    return result;
}

float dist(int x1, int y1, int x2, int y2){
    /*Calculates the distance between 2 points (x1, y1), (x2, y2)
    they both are integers since we are on matrix
    */ 
    return sqrtf((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

void coor(int i, int width, int point[2]){
    /*Gives the coordinates associated with an index and the size of a matrix*/
    point[0] = i % width;
    point[1] = i / width;
}

int ind(int x, int y, int width){
    /*Gives the index associated with coordinates of a matrix*/
    return y * width + x;
}

int minf(float* arr, int n){
    /*Returns the index of the minimum value of arr*/
    float mini = arr[0];
    int id = 0;
    for (int i = 1; i < n; i ++){
        if (arr[i] < mini){
            mini = arr[i];
            id = i;
        }
    }
    return id;
}

int maxf(float* arr, int n){
    /*Returns the index of the minimum value of arr*/
    float maxi = arr[0];
    int id = 0;
    for (int i = 1; i < n; i ++){
        if (arr[i] > maxi){
            maxi = arr[i];
            id = i;
        }
    }
    return id;
}

int rgb_to_hex(int* RGB){
    /*Converts RGB into hexadecimal*/
    return (RGB[0]<<16) | (RGB[1]<<8) | RGB[2];
}

void hex_to_rgb(int* RGB, int hex){
    /*Converts hexadecimal into RGB*/
    RGB[0] = ((hex >> 16) & 0xFF) / 255.0;  // Extract the RR byte
    RGB[1] = ((hex >> 8) & 0xFF) / 255.0;   // Extract the GG byte
    RGB[2] = ((hex) & 0xFF) / 255.0;        // Extract the BB byte
}

int clamp255(float v) {
    if (v < 0.0f) return 0;
    if (v > 255.0f) return 255;
    return (int)(v + 0.5f); // round to nearest
}

// Prints

void print_pixel(img* im, int i){
    printf("RGB: (%d, %d, %d)\n", im->tab[i], im->tab[i+1], im->tab[i+2]);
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

void print_mat_float(float** mat, int n, int m){
    printf("{");
    for(int i = 0; i < n; i ++){
        printf("[");
        for(int j = 0; j < m; j ++){
            if(j + 1 == m){
                printf("%.2f", mat[i][j]);
            } else {
                printf("%.2f, ", mat[i][j]);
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

// Frees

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