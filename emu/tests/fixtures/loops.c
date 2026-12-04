volatile unsigned result[12];
int main(void) {
 unsigned a=0,b=1,i;
 for(i=0;i<20;i++){unsigned t=a+b;a=b;b=t;}
 result[0]=a;result[1]=b;
 for(i=0;i<10;i++) result[2+i]=(i&1)?i*i:100-i;
 return 0;
}
