int findMaxConsecutiveOnes(int* nums, int numsSize) {
    int i=0;
    while(i<numsSize-1 && nums[i]!=1){
        i++;
    }
    if(nums[i]!=1){
        return 0;
    }
    int start=i++;
    int cont=1;
    int max=cont;
    for(i;i<numsSize;i++){
        if(nums[i]!=1){
            start=i+1;
        }
        cont=i-start+1;
        if(cont>max){
            max=cont;
        }
    }
    return max;
}
