int getPower(int x){
    int p=1;
    while(x/p>=10){
        p*=10;
    }
    return p;
}

int condition(int x, int y){
    unsigned long long p1 = getPower(x) * 10ULL; 
    unsigned long long p2 = getPower(y) * 10ULL;
    unsigned long long xy = x * p2 + y;
    unsigned long long yx = y * p1 + x;
    if(xy > yx) return 1;
    if(xy < yx) return -1;
    return 0;
}

void quicksort(int* arr,int left,int right){
    int pivot=arr[left+rand()%(right-left+1)];
    int i=left;
    int j=right;
    while(i<=j){
        while(condition(arr[i],pivot)>0){
            i++;
        }
        while(condition(arr[j],pivot)<0){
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
char* largestNumber(int* nums, int numsSize) {
    quicksort(nums,0,numsSize-1);
    char* str=malloc(((10*numsSize)+1)*sizeof(char));
    if(nums[0]==0){
        strcpy(str,"0");
        return str;
    }
    int pos=0;
    for(int i=0;i<numsSize;i++){
        pos+=sprintf(str+pos,"%d",nums[i]);
    }
    return str;
}
