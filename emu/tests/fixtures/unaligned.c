volatile unsigned result[12];
volatile unsigned char bytes[8]={0,0x12,0x34,0x56,0x78,0,0,0};
int main(void) {result[0]=*(volatile unsigned *)(bytes+1);return 0;}
