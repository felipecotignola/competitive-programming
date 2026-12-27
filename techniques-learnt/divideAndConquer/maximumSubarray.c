int maxPrefix(int* nums,int left,int right){
    int sum=nums[left];
    int max=sum;
    for(int i=left+1;i<=right;i++){
        sum+=nums[i];
        if(sum>max){
            max=sum;
        }
    }
    return max;
}
int maxSufix(int* nums,int left,int right){
    int sum=nums[right];
    int max=sum;
    for(int i=right-1;i>=left;i--){
        sum+=nums[i];
        if(sum>max){
            max=sum;
        }
    }
    return max;
}

int divideAndConquer(int* nums,int left,int right){
    if(left==right){
        return nums[left];
    }
    int middle=(left+right)/2;
    int leftMax=divideAndConquer(nums,left,middle);
    int rightMax=divideAndConquer(nums,middle+1,right);
    int crossMax=maxSufix(nums,left,middle)+maxPrefix(nums,middle+1,right);
    
    int max=leftMax;
    if(rightMax>max) max=rightMax;
    if(crossMax>max) max=crossMax;
    return max;
}
int maxSubArray(int* nums, int numsSize) {
    return divideAndConquer(nums,0,numsSize-1);
}
