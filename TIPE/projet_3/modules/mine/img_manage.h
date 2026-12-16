// img_manage.h 

#ifndef _IMG_MANAGE
#define _IMG_MANAGE_H

typedef struct {
    unsigned char* tab;
    int width, height, channels;
} img;

img* img_open(char* name); 
img* filled_expand(img* image, int nwidth);
img* empty_expand(img* image, int nwidth);
img* copy(img* image);
void savesupr_img(img* image, char* name);
void print_img(img* image);
void print_pixel(img* im, int i);
void free_img(img* image); 
#endif