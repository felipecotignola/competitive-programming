long long int invertDigits(int x){
    long long int reversed=0;
    while(x>0){
        reversed=reversed*10+x%10;
        x/=10;
    }
    return reversed;
}

bool isPalindrome(int x) {
    return x==invertDigits(x);
}
