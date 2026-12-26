int concatenate(int x, int y){
    unsigned long long p1 = getPower(x) * 10ULL; 
    unsigned long long p2 = getPower(y) * 10ULL;
    unsigned long long xy = x * p2 + y;
    unsigned long long yx = y * p1 + x;
    return xy>yx? xy:yx;
}
