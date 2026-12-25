/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

typedef struct Hash{
    int* arr;
}Hash;

Hash* newHash(int n){
    Hash* h=malloc(sizeof(Hash));
    h->arr=malloc(n*sizeof(int));
    for(int i=0;i<n;i++){
        h->arr[i]=-1;
    }
    return h;
}

int hashFunc(int x,int n){
    int pos=x%n;
    return pos<0? pos+n : pos;
}

void insert(int* hash,int* nums,int i,int n){
    int pos=hashFunc(nums[i],n);
    while(hash[pos]!=-1){
        pos=(pos+1)%n;
    }
    hash[pos]=i;
}

int check(int* hash,int* nums,int x,int n){
    int pos=hashFunc(x,n);
    while(hash[pos]!=-1){
        if(nums[hash[pos]]==x){
            return hash[pos];
        }
        pos=(pos+1)%n;
    }
    return -1;
}


int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* answ=malloc(2*sizeof(int));
    *returnSize=2;
    Hash* h=newHash(numsSize);
    for(int i=0;i<numsSize;i++){
        int diff=target-nums[i];
        int j=check(h->arr,nums,diff,numsSize);
        if(j!=-1){
            answ[0]=j;
            answ[1]=i;
            free(h->arr);
            free(h);
            return answ;
        }
        insert(h->arr,nums,i,numsSize);
    }
    free(h->arr);
    free(h);
    free(answ);
    return NULL;
}
