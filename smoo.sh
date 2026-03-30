#!/bin/bash
reset
killall -9 KMotionServer
./bin/KMotionServer -reset
./bin/smooconsole /dev/input/by-id/usb-_USB_Keyboard-event-kbd
