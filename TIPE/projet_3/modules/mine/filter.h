// filter.h 

#ifndef _FILTER_H
#define _FILTER_H

void apply_pixel(img* base, img* out, float* mat[3], int x, int y); //works
void filter_image(img* base, img* out, float* mat[3]); //works
char* create_newname_f(char* old); //works
img* filter(img* input, int type); //works
#endif