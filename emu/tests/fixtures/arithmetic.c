volatile unsigned result[12];
int main(void) {
 volatile int a=-1234567,b=37;
 result[0]=a+b; result[1]=a-b; result[2]=a*b;
 result[3]=a/b; result[4]=a%b;
 result[5]=(unsigned)a/b; result[6]=(unsigned)a%b;
 result[7]=(unsigned)a>>5; result[8]=a>>5;
 result[9]=(unsigned)a<<7; result[10]=(a^b); result[11]=(a&b)|(a|b);
 return 0;
}
