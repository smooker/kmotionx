#include "KMotionDef.h"

//Plugin Notifications and defines..

enum { EX_LED_ON , EX_LED_OFF };

int main()
{
//	InitAux();
//	AddKonnect(0,&VirtualBits,VirtualBitsEx);	//checkme if it is safe to reinit ?
	
	int message = persist.UserData[0];
	int secs = persist.UserData[1];

	printf("LED Call, msg = 0x%x, secs = %f\n",message, secs); 		

	switch (message)
	{
		case 0x55 :
			printf("UV LEDs ON for %f seconds\n",secs); 
			SetBit(63);
			float i;
			for (i=0; i<secs; i+=1.0) {
				printf("Countdown=%f\n",secs-i); 
				Delay_sec(1);
			}
			ClearBit(63);
			break;
	}
	return 0;
}
