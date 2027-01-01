int isEven(int x){
    int digits=1;
    while(x>=10){
        x/=10;
        digits++;
    }
    return digits%2==0;
}
int findNumbers(int* nums, int numsSize) {
 int count=0;
 for(int i=0;i<numsSize;i++){
    if(isEven(nums[i])){
        count++;
    }
 }   
 return count;
}
