# KMotionX TODO

## CRITICAL — Multi-user /dev/shm problems

### Shared memory reference counter race condition
- `KMotionLocal.cpp:59,65` — `(*sharePtr)++` / `(*sharePtr)--` ne sa atomichni
- Dva procesa mogat da chetat/pishat ednоvremenno — counter se gubi
- Ako process crash-ne bez decrement — shared memory nikoga ne se izchistia
- Fix: `__sync_fetch_and_add()` ili `std::atomic<uint32_t>`

### Socket unlink fails for different user
- `KMotionServerX.cpp:303` — `unlink("/tmp/kmotionsocket")` failva s "Operation not permitted"
- Ako User A (root) e pushnal KMotionServer, User B ne mozhe da iztrie socket faila
- Posle `bind()` failva s "Address already in use" i serveryt umira
- README.txt go dokumentira — tova e realen problem na production mashinata
- Fix: socket v /run/kmotionx/ s grupa, ili proverka dali stariia server oshte zhivee (connect test predi unlink)

### No chmod after socket bind
- `KMotionServerX.cpp:316` — slеd bind() niama chmod()
- Socket file nasledqva umask permissions
- Drug user mozhe da ne mozhe da se svyrzhe
- Fix: `chmod(SOCK_PATH, 0666)` sled bind, ili grupa-baziran dostyp

## HIGH — Design problems

### Token lock e per-process, ne shared
- `KmotionIO.cpp:1274-1319` — `Token` e member variable na CKMotionIO
- Vseki process ima svoi Token=0, mozhe da vzeme lock nezavisimo
- Cross-process zashtita lipstva — raboтi samo zashtoto USB hardware serializes I/O
- Fix: Token v shared memory s inter-process mutex (pthread_mutex s PSHARED)

### CMutex ne raboti mejdu procesi
- `CMutex.cpp:67` — `std::recursive_timed_mutex` e process-local
- User A i User B imat otdelni mutex instancii
- Fix: `pthread_mutex_t` s `PTHREAD_PROCESS_SHARED` v mmap region

### Multiple KMotionServer instances
- Niama PID file ili advisory lock
- Dva usera mogat da pusnat KMotionServer ednоvremenno
- Fix: flock() na `/var/run/kmotionserver.pid`

## MEDIUM

### Shared memory 0666 permissions
- `KMotionLocal.cpp:35` — `shm_open(..., 0666)` — world read/write
- Po-dobre: grupa-baziran dostyp (0660 s obshta grupa)

### KMotionServer -reset e krhyk
- `KMotionServerX.cpp:247-251` — forsira sharePtr=1 bez proverka koi go polzva
- Mozhe da korumpira aktivni procesi

### Socket v /tmp
- `/tmp/kmotionsocket` — mozhe da ostane sled crash
- Niama avtomatichno pochиstvane
- Po-dobre: `/run/kmotionx/socket` s systemd/OpenRC tmpfiles

### TCP socket bez autentikacia
- `KMotionServerX.cpp:291-293` — slusha na INADDR_ANY (vsichki interfejsi)
- Niama parola ili access control
- Vseki v mrezhata mozhe da kontrolira CNC-to

## LOW

### Hardcoded paths
- `KMotionDLL.h:48` — `#define SOCK_PATH "/tmp/kmotionsocket"`
- Po-dobre: konfiguruem pyt ili XDG_RUNTIME_DIR

### No logging rotation
- Serveryt logva v syslog no niama structured logging

## Workaround za sega

Predi da se opravqt problemite, raboteshtоto reshenie e:
1. KMotionServer da se puska vinagi ot edin i sysht user
2. Ako "Address already in use": `rm /tmp/kmotionsocket` i restart
3. Ako shared memory e korumpirano: `KMotionServer -reset`
