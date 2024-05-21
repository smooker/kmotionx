May  9 04:25:14 rekombi chronyd[1602]: Received KoD RATE from 195.85.215.215
May  9 08:26:11 rekombi KMotionServer[512]: KMotionServer started 
May  9 08:26:11 rekombi KMotionServer[512]: unlink: Operation not permitted
May  9 08:26:11 rekombi KMotionServer[512]: bind: Address already in use
May  9 08:26:11 rekombi KMotionServer[512]: bind
May  9 08:26:50 rekombi su[520]: (to root) smooker on pts/1
May  9 08:26:50 rekombi su[520]: pam_unix(su:session): session opened for user root(uid=0) by smooker(uid=1000)
May  9 08:27:23 rekombi KMotionServer[533]: KMotionServer started 
May  9 08:27:23 rekombi KMotionServer[533]: Main Thread. Waiting for a connection...
May  9 08:27:23 rekombi KMotionServer[533]: Main Thread. Connected descriptor 40 (local)
May  9 08:27:23 rekombi KMotionServer[533]: Main Thread. Spawning worker
May  9 08:27:23 rekombi KMotionServer[533]: Main Thread. Waiting for a connection...
May  9 08:27:23 rekombi KMotionServer[533]: The ID of this of this thread is: 538
May  9 08:27:23 rekombi KMotionServer[533]: Worker Thread. Nr of Clients when entered 1
May  9 08:27:23 rekombi KMotionServer[533]: Worker Thread. Inside Thread 40

May  9 08:27:46 rekombi KMotionServer[533]: Worker Thread. received 0 bytes
May  9 08:27:46 rekombi KMotionServer[533]: Worker Thread. Exiting thread 40
May  9 08:27:46 rekombi KMotionServer[533]: Worker Thread. Nr of clients left 0
May  9 08:27:46 rekombi KMotionServer[533]: Main Thread. Closing server
May  9 08:27:55 rekombi su[520]: pam_unix(su:session): session closed for user root





v4l2-ctl -d /dev/video0 --verbose --set-fmt-video=width=1920,height=1080,pixelformat=MJPG
mpv -v --demuxer-lavf-format=video4linux2 --demuxer-lavf-o=input_format=mjpeg --profile=low-latency --untimed --no-border  av://v4l2:/dev/video0
