void quicksort(int* arr,int left,int right){
    int pivot=arr[(left+right)/2];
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
bool containsDuplicate(int* nums, int numsSize) {
    quicksort(nums,0,numsSize-1);
    for(int i=1;i<numsSize;i++){
        if(nums[i]==nums[i-1]){
            return true;
        }
    }
    return false;
}
