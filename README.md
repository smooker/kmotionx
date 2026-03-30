KMotionX
========

Linux/Unix (Mac OS) port of Dynomotions KMotion

KMotionX is a port to Dynomotions KMotion libraries.
This is just the core functionality of the libraries. I think it's all there an no features should be missing.
Please raise an issue if you find something.
The complicated features found in CNC control applications such as KMotionCNC is not in this repository. 
See [KMotionXCNC](https://github.com/parhansson/KMotionXCNC "CNC application")

#### Current status KMotion 5.3.2

Runs on Linux and Mac OS.

Ported libraries and executables
KMotionDLL.dll -> libKMotion
GCodeInterpreter.dll -> libGCodeInterpeter
KMotionServer.exe -> KMotionServer
TCC.exe > tcc67


See it in action on youtube
https://www.youtube.com/watch?v=oPTJwcre0hA

## Build and install
This guide contains four sections. How to install on Mac OS X, Ubuntu, Rasbian (Raspberry Pi) and a common section for KMotion libraries.

Setup and install required dependencies on your platform

[Mac OS X](KMotionX/doc/MacOSX.md)

[Ubuntu](KMotionX/doc/Ubuntu.md)

[Raspberry Pi](KMotionX/doc/RaspberryPi.md)

## Install TI compiler

[Download compiler](https://www.ti.com/tool/C6000-CGT)

## Install KMotionX

###### 1. Build KMotionX
Install git if not already installed
```
sudo apt-get install git
```

Clone repository
```
git clone https://github.com/parhansson/KMotionX.git
```

```
cd KMotionX
```
Configure build for your platform and flavours
```
./configure
```
Build project
```
make
```
Install project (some platforms (MacOS) do not require 'sudo' just make install')
```
sudo make install
```

###### 2. Install KFLOP device rules (Linux only)
This will install a rule that tell your system to grant read and write access to the kflop device for users in group "plugdev"
If your user is not in that group fix users groups or change the rule before pluging the device in.
```
sudo cp KMotionX/usb/etc/udev/rules.d/10.kflop.rules /etc/udev/rules.d/
```

###### 3. Execute examples or install [KMotionXCNC](https://github.com/parhansson/KMotionXCNC "CNC application")
Plug in your KFlop to an available USB port.
KMotionServer will start automatically in background when needed.
When KMotionDLL is rebuilt make sure to kill running server 'killall KMotionServer'

Start executeGCode example
```
cd bin
./executeGCode
```

## Extra

[It still doesn't work. Troubleshoot](KMotionX/doc/Troubleshooting.md)

[Advanced stuff](KMotionX/doc/Advanced.md)

---

# SCteam Analysis — Issues & Improvement Plan (2026-03-30)

## KMotionServer — Multi-user & /dev/shm problems

### CRITICAL: Shared memory race condition
`KMotionLocal.cpp:59,65` — reference counter `(*sharePtr)++` / `(*sharePtr)--` is not atomic.
Two processes can read-modify-write simultaneously, corrupting the counter.
If a process crashes without decrementing, `/dev/shm/kmxShared` is never cleaned up.
Only recovery: `KMotionServer -reset`.

**Fix:** `__sync_fetch_and_add(sharePtr, 1)` or `std::atomic<uint32_t>`.

### CRITICAL: Socket ownership blocks other users
`KMotionServerX.cpp:303` — `unlink("/tmp/kmotionsocket")` fails with "Operation not permitted"
when a different user tries to restart KMotionServer. Then `bind()` fails with
"Address already in use" and the server exits. Documented in `README.txt` log.

**Fix:** Socket in `/run/kmotionx/` with group permissions. Or connect-test before unlink
to check if old server is still alive.

### CRITICAL: No chmod after socket bind
`KMotionServerX.cpp:316` — socket inherits umask permissions. Other users can't connect.

**Fix:** `chmod(SOCK_PATH, 0660)` after bind, shared group for all CNC users.

### HIGH: Token lock is per-process only
`KmotionIO.cpp:1274-1319` — `Token` is a CKMotionIO member variable.
Each process starts with Token=0 and can lock independently. No cross-process protection.
Works only because USB hardware serializes I/O at physical layer.

**Fix:** Token in shared memory with `pthread_mutex_t` + `PTHREAD_PROCESS_SHARED`.

### HIGH: CMutex not shared across processes
`CMutex.cpp:67` — `std::recursive_timed_mutex` is process-local only.

### HIGH: Multiple KMotionServer instances possible
No PID file or advisory lock. Two users can start separate instances.

**Fix:** `flock()` on `/var/run/kmotionserver.pid`.

### MEDIUM: TCP socket without authentication
`KMotionServerX.cpp:291` — listens on `INADDR_ANY`. No access control.
Anyone on the network can send commands to the CNC.

### Current workaround
1. Always start KMotionServer from the same user
2. "Address already in use" → `rm /tmp/kmotionsocket` and restart
3. Corrupted shared memory → `KMotionServer -reset`

---

## KFlop Firmware Threads

Thread C files (`threads/thread1.c` — `thread7.c`) compiled to COFF and loaded onto KFlop DSP.

### Thread 1 — System Master
Initializes all 8 axes (X, Y, Z, A, B, C + 2 slave). Configures step/direction,
IIR filters, backlash compensation. Axis 6 = slave of Axis 0 (dual X-carriage).
Monitors E-STOP (GPIO 1032), Morse code LED feedback (GPIO 62-63).

**Issues:**
- E-STOP logic appears inverted — verify active-low convention
- Backlash values hardcoded per axis, not configurable
- No frequency control in main loop beyond `WaitNextTimeSlice()`

### Thread 3 — UV LED Control
Plugin triggered by Mach3 via `persist.UserData[0]` (code 0x55). Sets GPIO 63 for
duration from `persist.UserData[1]`.

### Thread 4 — Homing Routine
`doAxisHome(chAx, bitIn)` — jog toward limit switch, back off, re-approach.
Sets soft limits. Currently only homes X and Y (A/B/C commented out).

**Issues:**
- Hardcoded jog speeds and step counts per axis
- No error recovery if limit switch not triggered (infinite loop)
- Soft limits hardcoded: X=855000, Y=770000, Z=-56000 steps

### Thread 5 — Data Logger
5 samples of X/Y/Z position to `C:\temp\kflopdata.txt`. Very limited.

### Thread 6 — Precision Correction
Reads coordinates from `persist.UserData[18-29]`, calculates dual X-carriage
alignment correction, logs to `C:\temp\kflop_precision test.txt`.

### Threads 2, 7 — Empty placeholders

### Inter-thread issues
- No locking between threads despite shared axis config (ch6 modified by thread1 and thread4)
- `persist.UserData` shared without synchronization
- Hardcoded Windows paths `C:\temp\` — won't work on Linux
- Thread 5 and 6 are diagnostic — limited usefulness in production

### Thread improvement plan
- [ ] Error handling in homing — timeout if switch not found
- [ ] Configurable soft limits (not hardcoded)
- [ ] Replace `C:\temp\` with configurable path
- [ ] Inter-thread sync for shared axis config
- [ ] Enable A/B/C homing
- [ ] Acceleration profiles for homing jog

---

## TI/TCC DSP Compiler Pipeline

Two compiler paths for thread C files → COFF object code → KFlop C67x DSP:

### TCC67 (default) — Embedded Tiny C Compiler
- Source: `TCC67/tcc.cpp` + `TCC67/WriteCoff.cpp`
- Compiles C to COFF directly (no external tools)
- Output: `.out` COFF file, magic `0x00c2`, target C6x
- Sections: `.text`, `.data`, `.bss`, `.const`, `.cinit`

### TI cl6x (optional) — Texas Instruments C6000 Compiler
- `DSP_KFLOP/c6000_7.4.24/bin/cl6x.exe` (KFLOP)
- `DSP_KOGNA/ccsv7/.../c6000_7.4.21/bin/cl6x.exe` (KogNA)
- Activated by `#pragma TI_COMPILER(OptLevel, MaxSize)` in first line
- Target: `-mv6710`, memory model: `-mu -ml3 --mem_model:data=far`
- Optimization levels 0-3

**Note:** `cl6x.exe` is a Windows binary. On Linux, either use TCC67 or install
native TI CGT from https://www.ti.com/tool/C6000-CGT

### Compilation flow
```
source.c → check first line for #pragma TI_COMPILER
  ├─ YES → cl6x compile (.obj) → cl6x link (LinkTemplate.cmd) → .out
  └─ NO  → TCC67 compile → WriteCoff() → .out
                    ↓
         LoadCoff() → mem_write("LOADDATA {addr} {nbytes}") → USB → KFlop DSP
```

### Linker template (DSP_KFLOP/LinkTemplate.cmd)
- Entry: `___user_init`
- Links against `DSPKFLOP.sym` (firmware symbol table)
- Memory: IRAM (internal) + USER_SA (per-thread space)
- Address: `USER_PROG_ADDRESS + (thread-1) * MAX_USER_PROG_SIZE`

### COFF loader (COFFMAIN.cpp)
- Originally from TI, adapted for KMotionX
- `mem_write()` sends hex data via USB: `LOADDATA {addr:X} {nbytes:X}`
- Token-based serialization: `WaitToken()` / `ReleaseToken()`

### Compiler improvement plan
- [ ] Native Linux TI compiler (cl6x) instead of Windows .exe
- [ ] TCC67: basic optimization (constant folding, dead code elimination)
- [ ] Better error messages with line numbers
- [ ] Multi-file compilation support for TCC67
- [ ] Validate COFF output against TI objdump
- [ ] Remove 59MB NDP462 .exe from repo (LFS or delete)
