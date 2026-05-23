#include "count.h"
#include "ili9341.h"
#include "touch.h"
int FirstNum;
int sum;
int SecondNum;
int add(int a,int b){
	return a+b;
}
int sub(int a,int b){
	return a-b;
}
int mul(int a,int b){
	return a*b;
}
int dv(int a,int b){
	return a/b;
}
void count(void){
	if(XPT2046_IRQ==0){
		for(int i;i<4;i++){
			XPT2046_ReadXY();
			if(i==1){
				if(xpt2046_touch.y>60 && xpt2046_touch.y<100){
					if(xpt2046_touch.x>40&&xpt2046_touch.x<80){
						FirstNum=1;				
					}
				}
			}
		}
	}
	
}