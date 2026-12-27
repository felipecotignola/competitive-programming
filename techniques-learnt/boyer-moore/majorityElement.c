int majorityElement(int* nums, int numsSize) {
    int candidate=nums[0];
    int count=1;
    for(int i=1;i<numsSize;i++){
        if(count==0){
            candidate=nums[i];
        }
        count+= (nums[i]==candidate)? 1:-1;  
    }
    int n=0;
    for(int i=0;i<numsSize;i++){
       if(nums[i]==candidate){
           n++;
       }
    }
    return n>numsSize/2? candidate : -1;
}
