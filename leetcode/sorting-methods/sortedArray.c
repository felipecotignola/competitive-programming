/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

void quicksort(int* arr,int left,int right){
    int pivot = arr[left + rand() % (right - left + 1)];    
    int i=left;
    int j=right;
    while(i<=j){
        while(arr[i]<pivot){
            i++;
        }
        while(arr[j]>pivot){
            j--;
        }
        if(i<=j){
            int tmp=arr[i];
            arr[i]=arr[j];
            arr[j]=tmp;
            i++;
            j--;
        }
    }
    if(left<j){
        quicksort(arr,left,j);
    }
    if(i<right){
        quicksort(arr,i,right);
    }
}
int* sortArray(int* nums, int numsSize, int* returnSize) {
    quicksort(nums,0,numsSize-1);
    *returnSize=numsSize;
    return nums;
}
