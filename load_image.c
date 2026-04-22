#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_write_image.h"

#define max(a,b) (((a) > (b)) ? (a) : (b))
#define min(a,b) (((a) < (b)) ? (a) : (b))
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "datatypes.h"
// Claude's code I don't trust this
// CLAUDE MADARCHOD
int cmp_p_error(const void *a, const void *b) {
    return ((struct p_error *)a)->error - ((struct p_error *)b)->error;
}
int find(struct region *regions, int x)
{
    //We can try amortized O(1) here but 
    //that will lead to a stack overflow for larger images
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
void compare(struct region *regions, int r1, int r2, int out_h, int out_w,int Q)
{
    float br1 = br(out_h, out_w, regions[r1], Q);
    float br2 = br(out_h, out_w, regions[r2], Q);
    float threshold = sqrtl((br1 * br1) + (br2 * br2));
    if (
        fabsl(regions[r1].r_mean - regions[r2].r_mean) <= threshold &&
        fabsl(regions[r1].g_mean - regions[r2].g_mean) <= threshold &&
        fabsl(regions[r1].b_mean - regions[r2].b_mean) <= threshold)
    {
        uniter(regions, r1, r2);
    }
}
void smooth_img(int center_weight,int out_w,int out_h,unsigned char (*img)[out_w][3],unsigned char(*new_img)[out_w][3]){
    //[1,center_weight,1] I am using this for smoothing
    for(int y=0;y<out_h;y++){
        for(int x=0;x<out_w;x++){
            int r_sum=0;
            int g_sum=0;
            int b_sum=0; 
            for(int d_y=-1;d_y<=1;d_y++){
                int ty = max(0, min(out_h - 1, y + d_y));

                for(int d_x=-1;d_x<=1;d_x++){
                    int tx = max(0, min(out_w - 1, x + d_x));
                
                    r_sum=r_sum+img[ty][tx][0]; 
                    g_sum=g_sum+img[ty][tx][1]; 
                    b_sum=b_sum+img[ty][tx][2]; 
                }
            }
            r_sum=(r_sum+((center_weight-1)*img[y][x][0]))/(8+center_weight);
            g_sum=(g_sum+((center_weight-1)*img[y][x][1]))/(8+center_weight); 
            b_sum=(b_sum+((center_weight-1)*img[y][x][2]))/(8+center_weight);
            new_img[y][x][0]=(unsigned char)r_sum; 
            new_img[y][x][1]=(unsigned char)g_sum;
            new_img[y][x][2]=(unsigned char)b_sum;  
            
            //Inseated let's try to use a simple [1,2,1] as done in the paper

            // for(int d_x=-1;d_x<=1;d_x++){
            //     int tx = max(0, min(out_w - 1, x + d_x));
            //     r_sum=r_sum+img[y][tx][0]; 
            //     g_sum=g_sum+img[y][tx][1]; 
            //     b_sum=b_sum+img[y][tx][2]; 
            // }
            // r_sum=(r_sum+img[y][x][0])/4; 
            // g_sum=(g_sum+img[y][x][1])/4; 
            // b_sum=(b_sum+img[y][x][2])/4;
            // new_img[y][x][0]=(unsigned char)r_sum; 
            // new_img[y][x][1]=(unsigned char)g_sum;
            // new_img[y][x][2]=(unsigned char)b_sum;  

        }

    }
    
}
void calc_deriv(int out_h,int out_w,unsigned char(*img)[out_w][3],int (*diff)[out_w][3][2]){
    //I will be use a [-2 0 2] kernel
    for(int y=0;y<out_h;y++){
       
        for(int x=0;x<out_w;x++){
            int r_sum=0; 
            int g_sum=0;
            int b_sum=0; 
            diff[y][x][0][0]=r_sum+(-2*(int)img[max(0,y-1)][x][0])+(2*(int)img[min(out_h-1,y+1)][x][0]);
            diff[y][x][1][0]=g_sum+(-2*(int)img[max(0,y-1)][x][1])+(2*(int)img[min(out_h-1,y+1)][x][1]);
            diff[y][x][2][0]=b_sum+(-2*(int)img[max(0,y-1)][x][2])+(2*(int)img[min(out_h-1,y+1)][x][2]);
            

            r_sum=0;
            g_sum=0; 
            b_sum=0; 
            r_sum=r_sum+(-2*(int)img[y][max(0,x-1)][0])+(2*(int)img[y][min(out_w-1,x+1)][0]);
            g_sum=g_sum+(-2*(int)img[y][max(0,x-1)][1])+(2*(int)img[y][min(out_w-1,x+1)][1]);
            b_sum=b_sum+(-2*(int)img[y][max(0,x-1)][2])+(2*(int)img[y][min(out_w-1,x+1)][2]);
            diff[y][x][0][1]=r_sum; 
            diff[y][x][1][1]=g_sum;
            diff[y][x][2][1]=b_sum;
        }
    }
}
int main(int argc, char *argv[])
{
    printf("HOLA");
    int w, h, c;
    if(argc==0){printf("ENTER IMAGE and Q");}
    printf("%d",argv[2]); 
    // Load image (FORCE RGB = 3 channels)
    unsigned char *original_data = stbi_load(argv[1], &w, &h, &c, 3);
    if (!original_data)
    {
        printf("Failed to load image\n");
        return 1;
    }

    int out_w = 640, out_h = 640;

    // Rezing to 640x640
    // stbir_resize_uint8(
    //     original_data, w, h, 0,
    //     resized_data, out_w, out_h, 0,
    //     3);

    // unsigned char (*img)[out_w][3] = (unsigned char (*)[out_w][3])resized_data;
    out_w=w; 
    out_h=h;
    unsigned char (*img)[out_w][3] = (unsigned char (*)[out_w][3])original_data;
    unsigned char (*new_img)[out_w][3]=(unsigned char*)malloc(out_h*out_w*3);
    int (*diff)[out_w][3][2]=(int*)malloc(out_h*out_w*3*2*sizeof(int));  
    smooth_img(1,out_w,out_h,img,new_img); 
    calc_deriv(out_h,out_w,new_img,diff); 
    struct p_error *c_graph = (struct p_error *)malloc((out_h * out_w * 2) * sizeof(struct p_error));
    int indexer = 0;
    int counter = 0;
    for (int y = 0; y < out_h; y++)
    {
        for (int x = 0; x < out_w; x++)
        {
            unsigned char r = img[y][x][0];
            unsigned char g = img[y][x][1];
            unsigned char b = img[y][x][2];


            if (x < out_w - 1)
            {
                struct p_error pe;
                pe.p1 = counter;
                pe.p2 = counter + 1;
                // pe.error = abs(r - new_img[y][x + 1][0]) + abs(g - new_img[y][x + 1][1]) + abs(b - new_img[y][x + 1][2]);
                pe.error=max(abs(diff[y][x][0][0]),max(abs(diff[y][x][1][0]),abs(diff[y][x][2][0])));
                c_graph[indexer++] = pe;
            }

          
            if (y < out_h - 1) 
            {
                struct p_error pe;
                pe.p1 = counter;
                pe.p2 = counter + out_w;
                // pe.error = abs(r - new_img[y + 1][x][0]) + abs(g - new_img[y + 1][x][1]) + abs(b - new_img[y + 1][x][2]);
                pe.error=max(abs(diff[y][x][0][1]),max(abs(diff[y][x][1][1]),abs(diff[y][x][2][1])));
                c_graph[indexer++] = pe;
            }
            counter++; 
        }
    }
    // quickSort(c_graph, 0, indexer - 1);
    qsort(c_graph, indexer, sizeof(struct p_error), cmp_p_error);
    printf("SORTING DONE");
    struct region *regions = (struct region *)(malloc(out_h * out_w * sizeof(struct region)));
    counter = 0;
    for (int y = 0; y < out_h; y++)
    {
        for (int x = 0; x < out_w; x++)
        {
            struct region t;
            t.parent = counter;
            t.r_mean = new_img[y][x][0];
            t.g_mean = new_img[y][x][1];
            t.b_mean = new_img[y][x][2];
            t.size = 1;
            t.is_boundary=false;
            regions[counter] = t;
            counter++;
        }
    }

    for (int i = 0; i < indexer; i++)
    {
        int i1 = c_graph[i].p1;
        int i2 = c_graph[i].p2;
        int r1 = find(regions, i1);
        int r2 = find(regions, i2);
        if (r1 == r2)
        {
            continue;
        }
        compare(regions, r1, r2, out_h, out_w,atoi(argv[2]));
         
    }
    counter=0; 
    for(int y=0;y<out_h;y++){
        for(int x=0;x<out_w;x++){
            if(y<out_h-1){
                int re1=find(regions,counter); 
                int re2=find(regions,counter+out_w); 
                if(re1!=re2){
                    regions[counter].is_boundary=true; 
                }
            }
            if(x<out_w-1){ 
                int re1=find(regions,counter); 
                int re2=find(regions,counter+1); 
                if(re1!=re2){
                    regions[counter].is_boundary=true;
                }
            }
            counter++;
        }
    }
    unsigned char *output = (unsigned char *)(malloc(out_w * out_h * 3));
    for (int i = 0; i < (out_w * out_h); i++)
    {
        if(regions[i].is_boundary){
            output[3*i+0]=255;
            output[3*i+1]=255; 
            output[3*i+2]=255;
            continue; 
        }
        int reg_parent = find(regions, i);
        output[3 * i + 0] = original_data[3*i+0];
        output[3 * i + 1] = original_data[3*i+1];
        output[3 * i + 2] = original_data[3*i+2];
    }
    stbi_write_png("output.png", out_w, out_h, 3, output, out_w * 3);
    stbi_write_png("smoothed_img.png",out_w,out_h,3,new_img,out_w*3); 
    stbi_image_free(original_data);
    free(new_img); 
    free(diff);
    free(output);
    free(c_graph);
    return 0;
}
