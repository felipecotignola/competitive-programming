int lengthOfLongestSubstring(char* s) {
    int index[256];
    for(int i=0;i<256;i++){
        index[i]=-1;
    }
    int start=0;
    int sum=0;
    int max=0;
    for(int i=0;s[i]!='\0';i++){
        unsigned char c=s[i];
        if(index[c]>=start){
            start=index[c]+1;
        }
        index[c]=i;
        sum=i-start+1;
        if(sum>max){
            max=sum;
        }
    }
    return max;
}


