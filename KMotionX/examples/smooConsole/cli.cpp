// cli.cpp
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <CMutex.h>
#include "KMotionDLL.h" // KMOtion DLL Header
#include <linux/input.h>
//#include <KMotionDef.h>

#define MAX_PATH 256

CKMotionDLL *KM; // one instance of the interface class

int WaitForReady(int waittime);
int consoleCallback(const char *msg);
void errorCallback(const char *msg);
void ctrlc_handler(int signal);
void cleanup();
void cleanupAndExit(int exitcode);

void sendCommand(char* str)
{
    printf("sendCommand: %s\n", str);
    if (strlen(str) > 1)
    {
      if (KM->WaitToken(true, 1000) == KMOTION_LOCKED) // see if we can get access
      {
        //we need to set console callbacks for every call
        //if we start two kflopConsoles simultanously the last one setting the callbacks
        //will get all responses since they talk with the same board.
        // send command
        if (KM->WriteLineWithEcho(str))
        {
          KM->ReleaseToken();
          printf(">Command failed\n");
          cleanupAndExit(1);
        }

        // print all responses until we receive "Ready"
        if (WaitForReady(5000))
        {
          KM->ReleaseToken();
          printf("Timeout waiting for Ready\n");
          cleanupAndExit(1);
        }
        KM->ReleaseToken();
      }
      else
      {
        printf("Failed to get lock\n");
        // exit(1);
      }
    }
	  //if strlen
}

void ledproc()
{
  char setup_cfile[MAX_PATH];
  char tmp_path[MAX_PATH];
	int homing_thread = 3;
  char errMsg[MAX_LINE];
  char str[100];

  snprintf(tmp_path, MAX_PATH, "/home/smooker/src/KMotionX/KMotionX/examples/smooker/threads/thread3.c");
  realpath(tmp_path, setup_cfile);

   printf("Loading file %s to thread %d\n", setup_cfile, homing_thread);
  if (KM->CompileAndLoadCoff(setup_cfile, homing_thread, errMsg, MAX_LINE))
  {
      printf("Loading file %s to thread %d failed.\n%s\nExiting.\n", setup_cfile, homing_thread, errMsg);
      exit(1);
  }
  else {
      //snprintf(str, 100, "Execute%d\n", homing_thread);
      //KM->WriteLine(command);
			//sendCommand(str);
			printf("Loading file %s to thread %d COMPLETE!\n", setup_cfile, homing_thread);
  }
}


void homing()
{
  char setup_cfile[MAX_PATH];
  char tmp_path[MAX_PATH];
	int homing_thread = 4;
  char errMsg[MAX_LINE];
  char str[100];

  snprintf(tmp_path, MAX_PATH, "/home/smooker/src/KMotionX/KMotionX/examples/smooker/threads/thread4.c");
  realpath(tmp_path, setup_cfile);

   printf("Loading file %s to thread %d\n", setup_cfile, homing_thread);
  if (KM->CompileAndLoadCoff(setup_cfile, homing_thread, errMsg, MAX_LINE))
  {
      printf("Loading file %s to thread %d failed.\n%s\nExiting.\n", setup_cfile, homing_thread, errMsg);
      exit(1);
  }
  else {
      snprintf(str, 100, "Execute%d\n", homing_thread);
      //KM->WriteLine(command);
			sendCommand(str);
  }
}

int main(int argc, char *argv[])
{
    // Install Ctrl+C signal handler
    if (signal(SIGINT, ctrlc_handler) == SIG_ERR) {
        perror("Error setting up signal handler");
        return 1;
    }

	  int cnt = 0;

    int fd;
    if(argc < 2) {
        printf("usage: %s <device>\n", argv[0]);
        return 1;
    }
    fd = open(argv[1], O_RDONLY);
		int flags = fcntl(fd, F_GETFL, 0);
		fcntl(fd, F_SETFL, flags | O_NONBLOCK);

    struct input_event ev;

  char str[100];
  bool shiftDown = false;

  KM = new CKMotionDLL(0); // create as board 0
  int locations;
  int list[64];
  KM->ListLocations(&locations, list);
  printf("locations %d locid %d\n", locations, list[0]);

	//load thread1
  char setup_cfile[MAX_PATH];
  char tmp_path[MAX_PATH];
  snprintf(tmp_path, MAX_PATH, "/home/smooker/src/KMotionX/KMotionX/examples/smooker/threads/thread1.c");
  realpath(tmp_path, setup_cfile);

  char errMsg[MAX_LINE];
	int setup_thread = 1;

  printf("Loading file %s to thread %d\n", setup_cfile, setup_thread);
  if (KM->CompileAndLoadCoff(setup_cfile, setup_thread, errMsg, MAX_LINE))
  {
      printf("Loading file %s to thread %d failed.\n%s\nExiting.\n", setup_cfile, setup_thread, errMsg);
      exit(1);
  }
  else {
      snprintf(str, 100, "Execute%d\n", setup_thread);
      //KM->WriteLine(command);
			sendCommand(str);
  }

  usleep(1000000);
	ledproc();

  char response[MAX_LINE];
  if (KM->CheckKMotionVersion())
  {
    printf("Version check failed\n");
    cleanupAndExit(1);
  }

  if (KM->SetErrMsgCallback(errorCallback))
  {
    printf("Failed to register error callback\n");
  }

  if (KM->SetConsoleCallback(consoleCallback))
  {
    printf("Failed to register console callback\n");
  }

  if (KM->WaitToken(true, 1000) == KMOTION_LOCKED) // see if we can get access
  {
    // Get the firmware date from the KMotion Card which
    // will be in PT (Pacific Time)
    KM->ReleaseToken();
    if (KM->WriteLineReadLine("Version", response))
    {
      printf("Version check failed\n");
      cleanupAndExit(1);
    }
    else
    {
      printf("Version: %s\n", response);
    }
  }
  else
  {
    printf("Failed to get lock\n");
    cleanupAndExit(1);
  }

  //KM->ServiceConsole();

  printf("Connected.\n");

//  while (printf(">"), fgets(str, 100, stdin), !feof(stdin))
  while (true)
  //str[] = "jog0=200";
  //strcpy(str, "jog0=0\r\n");
  {
    read(fd, &ev, sizeof(struct input_event));

    if(ev.type == 1) {
        printf("key %i state %i\n", ev.code, ev.value);
				if (ev.code == 103 && ( ev.value == 2 || ev.value == 1) ) {		//Y UP ARROW
							int speed = 0;
							if (shiftDown) { speed = 300; } else {speed = 30000; }
							sprintf(str, "jog1=%d\n", speed);
							//strcpy(str, "jog1=30000\n");
							sendCommand(str);
				} else if (ev.code == 108 && ( ev.value == 2 || ev.value == 1) ) {  //Y DOWN ARROW
							int speed = 0;
							if (shiftDown) { speed = -300; } else {speed = -30000; }
							sprintf(str, "jog1=%d\n", speed);
							//strcpy(str, "jog1=-30000\n");
							sendCommand(str);
				} else if (ev.code == 105 && ( ev.value == 2 || ev.value == 1) ) {  //X LEFT ARROW
							int speed = 0;
							if (shiftDown) { speed = -300; } else {speed = -30000; }
							sprintf(str, "jog0=%d\n", speed);
						  //strcpy(str, "jog0=-30000\n");
							sendCommand(str);
				} else if (ev.code == 106 && ( ev.value == 2 || ev.value == 1) ) {   //X RIGHT ARROW
							int speed = 0;
							if (shiftDown) { speed = 300; } else {speed = 30000; }
							sprintf(str, "jog0=%d\n", speed);
							//strcpy(str, "jog0=30000\n");
							sendCommand(str);
				} else if (ev.code == 104 && ( ev.value == 2 || ev.value == 1) ) {   //Z PGUP/DN
							int speed = 0;
							if (shiftDown) { speed = 300; } else {speed = 3000; }
							sprintf(str, "jog2=%d\n", speed);
							//strcpy(str, "jog2=3000\n");
							sendCommand(str);
				} else if (ev.code == 109 && ( ev.value == 2 || ev.value == 1) ) {   //Z PGUP/DN
							int speed = 0;
							if (shiftDown) { speed = -300; } else {speed = -3000; }
							sprintf(str, "jog2=%d\n", speed);
							//strcpy(str, "jog2=-3000\n");
							sendCommand(str);
				} else if (ev.code == 102 && ( ev.value == 2 || ev.value == 1) ) {  //C HOME/END
					strcpy(str, "jog5=3000\n");
					sendCommand(str);
				} else if (ev.code == 107 && ( ev.value == 2 || ev.value == 1) ) {  //C HOME/END
					strcpy(str, "jog5=-3000\n");
					sendCommand(str);
				} else if (ev.code == 72 && ( ev.value == 2 || ev.value == 1) ) {   //A NUMPAD 8 
					strcpy(str, "jog3=30000\n");
					sendCommand(str);
				} else if (ev.code == 80 && ( ev.value == 2 || ev.value == 1) ) {   //A NUMPAD 2
					strcpy(str, "jog3=-30000\n");
					sendCommand(str);
				} else if (ev.code == 77 && ( ev.value == 2 || ev.value == 1) ) {   //B NUMPAD 6
					strcpy(str, "jog4=30000\n");
					sendCommand(str);
				} else if (ev.code == 75 && ( ev.value == 2 || ev.value == 1) ) {   //B NUMPAD 4
					strcpy(str, "jog4=-30000\n");
					sendCommand(str);
				} else if (ev.code == 57 && ( ev.value == 2 || ev.value == 1) ) {   //SPACE
					strcpy(str, "STOPIMMEDIATE0\n");
					sendCommand(str);
				} else if (ev.code == 59 && ( ev.value == 1) ) {   //F1_KEY
					//strcpy(str, "STOPIMMEDIATE0\n");
					//sendCommand(str);
					homing();
				} else if (ev.code == 60 && ( ev.value == 1) ) {   //F2_KEY LED
					strcpy(str,"SetPersistHex 0 55");
					sendCommand(str);
					strcpy(str,"SetPersistHex 1 5");
					sendCommand(str);
					strcpy(str, "EXECUTE3\n");
					sendCommand(str);
				} else if ( (ev.code == 42 | ev.code == 54 ) && ( ev.value == 1) ) {   //SHIFT_KEY
				  shiftDown=true;
				}

				//common case
				else if ( ev.code == 103 && ev.value == 0) {
					strcpy(str, "jog1=0\n");
					sendCommand(str);
				} 
				else if ( ev.code == 108 && ev.value == 0) {
					strcpy(str, "jog1=0\n");
					sendCommand(str);
				}
				else if ( ev.code == 105 && ev.value == 0) {
					strcpy(str, "jog0=0\n");
					sendCommand(str);
				} 
				else if ( ev.code == 106 && ev.value == 0) {
					strcpy(str, "jog0=0\n");
					sendCommand(str);
				}
				else if ( ev.code == 104 && ev.value == 0) {
					strcpy(str, "jog2=0\n");
					sendCommand(str);
				}
			  else if ( ev.code == 109 && ev.value == 0) {
					strcpy(str, "jog2=0\n");
					sendCommand(str);
				}
				else if ( ev.code == 107 && ev.value == 0) {
					strcpy(str, "jog5=0\n");
					sendCommand(str);
				}
			  else if ( ev.code == 102 && ev.value == 0) {
					strcpy(str, "jog5=0\n");
					sendCommand(str);
				}
				else if ( ev.code == 72 && ev.value == 0) {
					strcpy(str, "jog3=0\n");
					sendCommand(str);
				}
			  else if ( ev.code == 80 && ev.value == 0) {
					strcpy(str, "jog3=0\n");
					sendCommand(str);
				}
				else if ( ev.code == 75 && ev.value == 0) {
					strcpy(str, "jog4=0\n");
					sendCommand(str);
				}
			  else if ( ev.code == 77 && ev.value == 0) {
					strcpy(str, "jog4=0\n");
					sendCommand(str);
				}
				else if ( (ev.code == 42 | ev.code == 54 ) && ( ev.value == 0) ) {   //SHIFT_KEY
				  shiftDown=false;
				}
}

		cnt++;
	  if ( (cnt % 130) == 0 ) {
				strcpy(str, "DEST0\r");
				sendCommand(str);
				strcpy(str, "DEST6\r");
				sendCommand(str);

				strcpy(str, "DEST1\r");
				sendCommand(str);
				strcpy(str, "DEST2\r");
				sendCommand(str);
				strcpy(str, "DEST3\r");
				sendCommand(str);
				strcpy(str, "DEST4\r");
				sendCommand(str);
				strcpy(str, "DEST5\r");
				sendCommand(str);

				usleep(10000);
	  }

    //printf(": %s\n", response);
    if (strncmp(str, "exit", 4) == 0)
    {
      //break;
    }
    
    str[strlen(str) - 1] = '\0';

    if (KM->ServiceConsole())
    {
      printf(">ServiceConsole Failed\n");
    }

	  //sendCommand(str);
		usleep(10000);

  }
  //disconnect before exiting
  cleanup();
  return 0;
}

int WaitForReady(int waittime)
{
  int timeout;
  char buf[300];

  do
  {
    timeout = KM->ReadLineTimeOut(buf, waittime);
    if (!timeout)
      printf("%s", buf);
  } while (!timeout && strncmp(buf, "Ready\r\n", 7) != 0);

  return timeout;
}

int consoleCallback(const char *msg)
{
  printf("CONSOLE> %s", msg);
  return 0;
}
void errorCallback(const char *msg)
{
  printf("ERROR> %s\n", msg);
}

// Function to handle Ctrl+C signal
void ctrlc_handler(int signal) {
    printf("\nCtrl+C received. Cleaning up and exiting.\n");
    cleanupAndExit(0);
}
void cleanup() {
    // Perform cleanup tasks here
    // Example: Closing files, freeing memory, etc.

    KM->Disconnect();
    delete KM;
}
void cleanupAndExit(int exitcode) {

    cleanup();
    exit(exitcode);
}
