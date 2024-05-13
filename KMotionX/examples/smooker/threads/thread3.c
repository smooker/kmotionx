#include "KMotionDef.h"

//Plugin Notifications and defines..
enum { EX_DDA , EX_VMS, EX_COMMAND, EX_SPINON, EX_SPINOFF, EX_SPINSPEED, EX_MOTORTUNED 
       , EX_SETUP, EX_FEEDHOLD, EX_RUN, EX_ESTOP , EX_CONFIG };

int main()
{
	InitAux();
	AddKonnect(0,&VirtualBits,VirtualBitsEx);	//checkme if it is safe to reinit ?
	
	int message = persist.UserData[0];
	int dir = persist.UserData[1];
	float speed = *(float *)&persist.UserData[2]*1000;	//workaround for mach3 speed

	printf("Mach3 Spindle Call, msg = %d, dir = %d, speed = %f\n",message, dir, speed); 		

	switch (message)
	{
		case EX_SPINSPEED:
			printf("UV LEDs ON for %f seconds\n",speed); 
			SetBit(63);
			float i;
			for (i=0; i<speed; i+=1.0) {
				printf("Countdown=%f\n",speed-i); 
				Delay_sec(1);
			}
			ClearBit(63);
			break;

		case EX_SPINON:
			printf("Spindle CW ON Speed=%f\n",speed); 
			//ClearBit(63);
			break;

		case EX_SPINOFF:
			printf("Spindle Stop\n");
//			Jog(0,0);		      	// StopMotion 
//			Jog(1,0);		      	// StopMotion 
//			Jog(2,0);		      	// StopMotion 
//			Jog(3,0);		      	// StopMotion 
//			Jog(4,0);		      	// StopMotion 
//			Jog(5,0);		      	// StopMotion 
//			ClearBit(63);						
			break;
	}
	return 0;
}
