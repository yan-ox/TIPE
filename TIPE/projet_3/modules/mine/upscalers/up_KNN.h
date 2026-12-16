// up_KNN.h 

#ifndef _UP_KNN_H
#define _UP_KNN_H

#include <stddef.h>

void KNN(img* base, img* out, size_t i, int k, float coef); //works
int* create_nearest(int width, int height, int max_rad, int* coord, int k); //works
void full_apply(img* base, img* out, int k, float coef); //works
char* create_newname_k(char* old, float coef, int k); //works
img* upscale_KNN(img* input, int k, float coef); //works
#endif