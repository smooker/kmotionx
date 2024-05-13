#include "KMotionDef.h"

int main()
{
	int msg = persist.UserData[6];  // Mach3 notify Message 10000-10999

	double Xw  = *(double *)&persist.UserData[18];
	double Yw  = *(double *)&persist.UserData[20];
	double Zw  = *(double *)&persist.UserData[22];
	
	double x1  = *(double *)&persist.UserData[24];
	double x2  = *(double *)&persist.UserData[26];
	double y   = *(double *)&persist.UserData[28];
	

	printf("Mach3 Notify Call, Message = %d\n",msg); 
	
	printf("WORK COORDINATES: X=%f Y=%f Z=%f\n", Xw, Yw, Zw);
	printf("RLS  COORDINATES: X1=%f X2=%f Y=%f\n", x1, x2, y);
	
	//RLS  COORDINATES: X1=96.308594 X2=93.849854 Y=892.145508	
    //dx1=86.368408 dx2=83.906494 dy=122.145752	
	
	double offy  = 122.145996+0.032;
	double offx1 = 86.368408+0.014;
	double offx2 = 83.906494+0.014;
	
	double dy0 = y - offy + 20.0;
	double dx1=x1 - offx1;
	double dx2=x2 - offx2;
	
	printf("dx1=%f dx2=%f dy=%f\n", dx1, dx2, dy0); 
	
	FILE *f=fopen("C:\\temp\\kflop_precision test.txt","a+");
	fprintf(f, "Xw=%f\tYw=%f\tXr1=%f\tXr2=%f\tYr=%f\n", Xw, Yw, dx1, dx2, dy0); 
	fclose(f);

	//axis correction
	dy0 -= Yw;
	dx1*=1000;
	dx2*=1000;
	dy0*=1000;
	printf("dx1=%f dx2=%f dy=%f\n", dx1, dx2, dy0);
	
	//Delay_sec(0.1);
	////DisableAxis(0);
	////EnableAxisDest(0, dx1);
	//da se napravi izravniavane na x2 sys x1
	//DisableAxis(1);
	//EnableAxisDest(1, dy0);
	//MoveRel(
	
	printf("Return status to MACH3\n"); 
	WaitNextTimeSlice();

	persist.UserData[30]=1.0; 	// set flag that we are complete
	
	printf("Done\n");
	
	return 0;
}
