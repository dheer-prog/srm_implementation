#include<stdbool.h>
struct p_error{
	int p1;
	int p2;	
	int error; 
}; 
struct region{
	int parent;
	int r_mean; 
	int g_mean; 
	int b_mean; 
	int size;
	bool is_boundary;
};
void swap(struct p_error* a, struct p_error* b);
int partition(struct p_error arr[], int low, int high);
void quickSort(struct p_error arr[], int low, int high);
void printArray(struct p_error arr[], int size);
float delta_log(int out_h,int out_w);
float br(int out_h,int out_w,struct region r, int Q);