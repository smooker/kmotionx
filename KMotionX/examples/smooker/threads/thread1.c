#include "KMotionDef.h"


//RS232 FPGA Register Definitions

#define RS232_STATUS 0xc1 // Status Reg Address
#define RS232_DATA 0xc0 // 8 bit data read/write reg address
#define RS232_DATA_READY 0x01 // Data ready to read status mask
#define RS232_TRANSMIT_FULL 0x02// Transmit buffer full status mask

#define RS232_BAUD_REG 0xc1 // Set Baud rate 8-bit divisor Reg Address
#define RS232_BAUD_115200 ((16666666/115200/16)-1)// 8-bit divisor value to set 115200 baud
#define RS232_BAUD_57600 ((16666666/57600/16)-1) // 8-bit divisor value to set 57600 baud
#define RS232_BAUD_38400 ((16666666/38400/16)-1) // 8-bit divisor value to set 38400 baud
#define RS232_BAUD_19200 ((16666666/19200/16)-1) // 8-bit divisor value to set 19200 baud
#define RS232_BAUD_9600 ((16666666/9600/16)-1) // 8-bit divisor value to set 9600 baud
#define RS232_BAUD_4800 ((16666666/4800/16)-1) // 8-bit divisor value to set 4800 baud


// Defines axis 0, 1, 2 as simple step dir outputs
// enables them
// sets them as an xyz coordinate system for GCode

#define ESTOP_BIT 1032

#define ABIT 1029
#define BBIT 1030
#define CBIT 1031

#define ZBIT 1026
#define YBIT 1025
#define XBIT 1024

int checkSwitch(int bitIn)
{
	return ReadBit(bitIn);
}

void dot()
{
	ClearBit(62);
	int i;
	for (i=200; i>0;i--) {
		WaitNextTimeSlice();
		SetBit(62);
	}
	ClearBit(62);
	for (i=400; i>0;i--) {
		WaitNextTimeSlice();
		ClearBit(62);
	}	
}

void dash()
{
	ClearBit(62);
	int i;
	for (i=600; i>0;i--) {
		WaitNextTimeSlice();
		SetBit(62);
	}
	ClearBit(62);
	for (i=400; i>0;i--) {
		WaitNextTimeSlice();
		ClearBit(62);
	}	
}

void pause()
{
	int i;
	for (i=400; i>0;i--) {
		WaitNextTimeSlice();
		ClearBit(62);
	}	
}

void SendChar(char c)
{
	while (FPGA(RS232_STATUS) & RS232_TRANSMIT_FULL);
	FPGA(RS232_DATA) = c;
}

void ReceiveChar()
{
	// wait for data in buffer
	while ((FPGA(RS232_STATUS) & 1)==0);
	return FPGA(RS232_DATA);
}

int main() 
{
	printf("SmooReco 2024.01\n");
	
	//RS 232 part
	//FPGA(KAN_TRIG_REG)=2;	
	
	//SetBitDirection(45,1);
	//FPGA(RS232_BAUD_REG) = RS232_BAUD_115200;
	// FPGA(KAN_TRIG_REG) = 1; // enable Kanalog to get RS232 working
//	int i;
	
//	for (i=0;i<5;i++)
//	{
//		printf("Sending A\n");
//		printf("Sending %\n");
//		SendChar('A');
//		Delay_sec(0.5);
//	}	
	
	PauseThread(2);	
	PauseThread(3);	
	PauseThread(4);	
	PauseThread(5);	
	PauseThread(6);	
	PauseThread(7);	
	
	InitAux();
	AddKonnect(0,&VirtualBits,VirtualBitsEx);	
	
	
	//XMaster
	ch0->InputMode=NO_INPUT_MODE;
	ch0->OutputMode=STEP_DIR_MODE;
	ch0->Vel=30000.000000;
	ch0->Accel=400000.000000;
	ch0->Jerk=4000000.000000;
	ch0->P=0.000000;
	ch0->I=0.010000;
	ch0->D=0.000000;
	ch0->FFAccel=0.000000;
	ch0->FFVel=0.000000;
	ch0->MaxI=200.000000;
	ch0->MaxErr=1000000.000000;
	ch0->MaxOutput=200.000000;
	ch0->DeadBandGain=1.000000;
	ch0->DeadBandRange=0.000000;
	ch0->InputChan0=1;
	ch0->InputChan1=0;
	ch0->OutputChan0=1;
	ch0->OutputChan1=0;
	ch0->LimitSwitchOptions=0x0;
	ch0->InputGain0=1.000000;
	ch0->InputGain1=1.000000;
	ch0->InputOffset0=0.000000;
	ch0->InputOffset1=0.000000;
	ch0->invDistPerCycle=1.000000;
	ch0->Lead=0.000000;
	ch0->MaxFollowingError=1000000000.000000;
	ch0->StepperAmplitude=20.000000;
	//smooker
//	ch0->SoftLimitNeg=-1e+030;
//	ch0->SoftLimitPos=1e+030;
	ch0->BacklashMode=BACKLASH_LINEAR;	
//	ch0->BacklashMode=BACKLASH_OFF;	
	ch0->BacklashAmount=6;
	ch0->BacklashRate=200;

	ch0->iir[0].B0=1.000000;
	ch0->iir[0].B1=0.000000;
	ch0->iir[0].B2=0.000000;
	ch0->iir[0].A1=0.000000;
	ch0->iir[0].A2=0.000000;

	ch0->iir[1].B0=1.000000;
	ch0->iir[1].B1=0.000000;
	ch0->iir[1].B2=0.000000;
	ch0->iir[1].A1=0.000000;
	ch0->iir[1].A2=0.000000;

	ch0->iir[2].B0=0.000769;
	ch0->iir[2].B1=0.001538;
	ch0->iir[2].B2=0.000769;
	ch0->iir[2].A1=1.920810;
	ch0->iir[2].A2=-0.923885;
    EnableAxisDest(0, ch0->Dest);

	//Y
	ch1->InputMode=NO_INPUT_MODE;
	ch1->OutputMode=STEP_DIR_MODE;
	ch1->Vel=90000.000000;
	ch1->Accel=400000.000000;
	ch1->Jerk=4000000.000000;
	ch1->P=0.000000;
	ch1->I=0.010000;
	ch1->D=0.000000;
	ch1->FFAccel=0.000000;
	ch1->FFVel=0.000000;
	ch1->MaxI=200.000000;
	ch1->MaxErr=1000000.000000;
	ch1->MaxOutput=200.000000;
	ch1->DeadBandGain=1.000000;
	ch1->DeadBandRange=0.000000;
	ch1->InputChan0=0;
	ch1->InputChan1=0;
	ch1->OutputChan0=0;
	ch1->OutputChan1=0;
	ch1->LimitSwitchOptions=0x0;
	ch1->InputGain0=1.000000;
	ch1->InputGain1=1.000000;
	ch1->InputOffset0=0.000000;
	ch1->InputOffset1=0.000000;
	ch1->invDistPerCycle=1.000000;
	ch1->Lead=0.000000;
	ch1->MaxFollowingError=1000000000.000000;
	ch1->StepperAmplitude=20.000000;
	//smooker
//	ch1->SoftLimitNeg=-1e+030;
//	ch1->SoftLimitPos=1e+030;

	ch1->iir[0].B0=1.000000;
	ch1->iir[0].B1=0.000000;
	ch1->iir[0].B2=0.000000;
	ch1->iir[0].A1=0.000000;
	ch1->iir[0].A2=0.000000;

	ch1->iir[1].B0=1.000000;
	ch1->iir[1].B1=0.000000;
	ch1->iir[1].B2=0.000000;
	ch1->iir[1].A1=0.000000;
	ch1->iir[1].A2=0.000000;

	ch1->iir[2].B0=0.000769;
	ch1->iir[2].B1=0.001538;
	ch1->iir[2].B2=0.000769;
	ch1->iir[2].A1=1.920810;
	ch1->iir[2].A2=-0.923885;
    EnableAxisDest(1, ch1->Dest);

	//Z
	ch2->InputMode=NO_INPUT_MODE;
	ch2->OutputMode=STEP_DIR_MODE;
	ch2->Vel=90000.000000;
	ch2->Accel=400000.000000;
	ch2->Jerk=4000000.000000;
	ch2->P=0.000000;
	ch2->I=0.010000;
	ch2->D=0.000000;
	ch2->FFAccel=0.000000;
	ch2->FFVel=0.000000;
	ch2->MaxI=200.000000;
	ch2->MaxErr=1000000.000000;
	ch2->MaxOutput=200.000000;
	ch2->DeadBandGain=1.000000;
	ch2->DeadBandRange=0.000000;
	ch2->InputChan0=2;
	ch2->InputChan1=0;
	ch2->OutputChan0=2;
	ch2->OutputChan1=0;
	ch2->LimitSwitchOptions=0x0;
	ch2->InputGain0=1.000000;
	ch2->InputGain1=1.000000;
	ch2->InputOffset0=0.000000;
	ch2->InputOffset1=0.000000;
	ch2->invDistPerCycle=1.000000;
	ch2->Lead=0.000000;
	ch2->MaxFollowingError=1000000000.000000;
	ch2->StepperAmplitude=20.000000;
	//smooker
//	ch2->SoftLimitNeg=-1e+030;
//	ch2->SoftLimitPos=1e+030;

	ch2->iir[0].B0=1.000000;
	ch2->iir[0].B1=0.000000;
	ch2->iir[0].B2=0.000000;
	ch2->iir[0].A1=0.000000;
	ch2->iir[0].A2=0.000000;

	ch2->iir[1].B0=1.000000;
	ch2->iir[1].B1=0.000000;
	ch2->iir[1].B2=0.000000;
	ch2->iir[1].A1=0.000000;
	ch2->iir[1].A2=0.000000;

	ch2->iir[2].B0=0.000769;
	ch2->iir[2].B1=0.001538;
	ch2->iir[2].B2=0.000769;
	ch2->iir[2].A1=1.920810;
	ch2->iir[2].A2=-0.923885;
	EnableAxisDest(2, ch2->Dest);

	//AXIS A
	ch3->InputMode=NO_INPUT_MODE;
	ch3->OutputMode=STEP_DIR_MODE;
	ch3->Vel=90000.000000;
	ch3->Accel=400000.000000;
	ch3->Jerk=4000000.000000;
	ch3->P=0.000000;
	ch3->I=0.010000;
	ch3->D=0.000000;
	ch3->FFAccel=0.000000;
	ch3->FFVel=0.000000;
	ch3->MaxI=200.000000;
	ch3->MaxErr=1000000.000000;
	ch3->MaxOutput=200.000000;
	ch3->DeadBandGain=1.000000;
	ch3->DeadBandRange=0.000000;
	ch3->InputChan0=3;
	ch3->InputChan1=0;
	ch3->OutputChan0=3;
	ch3->OutputChan1=0;
	//ch3->OutputGain=-1.0;	//obryshtane na posokata
	ch3->LimitSwitchOptions=0x0;
	ch3->InputGain0=1.000000;
	ch3->InputGain1=1.000000;
	ch3->InputOffset0=0.000000;
	ch3->InputOffset1=0.000000;
	ch3->OutputGain=1.0;			//-1 CCW +1 CW
	ch3->invDistPerCycle=1.000000;
	ch3->Lead=0.000000;
	ch3->MaxFollowingError=1000000000.000000;
	ch3->StepperAmplitude=20.000000;
	//smooker
//	ch3->SoftLimitNeg=-1e+030;
//	ch3->SoftLimitPos=1e+030;

	ch3->iir[0].B0=1.000000;
	ch3->iir[0].B1=0.000000;
	ch3->iir[0].B2=0.000000;
	ch3->iir[0].A1=0.000000;
	ch3->iir[0].A2=0.000000;

	ch3->iir[1].B0=1.000000;
	ch3->iir[1].B1=0.000000;
	ch3->iir[1].B2=0.000000;
	ch3->iir[1].A1=0.000000;
	ch3->iir[1].A2=0.000000;

	ch3->iir[2].B0=0.000769;
	ch3->iir[2].B1=0.001538;
	ch3->iir[2].B2=0.000769;
	ch3->iir[2].A1=1.920810;
	ch3->iir[2].A2=-0.923885;
	EnableAxisDest(3, ch3->Dest);

	//AXIS B
	ch4->InputMode=NO_INPUT_MODE;
	ch4->OutputMode=STEP_DIR_MODE;
	ch4->Vel=90000.000000;
	ch4->Accel=400000.000000;
	ch4->Jerk=4000000.000000;
	ch4->P=0.000000;
	ch4->I=0.010000;
	ch4->D=0.000000;
	ch4->FFAccel=0.000000;
	ch4->FFVel=0.000000;
	ch4->MaxI=200.000000;
	ch4->MaxErr=1000000.000000;
	ch4->MaxOutput=200.000000;
	ch4->DeadBandGain=1.000000;
	ch4->DeadBandRange=0.000000;
	ch4->InputChan0=4;
	ch4->InputChan1=0;
	ch4->OutputChan0=4;
	ch4->OutputChan1=0;
	ch4->LimitSwitchOptions=0x0;
	ch4->InputGain0=-1.000000;
	ch4->InputGain1=-1.000000;
	ch4->InputOffset0=0.000000;
	ch4->InputOffset1=0.000000;
	ch4->invDistPerCycle=1.000000;
	ch4->Lead=0.000000;
	ch4->MaxFollowingError=1000000000.000000;
	ch4->StepperAmplitude=20.000000;
	//smooker
//	ch4->SoftLimitNeg=-1e+030;
//	ch4->SoftLimitPos=1e+030;

	ch4->iir[0].B0=1.000000;
	ch4->iir[0].B1=0.000000;
	ch4->iir[0].B2=0.000000;
	ch4->iir[0].A1=0.000000;
	ch4->iir[0].A2=0.000000;

	ch4->iir[1].B0=1.000000;
	ch4->iir[1].B1=0.000000;
	ch4->iir[1].B2=0.000000;
	ch4->iir[1].A1=0.000000;
	ch4->iir[1].A2=0.000000;

	ch4->iir[2].B0=0.000769;
	ch4->iir[2].B1=0.001538;
	ch4->iir[2].B2=0.000769;
	ch4->iir[2].A1=1.920810;
	ch4->iir[2].A2=-0.923885;
	EnableAxisDest(4, ch4->Dest);

	//AXIS C
	ch5->InputMode=NO_INPUT_MODE;
	ch5->OutputMode=STEP_DIR_MODE;
	ch5->Vel=90000.000000;
	ch5->Accel=400000.000000;
	ch5->Jerk=4000000.000000;
	ch5->P=0.000000;
	ch5->I=0.010000;
	ch5->D=0.000000;
	ch5->FFAccel=0.000000;
	ch5->FFVel=0.000000;
	ch5->MaxI=200.000000;
	ch5->MaxErr=1000000.000000;
	ch5->MaxOutput=200.000000;
	ch5->DeadBandGain=1.000000;
	ch5->DeadBandRange=0.000000;
	ch5->InputChan0=2;
	ch5->InputChan1=0;
	ch5->OutputChan0=5;
	ch5->OutputChan1=0;
	ch5->LimitSwitchOptions=0x0;
	ch5->InputGain0=1.000000;
	ch5->InputGain1=1.000000;
	ch5->InputOffset0=0.000000;
	ch5->InputOffset1=0.000000;
	ch5->invDistPerCycle=1.000000;
	ch5->Lead=0.000000;
	ch5->MaxFollowingError=1000000000.000000;
	ch5->StepperAmplitude=20.000000;
	//smooker
//	ch5->SoftLimitNeg=-1e+030;
//	ch5->SoftLimitPos=1e+030;
	
	ch5->iir[0].B0=1.000000;
	ch5->iir[0].B1=0.000000;
	ch5->iir[0].B2=0.000000;
	ch5->iir[0].A1=0.000000;
	ch5->iir[0].A2=0.000000;

	ch5->iir[1].B0=1.000000;
	ch5->iir[1].B1=0.000000;
	ch5->iir[1].B2=0.000000;
	ch5->iir[1].A1=0.000000;
	ch5->iir[1].A2=0.000000;

	ch5->iir[2].B0=0.000769;
	ch5->iir[2].B1=0.001538;
	ch5->iir[2].B2=0.000769;
	ch5->iir[2].A1=1.920810;
	ch5->iir[2].A2=-0.923885;
	EnableAxisDest(5, ch5->Dest);

//os 6 - slave X
	ch6->InputMode=NO_INPUT_MODE;
	ch6->OutputMode=STEP_DIR_MODE;
	ch6->Vel=90000.000000;
	ch6->Accel=400000.000000;
	ch6->Jerk=4000000.000000;
	ch6->P=1.000000;
	ch6->I=0.010000;
	ch6->D=0.000000;
	ch6->FFAccel=0.000000;
	ch6->FFVel=0.000000;
	ch6->MaxI=200.000000;
	ch6->MaxErr=1000000.000000;
	ch6->MaxOutput=200.000000;
	ch6->DeadBandGain=1.000000;
	ch6->DeadBandRange=0.000000;
	ch6->InputChan0=2;
	ch6->InputChan1=0;
	ch6->OutputChan0=6;
	ch6->OutputChan1=0;
	ch6->LimitSwitchOptions=0x0;
	ch6->InputGain0=1.000000;
	ch6->InputGain1=1.000000;
	ch6->InputOffset0=0.000000;
	ch6->InputOffset1=0.000000;
	ch6->invDistPerCycle=1.000000;
	ch6->Lead=0.000000;
	ch6->MaxFollowingError=1000000000.000000;
	ch6->StepperAmplitude=20.000000;
	//smooker
//	ch6->SoftLimitNeg=-1e+030;
//	ch6->SoftLimitPos=1e+030;
	ch6->BacklashMode=BACKLASH_LINEAR;	
//	ch5->BacklashMode=BACKLASH_OFF;	
	ch6->BacklashAmount=6;
	ch6->BacklashRate=200;

	ch6->iir[0].B0=1.000000;
	ch6->iir[0].B1=0.000000;
	ch6->iir[0].B2=0.000000;
	ch6->iir[0].A1=0.000000;
	ch6->iir[0].A2=0.000000;

	ch6->iir[1].B0=1.000000;
	ch6->iir[1].B1=0.000000;
	ch6->iir[1].B2=0.000000;
	ch6->iir[1].A1=0.000000;
	ch6->iir[1].A2=0.000000;

	ch6->iir[2].B0=0.000769;
	ch6->iir[2].B1=0.001538;
	ch6->iir[2].B2=0.000769;
	ch6->iir[2].A1=1.920810;
	ch6->iir[2].A2=-0.923885;
	
	ch6->MasterAxis=0;	//0 meaning X axis
	//ch6->MasterAxis=-1;
	ch6->SlaveGain=1.0;
	EnableAxisDest(6, ch6->Dest);

//os 7
	ch7->InputMode=NO_INPUT_MODE;
	ch7->OutputMode=STEP_DIR_MODE;
	ch7->Vel=90000.000000;
	ch7->Accel=400000.000000;
	ch7->Jerk=4000000.000000;
	ch7->P=0.000000;
	ch7->I=0.010000;
	ch7->D=0.000000;
	ch7->FFAccel=0.000000;
	ch7->FFVel=0.000000;
	ch7->MaxI=200.000000;
	ch7->MaxErr=1000000.000000;
	ch7->MaxOutput=200.000000;
	ch7->DeadBandGain=1.000000;
	ch7->DeadBandRange=0.000000;
	ch7->InputChan0=2;
	ch7->InputChan1=0;
	ch7->OutputChan0=7;
	ch7->OutputChan1=0;
	ch7->LimitSwitchOptions=0x0;
	ch7->InputGain0=1.000000;
	ch7->InputGain1=1.000000;
	ch7->InputOffset0=0.000000;
	ch7->InputOffset1=0.000000;
	ch7->invDistPerCycle=1.000000;
	ch7->Lead=0.000000;
	ch7->MaxFollowingError=1000000000.000000;
	ch7->StepperAmplitude=20.000000;
	//smooker
//	ch7->SoftLimitNeg=-1e+030;
//	ch7->SoftLimitPos=1e+030;

	ch7->iir[0].B0=1.000000;
	ch7->iir[0].B1=0.000000;
	ch7->iir[0].B2=0.000000;
	ch7->iir[0].A1=0.000000;
	ch7->iir[0].A2=0.000000;

	ch7->iir[1].B0=1.000000;
	ch7->iir[1].B1=0.000000;
	ch7->iir[1].B2=0.000000;
	ch7->iir[1].A1=0.000000;
	ch7->iir[1].A2=0.000000;

	ch7->iir[2].B0=0.000769;
	ch7->iir[2].B1=0.001538;
	ch7->iir[2].B2=0.000769;
	ch7->iir[2].A1=1.920810;
	ch7->iir[2].A2=-0.923885;
	EnableAxisDest(7, ch7->Dest);

	DefineCoordSystem8(0,1,2,3,4,5,-1,-1);

    printf("Watch for e-stop condition\n");
    //beeps
	dot();dot();dot();dash();pause();    
    
    //MoveRelAtVel(0,500,100);
    
    //E-STOP
    int prevestop=0;
    for (;;)  //loop forever
	{
		int nowestop = ReadBit(ESTOP_BIT);
		if (prevestop != nowestop) 
			printf("E-STOP  %d:%d\n", nowestop, prevestop);		
		WaitNextTimeSlice();
		// if ESTOP present disable any enabled Axis ??
		if (!nowestop && (nowestop != prevestop))
		{
			dash();dot();pause();  
			printf("DISABLE axis 0 to 5\n");
			if (ch0->Enable) DisableAxis(0);  // axis still enabled?  - Disable it
			if (ch1->Enable) DisableAxis(1);  // axis still enabled?  - Disable it
			if (ch2->Enable) DisableAxis(2);  // axis still enabled?  - Disable it
			if (ch3->Enable) DisableAxis(3);  // axis still enabled?  - Disable it
			if (ch4->Enable) DisableAxis(4);  // axis still enabled?  - Disable it
			if (ch5->Enable) DisableAxis(5);  // axis still enabled?  - Disable it
		}
		if (nowestop && (nowestop != prevestop) ) {
			dot();dash();pause();
			printf("Enable axis 0 to 5\n");
			EnableAxisDest(0, ch0->Dest);
			EnableAxisDest(1, ch1->Dest);
			EnableAxisDest(2, ch2->Dest);
			EnableAxisDest(3, ch3->Dest);
			EnableAxisDest(4, ch4->Dest);
			EnableAxisDest(5, ch5->Dest);
		}
		prevestop = nowestop;
		if (checkSwitch(ZBIT) == 0)
		{
			dot();dot();pause();
		}
		if (checkSwitch(YBIT) == 0)
		{
			dot();dot();pause();
		}
		if (checkSwitch(XBIT) == 0)
		{
			dot();dot();pause();
		}		
		//
		if (checkSwitch(ABIT) == 0)
		{
			dot();dot();pause();
		}
		if (checkSwitch(BBIT) == 0)
		{
			dot();dot();pause();
		}
		if (checkSwitch(CBIT) == 0)
		{
			dot();dot();pause();
		}
		
		//Delay_sec(0.1);
	}
	
	ThreadDone();
    
	printf("We can not go down here.. WARN!\n");    

    return 0;
}