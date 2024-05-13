#include "KMotionDef.h"
#define N 5

extern double CS0_TimeExecuted;

main()
{
	int i,k;
	double X0,Y0,Z0,T0,*p=gather_buffer;

	printf("Here0\n");

	//CS0_TimeExecuted=0.0;
	//while (CS0_TimeExecuted==0.0);	//wait till we Start

	printf("Here1\n");

	*p++ = 0.0;
	X0 = *p++ = ch0->Dest/1000;
	Y0 = *p++ = ch1->Dest/1000;
	Z0 = *p++ = ch2->Dest/1000;

	T0 = Time_sec();

	// Capture Data

	for (i=0; i<N-1; i++)
	{
		for (k=0; k<2; k++)
			WaitNextTimeSlice();
		*p++ = Time_sec() - T0;
		*p++ = ch0->Dest/1000;
		*p++ = ch1->Dest/1000;
		*p++ = ch2->Dest/1000;
	}

	p=gather_buffer;

	FILE *f=fopen("C:\\temp\\kflopdata.txt","wt");
	fprintf(f,"T,X,Y,Z\n"); //Header
	for (i=0; i<N; i++)
	{
		// round times to nearest servo tick
		p[0] = ((int)(p[0]/TIMEBASE + 0.5))*TIMEBASE;
		fprintf(f,"%16.9f,%16.6f,%16.6f,%16.6f\n",p[0],p[1],p[2],p[3]);
		p += 4;
	}
	fclose(f);
}