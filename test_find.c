
/*
This is just for testing the find function 
Which was fcked up by Claude*/


#include "datatypes.h"
#include<stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_write_image.h"

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int find(struct region *regions, int x)
{
    int root = x;
    while (regions[root].parent != root)
    {
        root = regions[root].parent;
    }
    return root;
}
void uniter(struct region *regions, int r1, int r2)
{
    r1=find(regions,r1); 
    r2=find(regions,r2); 
    if (r1 == r2)
    {
        return;
    }
    if (regions[r1].size < regions[r2].size)
    {
        int temp = r1;
        r1 = r2;
        r2 = temp;
    }
    regions[r2].parent = r1;
    int size1 = regions[r1].size;
    int size2 = regions[r2].size;
    regions[r1].r_mean = (regions[r1].r_mean * size1 +
                          regions[r2].r_mean * size2) /
                         (size1 + size2);

    regions[r1].g_mean = (regions[r1].g_mean * size1 +
                          regions[r2].g_mean * size2) /
                         (size1 + size2);

    regions[r1].b_mean = (regions[r1].b_mean * size1 +
                          regions[r2].b_mean * size2) /
                         (size1 + size2);
    regions[r1].size += regions[r2].size;
    return;
}
int main(){
int w, h, c;

    // Load image (FORCE RGB = 3 channels)
    unsigned char *original_data = stbi_load("mallet_3.png", &w, &h, &c, 3);
    if (!original_data)
    {
        printf("Failed to load image\n");
        return 1;
    }

    int out_w = 640, out_h = 640;

    // Temporary resized flat buffer
    unsigned char *resized_data = malloc(out_w * out_h * 3);

    // Resize
    stbir_resize_uint8(
        original_data, w, h, 0,
        resized_data, out_w, out_h, 0,
        3);

    unsigned char (*img)[out_w][3] = (unsigned char (*)[out_w][3])resized_data;
    int counter=0; 
    struct region *regions = (struct region *)(malloc(out_h * out_w * sizeof(struct region)));

    for (int y = 0; y < out_h; y++)
    {
        for (int x = 0; x < out_w; x++)
        {
            struct region t;
            t.parent = counter;
            t.r_mean = img[y][x][0];
            t.g_mean = img[y][x][1];
            t.b_mean = img[y][x][2];
            t.size = 1;
            regions[counter] = t;
            counter++;
        }
    }
    counter=0; 
    uniter(regions,0,1); 
    uniter(regions,1,2); 
    uniter(regions,3,4); 
    uniter(regions,1,4); 
    printf("%d \t",find(regions,0));
    printf("%d \t",find(regions,1)); 
    printf("%d\t",find(regions,2));
    printf("%d \t",find(regions,4));  
    printf("%d \t",find(regions,3));
    // for(int y=0;y<out_h;y++){
    //     for(int x=0;x<out_w;x++){
    //         printf("Pixel (%d,%d): R=%d G=%d B=%d\n", x, y, img[y][x][0], img[y][x][1], img[y][x][2]);
    //         int t=find(regions,counter); 
    //         printf("x: %d y: %d \n",t%out_w,t/out_w); 
    //         counter++;
    //     }
    // }
}
