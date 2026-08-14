# LEDs status driver

Before run this node you need to install rosserial
```bash
sudo apt-get install ros-kinetic-rosserial-arduino
sudo apt-get install ros-kinetic-rosserial
```

You also need to add the rules/25-arduino.rules file in /etc/udev/rules.d folder.

If you want to modify the code on your computer you also need to install the arduino IDE (https://www.arduino.cc/en/Main/Software) and add the roslib librairies :
```bash
cd <arduinosketchbook>/libraries
rm -rf ros_lib
rosrun rosserial_arduino make_libraries.py
```

You also need to add the adafruit neopixel librairie, In the arduino IDE:
~~~
Sketch >Include Library > Manage Libraries
~~~
In the text input box type "Neopixel". Look for "Adafruit NeoPixel by Adafruit", then click on the Install button. 


This package have only one arduino node (/script/led_state/led_state.ino) which suscribe at four topic, one for each leds indicator and one for the brightness. On the three leds topics there are std_msgs/ColorRGBA. The A value represent the blinking time in millisecond.

The RGB value are between 0 and 255. On the brightness topic there is std_msgs_UInt8 with a value between 0 and 255 too.

At this point, there are three led indicator controled by three topics and one topic for bightness: 
- one for state of the robot (topic : set_led/state)
- one for battery level (topic : set_led/battery)
- one for ? (topic : set_led/)
- brightness (topic set_brightness)

When your Arduino is connected to your computer, with the led_state.ino program on it. You need to add the *leds_status.launch* file in one of your ROS pacakges. 
And then :
```bash
roslaunch [your_package_name] leds_status.launch 
```

If you want to flash the program on the arduino without using arduino IDE, in the scripts/led_state folder there are two hex file. 
One for flashing the program with bootloader (if you use an ISCP programmer), one without the bootloader (flashing over usb UART).

Before flashing, you need to isntall avrdude if you don't have it :
```bash
sudo apt-get install avrdude
```
For flashing the prgram in you arduino you just need to plug your arduino at the computer, go to the /leds_status/scripts folder and type
```bash
avrdude -C avrdude.conf -v -p atmega328p -c arduino -P /dev/ttyUSB0 -b 115200 -D -U flash:w:led_state/led_state.ino.eightanaloginputs.hex:i
```

For changing the ID product of the ardunio, you need to go in the /rules/config/ft232r_prog-1.24/ and type :
```bash
make
```
then type :
```bash
sudo ./ft232r_prog --old-pid 0x6001 --new-pid 0x6002
```
then unplug and plug the device and run lsusb to check.

More informations about ROS on arduino : http://wiki.ros.org/rosserial_arduino/Tutorials
More informations about Adafruit neopixel leds :
https://learn.adafruit.com/adafruit-neopixel-uberguide/arduino-library-installation