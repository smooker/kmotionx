#include "KMotionDef.h"

#define ABIT 1029
#define BBIT 1030
#define CBIT 1031

#define ZBIT 1026
#define YBIT 1025
#define XBIT 1024

int doAxisHome(int chAx, int bitIn)
{
	int exit = 0;
  DisableAxis(chAx);
	chan[chAx].SoftLimitNeg=-1e+030;
	chan[chAx].SoftLimitPos=1e+030;	
  EnableAxis(chAx);

  if (chAx == 0) {
		DisableAxis(6);
    ch6->MasterAxis=0;  //0 meaning X axis
		chan[6].SoftLimitNeg=-1e+030;
		chan[6].SoftLimitPos=1e+030;
    EnableAxis(6);
  }
	int incr = 50;
	
	if (chAx == 0) {		//X
		incr = 30;
	}
	if (chAx == 1) {		//Y
		incr = -50;
	}
	if (chAx == 2) {		//Z
		incr = -10;
	}
	if (chAx == 3) {		//A
		incr = -50;
	}
	if (chAx == 4) {		//B
		incr = -50;
	}	
	if (chAx == 5) {		//C
		incr = -10;
	}	

	//
	Jog(chAx,-300*incr);          	// start moving
	printf("Searching for %d switch...\n", bitIn);
	while (ReadBit(bitIn) == 1) ; 	// wait for switch (input #15) to change
	Jog(chAx,0);		      	// StopMotion
	while(!CheckDone(chAx));
	Delay_sec(0.5);
	//
	//
	Jog(chAx,300*incr);          	// start moving
	printf("Getting away from %d switch...\n", bitIn);
	while (ReadBit(bitIn) == 0) ; 	// wait for switch (input #15) to change
	Jog(chAx,0);		      	// StopMotion
	while(!CheckDone(chAx));
	Delay_sec(0.5);
	//

	printf("Switch %d found...\n", bitIn);
	MoveRelAtVel(chAx,incr*200,6000);
	while(!CheckDone(chAx))
	{ 
		WaitNextTimeSlice();
	}

	printf("Homing %d complete!\nDoing limits for axis %d\n", chAx, chAx);	

	DisableAxis(chAx);
	if (chAx == 1) {					//Y
		chan[chAx].SoftLimitNeg=-1000.0;
		chan[chAx].SoftLimitPos=772000.0;		//here smooker
		EnableAxisDest(chAx,772000);
	} else if (chAx == 0) {				//X
		chan[chAx].SoftLimitNeg=-1000.0;
		chan[chAx].SoftLimitPos=855000.0;		
		EnableAxisDest(chAx,0);			//MASTER
		chan[6].SoftLimitNeg=-1000.0;
		chan[6].SoftLimitPos=855000.0;		
		EnableAxisDest(6,0);				//SLAVE
	}else if (chAx == 2) {				//Z
		chan[chAx].SoftLimitNeg=-56000.0;
		chan[chAx].SoftLimitPos=0.0;
		EnableAxisDest(chAx,0);
	} else if (chAx == 3) {				//A
		chan[chAx].SoftLimitNeg=80000.0;	
		chan[chAx].SoftLimitPos=600000.0;
		EnableAxisDest(chAx,600000);
	} else if (chAx == 4) {
		chan[chAx].SoftLimitNeg=0.0;	//B
		chan[chAx].SoftLimitPos=300000.0;
		EnableAxisDest(chAx,300000);
	} else if (chAx == 5) {
		chan[chAx].SoftLimitNeg=-110000.0;	//C
		chan[chAx].SoftLimitPos=5.0;
		EnableAxisDest(chAx,0);
	}else {
		chan[chAx].SoftLimitNeg=-0.15;
		chan[chAx].SoftLimitPos=1e+030;	
		EnableAxisDest(chAx,0);		
	}
//		ch0->SoftLimitNeg=0.0;
//		ch0->SoftLimitPos=10000.0;
	return 0;
}

int main()
{
	printf("Home Call, flags = %d\n",0); 	
	
	Delay_sec(0.5);
	
	doAxisHome(5, CBIT);
	doAxisHome(2, ZBIT);

	//doAxisHome(3, ABIT);
	//doAxisHome(4, BBIT);

  //doAxisHome(6, XBIT);
  doAxisHome(0, XBIT);
	doAxisHome(1, YBIT);
//	doAxisHome(2, ZBIT);
  doAxisHome(4, BBIT);

	doAxisHome(3, ABIT);
//  doAxisHome(5, CBIT);

	Delay_sec(0.5);	
	printf("Homing complete!\n");
	return 0;
}
