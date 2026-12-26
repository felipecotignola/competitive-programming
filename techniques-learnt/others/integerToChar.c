char intToChar(int x){
	return x+'0';
}

char* intToString(int x){
	int dig=getDigits(x);
	char* str=malloc((dig+1)*sizeof(char));
	sprintf(str,"%d",x);
	return str;
}

//consider that a number maxSize equals to 10^10
char* arrayToString(int* arr,int n){
	char* str=malloc(((10*n)+1)*sizeof(char));
	int pos=0;
	for(int i=0;i<n;i++){
		pos+=sprintf(str+pos,"%d",nums[i]
	}
}


