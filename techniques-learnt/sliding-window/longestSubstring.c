int longestSubstring(char* str){
	int index[256];
	for(int i=0;i<256;i++){
		index[i]=-1;
	}
	int start=0;
	int size=0;
	int max=size;
	for(int i=0;str[i]!='\0';i++){
		if(index[str[i]]>=start){
			start=i;	
		}
		index[str[i]]=i;
		size=i-start+1;
		if(size>max){
			max=size;
		}
	}
	return max;
}
