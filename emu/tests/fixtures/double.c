volatile unsigned result[12];
volatile double a=1.5,b=-2.25;
union bits {double d; unsigned u[2];};
int main(void) {
 union bits x; x.d=a+b;result[0]=x.u[0];result[1]=x.u[1];
 x.d=a*b;result[2]=x.u[0];result[3]=x.u[1];
 x.d=b/a;result[4]=x.u[0];result[5]=x.u[1];
 result[6]=(a>b);result[7]=(int)b;
 return 0;
}
