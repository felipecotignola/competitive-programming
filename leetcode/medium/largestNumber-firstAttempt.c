int getPower(int x){
    int p=1;
    while(x/p>=10){
        p*=10;
    }
    return p;
}

int condition(int x,int y){
    int p1=getPower(x);
    int p2=getPower(y);
    while(x>=10 && y>=10){
        if(x/p1>y/p2){
            return 1;
        } else if( x/p1<y/p2){
            return -1;
        } /*else {
		update values in case of draw
        }*/
    }
    if(x<10 && y<10) {
        if(x!=y){
            return x>y? 1:-1; 
        }
        return 0;
    } else if(x<10){
        if(x==y/p2){
            while(y>=10){
                y%=p2;
                p2/=10;
                if(x>y%p2){
                    return 1;
                } else if(x<y%p2){
                    return -1;
                }
            }
            if(x!=y){
                return x>y?1:-1;
            }
            return 0;
        } else if( x>y/p2){
            return 1;
        } else {
            return -1;
        }
    } else {
        if (y==x/p1){
            while(x>=10){
                x%=p1;
                p1/=10;
                if(y>x/p1){
                    return -1;
                } else if(y<x/10){
                    return 1;
                }
            }
            if(x!=y){
                return x>y?1:-1;
            }
            return 0;
        } else if (y>x/p1){
            return -1;
        } else {
            return 1;
        }
    } 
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
    int pos=0;
    for(int i=0;i<numsSize;i++){
        pos+=sprintf(str+pos,"%d",nums[i]);
    }
    return str;
}

/*
 * LeetCode 179 - Largest Number
 *
 * This problem really challenged me. I spent 2 days on it.
 *
 * The idea seemed simple: sort the numbers and join them.
 * I wrote the quicksort and built the string. The struggle was
 * the function that decides which number goes first.
 *
 * I tried comparing digit by digit and got beaten up by:
 *   - zeros disappearing after % (105 became 5);
 *   - ties like 3 and 30, or 12 and 122;
 *   - one number running out before the other;
 *   - a pile of ifs that fixed one case and broke another.
 *
 * I got lost, got frustrated and even gave up.
 * But I came back, because I wanted to understand my own logic.
 *
 * The turning point: I don't need to guess which one is "bigger".
 * I just compare the two possible orders:
 *
 *   3 and 30  ->  330 > 303  ->  3 goes first
 *
 * What I learned:
 *   - when special cases start piling up, rethink the question.
 *
 * I solved it with help, and rewrote it on my own.
 */
