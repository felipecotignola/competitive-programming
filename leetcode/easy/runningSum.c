/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* runningSum(int* nums, int numsSize, int* returnSize) {
    int* arr=malloc(numsSize*sizeof(int));
    int runningSum=nums[0];
    arr[0]=runningSum;
    for(int i=1;i<numsSize;i++){
        runningSum+=nums[i];
        arr[i]=runningSum;
    }
    *returnSize=numsSize;
    return arr;
}
