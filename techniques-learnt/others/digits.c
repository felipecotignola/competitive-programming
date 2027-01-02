//considering positive values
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

int removeLastDigit(int x){
	return x/10;
}

int sumDigits(int x){
	int sum=0;
	while(x>0){
		sum+=x%10;
		x/=10;	
	}
	return sum;
}

int invertDigits(int x){
	int reversed=0;
	while(x>0){
		reversed=reversed*10+x%10;
		x/=10;		
	}
	return reversed;
}

int countDigitOccurrence(int x,int target){
	int count=0;
	while(x>0){
		if(x%10==target){
			count++;	
		}
		x/=10;
	}
	return count;
}


