//considereing positive values
int getDigits(int x){
	int dig=1;
	while(x>=10){
		x/=10;
		dig++;
	}
	return dig;
}

int getPower(int x){
	int p=1;
	while(x/p>=10){
		p*=10;	
	}
	return p;
}

int getFirstDigit(int x,int power){
	return x/power;
}

int getLastDigit(int x){
	return x%10;
}

int removeFirstDigit(int x,int power){
	return x%power;
}
