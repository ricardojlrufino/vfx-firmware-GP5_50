volatile unsigned result[12];
volatile unsigned char bytes[8]={0x80,0xff,0x7f,0,0x01,0x80,0xfe,0xff};
int main(void) {
 result[0]=*(volatile signed char*)&bytes[0];result[1]=bytes[0];
 result[2]=*(volatile short*)&bytes[4];result[3]=*(volatile unsigned short*)&bytes[4];
 *(volatile unsigned*)&bytes[4]=0x89abcdef;
 result[4]=bytes[4];result[5]=bytes[7];result[6]=*(volatile unsigned*)&bytes[4];
 *(volatile unsigned short*)&bytes[2]=0xfedc;
 result[7]=bytes[2];result[8]=bytes[3];result[9]=*(volatile short*)&bytes[2];
 result[10]=*(volatile unsigned short*)&bytes[2];result[11]=0x13579bdf;
 return 0;
}
