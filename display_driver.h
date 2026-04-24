typedef unsigned char UC8;
#include"delay.h"
#define LCD_D 0xf<<23
#define RS 1<<21
#define E 1<<22
void LCD_INIT(void);
void LCD_CMD(UC8);
void LCD_DATA(UC8);
void LCD_STR(UC8* );
void LCD_INT(int);
void LCD_FLOAT(float);
void LCD_INIT(void)
{
    IODIR1 |= LCD_D|RS|E;
    LCD_CMD(0x01);//to clear the screen
    LCD_CMD(0x02);// to set cursur to first position
    LCD_CMD(0x0c);// cursur off and lcd on
    LCD_CMD(0X28);// to select the 4 bit mode
	LCD_CMD(0X80);
}
void LCD_CMD(UC8 cmd)
{
    IOCLR1 = LCD_D;
    IOSET1 = ((cmd >> 4) & 0x0F) << 23;
    IOCLR1 = RS ;
    IOSET1 = E;
    delaym(2);
    IOCLR1 = E;
    IOCLR1 = LCD_D;
    IOSET1 = (cmd&0x0f)<<23;
    IOCLR1 = RS ;
    IOSET1 = E;
    delaym(2);
    IOCLR1 = E;


}
void LCD_DATA(UC8 d)
{
    IOCLR1 = LCD_D;
    IOSET1 = ((d >> 4) & 0x0F) << 23;
    IOSET1 = RS;
    IOSET1 = E;
    delaym(2);
    IOCLR1 = E;
    IOCLR1 = LCD_D;
    IOSET1 = (d&0x0f)<<23;;
    IOSET1 = RS;
    IOSET1 = E;
    delaym(2);
    IOCLR1 = E;

}
void LCD_INT(int n)
{
	UC8 a[10] ;
	int i = 0;
	if(n==0)
		LCD_DATA(48);// to print zero
	else
	{
		if(n<0)
		{
			LCD_DATA('-');
			n = -n;
		}
		while(n)
		{
			a[i++] = n%10;
			n = n/10;
		}
		if(i==0)
			i = 2;
		for(i = i-1;i>=0;i--)
			LCD_DATA(48+a[i]);
	}
}
void LCD_STR(UC8* s)
{
	UC8 j = 0;
	while(*s)
	{
		LCD_DATA(*s++);
		j++;
		if(j == 16)
				LCD_CMD(0XC0);
		
	}
}
void LCD_FLOAT(float f)
{
	int d;
	int i;
	if(f<0)
	{
		f = -f;
		LCD_DATA('-');
	}
	
	 i = (int)f;
	
  d = (int)((f-i)*1000.0);
	LCD_INT(i);
	LCD_DATA('.');
	LCD_INT(d);
}
	
