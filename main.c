#include <AT89X51.H>
#include <INTRINS.H>

// DINH NGHIA 1 SO CONG
#define sda P1_1
#define scl P1_0
#define buzzer P1_2 
#define rs P3_7
#define rw P3_6
#define en P3_5
#define menu P3_2
#define tang P3_1
#define giam P3_0
#define congLCD P2
#define D7 P2_7

unsigned char *rtc[]={"0","1","2","3","4","5","6","7","8","9"};
unsigned char *day[]={"CNhat","Thu 2","Thu 3","Thu 4","Thu 5","Thu 6","Thu 7"};
unsigned char giatrikhoitao_rtc[8];


unsigned char a_gio, a_phut, a_ngay, a_thang; 

 /**********************************************************************************/
 
void busy()
{
	D7=1;
	rs=0;
	rw=1;
	while(D7!=0)
	{
		en=0;
		en=1;
	}
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void ghilenhLCD(unsigned char x)
{
	busy();
	congLCD=x;  
	rs=0; 
	rw=0; 
	en=1;  
	en=0;   
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void khoitaoLCD(void)
{
	ghilenhLCD(0X38);       
	ghilenhLCD(0X0C);       
	ghilenhLCD(0X01);       
	ghilenhLCD(0X06);       
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void ghi_kytu(unsigned char value)
{
	busy();
	congLCD=value;
	rs=1;
	rw=0;
	en=1;
	en=0;
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void ghi_chuoi(unsigned char *string)
{
	unsigned char i;
	for(i=0;string[i]!='\0';i++)
		ghi_kytu(string[i]);
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//

void ghiso(unsigned char a)
{
	unsigned char i;
	if(a > 99) a = 99;
	
	i=a/10;
	ghi_chuoi(rtc[i]);
	i=a%10;
	ghi_chuoi(rtc[i]);
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void hienthi_dulieu_rtc(unsigned char x)
{
	unsigned char temp;
	temp = x/16;
	ghi_chuoi(rtc[temp]);
	temp = x%16;
	ghi_chuoi(rtc[temp]);
}

/**********************************************************************************/
void start_rtc(void) 
{                
	scl=1;
	sda=1;  
	_nop_();
	_nop_();
	sda=0;
	scl=0;
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void stop_rtc(void)             
{               
	sda=0;
	scl=1;
	_nop_();
	_nop_();
	sda=1;
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void gui_rtc(unsigned char x)
{   
	unsigned char i;    
	for(i=0;i<8;i++)
	{
		sda=(x&0x80)? 1:0;  
		scl=1;                      
	   _nop_();
	   _nop_();           
		scl=0;
		x<<=1;              
	}
	sda = 1;
	scl=1;             
	_nop_();
	_nop_();
	scl=0;
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
unsigned char nhan_rtc(void)
{   
	unsigned char Data=0,i; 
	sda = 1;  
	for(i=0;i<8;i++) 
	{
		scl=1; 
		Data<<=1;
		if(sda) Data|=1; 
		scl=0;
    }   
	sda=1;  
	scl=1; 
	_nop_();
	scl=0;
	_nop_();
	return Data;
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
char docdulieu(unsigned char diachi)
{       
	unsigned char Data;
	start_rtc();
	gui_rtc(0xd0);
	gui_rtc(diachi);
	start_rtc();
	gui_rtc(0xd1); 
	Data=nhan_rtc();    
	stop_rtc();
	return Data;
}

void ghi_dulieu_rtc(unsigned char diachi, unsigned char dulieu)
{
	start_rtc();
	gui_rtc(0xd0);
	gui_rtc(diachi);
	gui_rtc(dulieu);
	stop_rtc();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void ghivaoDS1307(void)
{
	unsigned char t;
	for(t=0;t<9;t++)
	{
		start_rtc();
		gui_rtc(0xd0);
		gui_rtc(t);
		gui_rtc(giatrikhoitao_rtc[t]);
		stop_rtc();
	}
}


/**********************************************************************************/
  
void hienthi_rtc(void)                                                          
{
	ghilenhLCD(0xca);   
	hienthi_dulieu_rtc(docdulieu(0)); 
	ghilenhLCD(0xc7);  
	hienthi_dulieu_rtc(docdulieu(1)); 
	ghi_kytu(':');
	ghilenhLCD(0xc4);  
	hienthi_dulieu_rtc(docdulieu(2)); 
	ghi_kytu(':');
	ghilenhLCD(0x80); 
	ghi_chuoi(day[docdulieu(3)-1]);  
	ghi_kytu(',');
	ghilenhLCD(0x86); 
	hienthi_dulieu_rtc(docdulieu(4));
	ghi_kytu('-');  
	hienthi_dulieu_rtc(docdulieu(5));
	ghi_chuoi("-20");               
	hienthi_dulieu_rtc(docdulieu(6)); 
}

/**********************************************************************************/

void delay(long time) // delay timer
{               
	while(time--)
	{
		TMOD=0x01;// che do 16 bit khong tu nap lai
		TH0=0xFC;TL0=0x67; // 6*( 65536 - FC67+1)*(1/12000)=1000us =1ms
		TR0=1;
		while(TF0!=1){};
		TF0=0;
		TR0=0;
	}
}

 /**********************************************************************************/

unsigned char bcd_dec(unsigned char bcd)
{
	return((bcd/16)*10+(bcd%16));   
}

unsigned char dec_bcd(unsigned char dec)
{
	return((dec/10)*16+(dec%10));
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
void caidat_rtc()
{
	unsigned char giay,phut,gio,thu,ngay,thang,nam;
	
	
	giay  = bcd_dec(docdulieu(0)&0x7f);
	phut  = bcd_dec(docdulieu(1));
	gio   = bcd_dec(docdulieu(2)& 0x3f);
	thu   = bcd_dec(docdulieu(3));
	ngay  = bcd_dec(docdulieu(4));
	thang = bcd_dec(docdulieu(5));
	nam   = bcd_dec(docdulieu(6));
	
	if(gio > 23) gio = 0;
	if(phut > 59) phut = 0;
	if(giay > 59) giay = 0;
	if(ngay > 31 || ngay == 0) ngay = 1;
	if(thang > 12 || thang == 0) thang = 1;
	if(nam > 99) nam = 24;
	
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
	// CAI DAT GIO
	ghilenhLCD(1);
	ghi_chuoi("CHINH");
	ghi_chuoi(" GIO :");
	ghilenhLCD(0x0e);
	ghilenhLCD(0xc4);
	ghiso(gio);
	ghi_kytu(':');
	ghiso(phut);
	ghi_kytu(':');
	ghiso(giay);
	ghilenhLCD(0xC5);
	
	while(menu==0); 
	delay(200);     
	
    caidatgio:while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0)
	{
		gio++;
		if(gio >= 24) gio=0; 
		ghilenhLCD(0xC4);
		ghiso(gio);
		ghilenhLCD(0xC5);
		delay(300);
		goto caidatgio; 
	}
	if(giam==0)
	{
		gio--;
		if(gio == 0xFF) gio=23; 
		ghilenhLCD(0xC4);
		ghiso(gio);
		ghilenhLCD(0xC5);
		delay(300);
		goto caidatgio;
	}
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xC8);
    caidatphut: while(tang!=0 && giam!=0 && menu!=0);
    if(tang==0)
    {
		phut++;
		if(phut >= 60) phut=0; 
		ghilenhLCD(0xC7);
		ghiso(phut);
		ghilenhLCD(0x10);
		delay(300);
		goto caidatphut;
	}
	if(giam==0)
	{
		phut--;
		if(phut == 0xFF) phut=59;
		ghilenhLCD(0xC7);
		ghiso(phut);
		ghilenhLCD(0x10);
		delay(300);
		goto caidatphut;
	}
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xCB);
    caidatgiay: while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0)
	{
		giay++;
		if(giay >= 60) giay=0; // 
		ghilenhLCD(0xCA);
		ghiso(giay);
		ghilenhLCD(0xCB);
		delay(100);
		goto caidatgiay; 
	}
	if(giam==0)
	{
		giay--;
		if(giay == 0xFF) giay=59;
		ghilenhLCD(0xCA);
		ghiso(giay);
		ghilenhLCD(0xCB);
		delay(100);
		goto caidatgiay;
	}

 //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
	// CAI DAT NGAY - THANG - NAM
	
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(1);
	ghi_chuoi("CHINH NGAY :");
	ghilenhLCD(0xc4);
	ghiso(ngay);
	ghi_kytu('-');
	ghiso(thang);
	ghi_chuoi("-20");
	ghiso(nam);
	///////////////////////////////////////////////////
	ghilenhLCD(0xc5);
    caidatngay:while (tang!=0 && giam!=0 && menu!=0);
	if(tang==0)
	{
		ngay++;
		
		if(ngay >= 32)  ngay=1; 
		ghilenhLCD(0xC4);
		ghiso(ngay);
		ghilenhLCD(0x10);
		delay(300);
		goto caidatngay;
	}

	if(giam==0)
	{
		ngay--;
		if(ngay == 0) ngay=31;
		ghilenhLCD(0xC4);
		ghiso(ngay);
		ghilenhLCD(0x10);
		delay(300);
		goto caidatngay;
	}
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xC8);
    caidatthang:while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0)
	{
		thang++;
		if(thang >= 13) thang=1; 
		ghilenhLCD(0xC7);
		ghiso(thang);
		ghilenhLCD(0x10);
		delay(300);
		goto caidatthang;
	}
	if(giam==0)
	{
		thang--;
		if(thang == 0) thang=12;
		ghilenhLCD(0xC7);
		ghiso(thang);
		ghilenhLCD(0x10);
		delay(300);
		goto caidatthang;
	}
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xCD);
    caidatnam:while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0)
	{
		nam++;
		if(nam >= 100) nam=0; 
		ghilenhLCD(0xCC);
		ghiso(nam);
		ghilenhLCD(0xCD);
		delay(300);
		goto caidatnam;
	}

	if(giam==0)
	{
		nam--;
		if(nam == 0xFF) nam=99;
		ghilenhLCD(0xCC);
		ghiso(nam);
		ghilenhLCD(0xCD);
		delay(300);
		goto caidatnam; 
	}


 //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
    // CAI DAT THU
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(1);
	ghi_chuoi("CHINH THU :");
	ghilenhLCD(0xc4);
	ghi_chuoi(day[thu-1]);
    caidatthu:while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0)
	{   
		thu++;
		if(thu >= 8) thu=1; 
		ghilenhLCD(0xC4);
		ghi_chuoi(day[thu-1]);
		delay(300);
		goto caidatthu;
	}
	
	if(giam==0)
	{   
		thu--;
		if(thu == 0) thu=7;
		ghilenhLCD(0xC4);
		ghi_chuoi(day[thu-1]);
		delay(300);
		goto caidatthu;
	}

	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(1);      
	ghilenhLCD(0x0C); 
	
	//day tgian vào rtc
	giatrikhoitao_rtc[0] = dec_bcd(giay);
	giatrikhoitao_rtc[1] = dec_bcd(phut);
	giatrikhoitao_rtc[2] = dec_bcd(gio);
	giatrikhoitao_rtc[3] = dec_bcd(thu);
	giatrikhoitao_rtc[4] = dec_bcd(ngay);
	giatrikhoitao_rtc[5] = dec_bcd(thang);
	giatrikhoitao_rtc[6] = dec_bcd(nam);
	giatrikhoitao_rtc[7] = 0x00;
	giatrikhoitao_rtc[8] = 'c';  

	ghivaoDS1307();
	ghilenhLCD(1);
}

//==================================================================================//
void caidat_baothuc(void)
{
	//doc bao thuc rtc
	a_gio   = bcd_dec(docdulieu(0x09));
	a_phut  = bcd_dec(docdulieu(0x0A));
	a_ngay  = bcd_dec(docdulieu(0x0B));
	a_thang = bcd_dec(docdulieu(0x0C));
	
	if(a_gio > 23) a_gio = 0;
	if(a_phut > 59) a_phut = 0;
	if(a_ngay > 31) a_ngay = 0; 
	if(a_thang > 12) a_thang = 0; 

	ghilenhLCD(1);
	ghi_chuoi("CAI BAO THUC:");
	ghilenhLCD(0xC0); 
	ghiso(a_ngay); ghi_kytu('/'); ghiso(a_thang);
	ghi_kytu(' ');
	ghiso(a_gio); ghi_kytu(':'); ghiso(a_phut);

    ghilenhLCD(0x0E); 

	
	ghilenhLCD(0xC7); 
	
	while(menu==0); 
	delay(200);
	
	caidat_a_gio: while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0) {
		a_gio++; if(a_gio >= 24) a_gio=0; 
		ghilenhLCD(0xC6); ghiso(a_gio); ghilenhLCD(0xC7);
		delay(300); goto caidat_a_gio;
	}
	if(giam==0) {
		a_gio--; if(a_gio == 0xFF) a_gio=23;
		ghilenhLCD(0xC6); ghiso(a_gio); ghilenhLCD(0xC7);
		delay(300); goto caidat_a_gio;
	}

	
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xCA); 
	caidat_a_phut: while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0) {
		a_phut++; if(a_phut >= 60) a_phut=0; 
		ghilenhLCD(0xC9); ghiso(a_phut); ghilenhLCD(0xCA);
		delay(300); goto caidat_a_phut;
	}
	if(giam==0) {
		a_phut--; if(a_phut == 0xFF) a_phut=59;
		ghilenhLCD(0xC9); ghiso(a_phut); ghilenhLCD(0xCA);
		delay(300); goto caidat_a_phut;
	}

	// CAI DAT NGAY BAO THUC
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xC1); // dia chi thanh ghi ngay
	caidat_a_ngay: while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0) {
		a_ngay++; 
		if(a_ngay >= 32) a_ngay=0; 
		ghilenhLCD(0xC0); ghiso(a_ngay); ghilenhLCD(0xC1);
		delay(300); goto caidat_a_ngay;
	}
	if(giam==0) {
		a_ngay--; 
		if(a_ngay == 0xFF) a_ngay=31;
		ghilenhLCD(0xC0); ghiso(a_ngay); ghilenhLCD(0xC1);
		delay(300); goto caidat_a_ngay;
	}

	// CAI DAT THANG BAO THUC
	while(menu==0); 
	delay(200);     
	
	ghilenhLCD(0xC4); // dia chi thanh ghi thang
	caidat_a_thang: while(tang!=0 && giam!=0 && menu!=0);
	if(tang==0) {
		a_thang++; 
		if(a_thang >= 13) a_thang=0; // FIX: >= (0 la hop le: Hang thang)
		ghilenhLCD(0xC3); ghiso(a_thang); ghilenhLCD(0xC4);
		delay(300); goto caidat_a_thang;
	}
	if(giam==0) {
		a_thang--; 
		if(a_thang == 0xFF) a_thang=12;
		ghilenhLCD(0xC3); ghiso(a_thang); ghilenhLCD(0xC4);
		delay(300); goto caidat_a_thang;
	}
	
	while(menu==0); 
	delay(200);     

    ghilenhLCD(0x0C); 
	
	// save bao thuc vao ds1307
	ghi_dulieu_rtc(0x09, dec_bcd(a_gio));
	ghi_dulieu_rtc(0x0A, dec_bcd(a_phut));
	ghi_dulieu_rtc(0x0B, dec_bcd(a_ngay));
	ghi_dulieu_rtc(0x0C, dec_bcd(a_thang));
	
	ghilenhLCD(1); 
}

/**********************************************************************************/
  
void kiemtra_rtc(void)
{
	unsigned char temp;
	unsigned char retry = 50; 
	bit flag_ok = 0;

	while(retry--)
	{
		start_rtc();
		gui_rtc(0xd0);
		gui_rtc(0x08);
		start_rtc();
		gui_rtc(0xd1);
		temp=nhan_rtc();
		stop_rtc();
		
		if(temp == 'c') 
		{
			flag_ok = 1;
			break; 
		}
		delay(10); 
	}

	if(flag_ok == 0)   
	{              
		giatrikhoitao_rtc[0]=0x50;
		giatrikhoitao_rtc[1]=0x59;
		giatrikhoitao_rtc[2]=0x09;
		giatrikhoitao_rtc[3]=0x04;
		giatrikhoitao_rtc[4]=0x04;
		giatrikhoitao_rtc[5]=0x05;
		giatrikhoitao_rtc[6]=0x11;
		giatrikhoitao_rtc[7]=0x00;
		giatrikhoitao_rtc[8]='c';
		ghivaoDS1307();
		
// gtri mac dinh
		ghi_dulieu_rtc(0x09, dec_bcd(0)); 
		ghi_dulieu_rtc(0x0A, dec_bcd(0)); 
		ghi_dulieu_rtc(0x0B, dec_bcd(0)); 
		ghi_dulieu_rtc(0x0C, dec_bcd(0)); 
	}
	//doc gtri tu ds1307
	a_gio   = bcd_dec(docdulieu(0x09));
	a_phut  = bcd_dec(docdulieu(0x0A));
	a_ngay  = bcd_dec(docdulieu(0x0B));
	a_thang = bcd_dec(docdulieu(0x0C));
}                               
void  doccacdulieu(void){   int i;
                            for(i=0;i<=6;i++){docdulieu(i);}   }

//////////////////////////////////////////////////////////////////////////////

bit co=0;
void caidatco() interrupt 0     //ngat ngoai 0 thi co =1
{
	co=1;
}

void main()
{   
	unsigned char c_giay, c_phut, c_gio, c_ngay, c_thang;
	unsigned char i; 
	delay(500); 
	sda = 1; 
	for(i=0; i<9; i++) 
	{
		scl = 0;
		delay(2); 
		scl = 1;
		delay(2);
	}
	scl = 0;
	
	// Khoi tao coi chip
	buzzer = 0; 

	khoitaoLCD();
	ghilenhLCD(1);
    ghilenhLCD(0x80);
	ghilenhLCD(0xc0);
	ghi_chuoi("----VOLTAGE----");
	delay(2000);
	ghilenhLCD(1);
	
	kiemtra_rtc(); 
	
	IE=0x81;
	doccacdulieu();
	
	while(1)
	{   
		doccacdulieu();
		hienthi_rtc();
		
		// Doc thoi gian
		c_giay = bcd_dec(docdulieu(0) & 0x7f);
		c_phut = bcd_dec(docdulieu(1));
		c_gio  = bcd_dec(docdulieu(2) & 0x3f);
		c_ngay = bcd_dec(docdulieu(4));
		c_thang = bcd_dec(docdulieu(5));

		//check bao thuc
		if(c_gio == a_gio && c_phut == a_phut)
		{
			bit bat_bao_thuc = 0;
			
			if(a_ngay == 0 && a_thang == 0) 
			{
				bat_bao_thuc = 1;
			}
			else if(a_thang == 0)
			{
				if(c_ngay == a_ngay) bat_bao_thuc = 1;
			}
			else if(a_ngay == 0)
			{
				if(c_thang == a_thang) bat_bao_thuc = 1;
			}
			else 
			{
				if(c_ngay == a_ngay && c_thang == a_thang) bat_bao_thuc = 1;
			}

			if(bat_bao_thuc == 1 && c_giay == 0) 
			{
				ghilenhLCD(0x01); 
				ghilenhLCD(0x80);
				ghi_chuoi("!!! BAO THUC !!!");
				ghilenhLCD(0xC0);
				ghi_chuoi("NHAN NUT DE TAT");
				
				while(menu!=0 && tang!=0 && giam!=0)
				{
				
					buzzer = 1; 
					delay(100);
					if(menu==0 || tang==0 || giam==0) break;
					
					buzzer = 0; 
					delay(100);
					if(menu==0 || tang==0 || giam==0) break;
				}
				
				buzzer = 0;
				while(menu==0 || tang==0 || giam==0); 
				ghilenhLCD(0x01);
				delay(1000); 
			}
		}

		if(co==1)  
		{ 
			buzzer = 1; delay(100); buzzer = 0;
			caidat_rtc();
			co=0;   
		}
		
		if(tang==0 && giam==0)
		{
			delay(1000); 
			if(tang==0 && giam==0) 
			{
				while(tang==0 || giam==0);
				buzzer = 1; delay(100); buzzer = 0;
				caidat_baothuc();
				co = 0; 
			}
		}
	}
}