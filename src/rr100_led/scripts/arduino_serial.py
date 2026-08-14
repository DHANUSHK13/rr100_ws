#!/usr/bin/env python

import threading
from time import sleep, perf_counter
import serial
import rospy
from std_msgs.msg import ColorRGBA, Int8, UInt8, Bool, Empty
import contextlib
import rospkg


class ArduinoSerial():
    def __init__(self):
        
        rospack = rospkg.RosPack()
        package_path = rospack.get_path('rr100_led')

        self.serial_lock = threading.Lock()
        self.prev_led_dome_ = ColorRGBA(0,0,0,0)

        self.write_time = 0.0
        # self.flag = False
        self.read_time = 0.0
        self.timeout = 1

        #open serial port 
        self.ser = None
        try:        
            self.ser = serial.Serial(port="/dev/arduino", baudrate=9600, timeout=0.01)
        except Exception as e:
            rospy.logerr("error open serial port: " + str(e))
            exit()

        #Pubs
        self.ros_pub_docked_ = rospy.Publisher('/arduino/docked',Bool , queue_size = 1, latch=True)
        self.ros_pub_temperature_ = rospy.Publisher('/rr100/temperature',Int8 , queue_size = 1, latch=False)
        self.ros_pub_humidity_ = rospy.Publisher('/rr100/humidity',Int8 , queue_size = 1, latch=False)
        self.ros_pub_temperature_ext_ = rospy.Publisher('/rr100/temperature_ext',Int8 , queue_size = 1, latch=False)
        self.ros_pub_humidity_ext_ = rospy.Publisher('/rr100/humidity_ext',Int8 , queue_size = 1, latch=False)


        # subs
            #LED
        self.ros_sub_led_dome_  = rospy.Subscriber("/set_led/state", ColorRGBA, self.cb_set_led_dome)
        self.ros_sub_get_dock = rospy.Subscriber('/get_dock', Empty, self.cb_get_dock)
        self.ros_sub_exit_dock = rospy.Subscriber('/rr100/exit_robopad', Empty, self.cb_exit_dock)
        # self.ros_sub_led_debug = rospy.Subscriber('/get_led_debug', Empty, self.cb_get_led_debug)
        #self.ros_sub_brightness = rospy.Subscriber('/set_brightness', UInt8, self.cb_set_brightness)
        self.cpt_led_dome_ = 0
        self.freq_factor = 10


        self.color_led_dome_ = ColorRGBA(255, 80, 0, 0)

            #brakes
        self.ros_sub_brakes = rospy.Subscriber('/set_brakes', Bool, self.cb_set_brakes)
        #rospy.Timer(rospy.Duration(1), self.heartbeat)

        rospy.loginfo("ArduinoSerial/init - Starting Arduino Serial loop.")
        self.loop()

    # def heartbeat(self, event):
    #     with self.serial_lock:
    #         self.ser.write(bytes('HB:1\n','utf-8'))
    #         rospy.sleep(0.01)
    #     rospy.loginfo("ArduinoSerial/heartbeat - HB sent.")


    def colorRGBA_compare(self, data_a, data_b):
        if data_a.r != data_b.r :
            #print("False")
            return False
        elif data_a.g != data_b.g:
            #print("False")
            return False 
        elif data_a.b != data_b.b:
            #print("False")
            return False 
        elif data_a.a != data_b.a:
            #print("False")
            return False 
        else: 
            return True


    def cb_set_led_dome(self, msg):
        #self.cpt_led_dome_ += 1
        if not self.colorRGBA_compare(msg, self.prev_led_dome_) :
        #if self.cpt_middle == self.freq_factor :
            #self.cpt_led_dome_ = 0
            #print(msg)
            r = str(int(msg.r))       
            g = str(int(msg.g))
            b = str(int(msg.b))
            a = str(int(msg.a))
            data = 'LD:'+ r + ',' + g + ',' + b + ',' + a + '\n'
            #start = perf_counter()
            with self.serial_lock:
                self.ser.write(bytes(data,'utf-8'))
                rospy.sleep(0.01)
            #rospy.loginfo("ArduinoSerial/cb_set_led_dome - data : " + data)
            #stop = perf_counter()
            #delta = stop-start
            #self.write_time += delta
            self.prev_led_dome_ = msg
            #rospy.loginfo("ArduinoSerial/cb_set_middle_led- self.write_time : " + f'{round(delta,5):.6f}' + "s")

    # def cb_set_brightness(self, msg):
    #     #print(msg)
    #     data = 'BR:'+ str(msg.data) + '\n'
    #     # start = perf_counter()
    #     with self.serial_lock:
    #         self.ser.write(bytes(data,'utf-8'))
    #         rospy.sleep(0.01)
    #     rospy.loginfo("ArduinoSerial/cb_set_brightness - data : " + data)
    #     # stop = perf_counter()
    #     # delta = stop-start
    #     # self.write_time += delta
    #     # rospy.loginfo("ArduinoSerial/cb_set_brightness- self.write_time : " + f'{round(delta,5):.6f}' + "s")

    def cb_get_led_debug(self, msg):
        #print(msg)
        data = 'RQ:LD\n'
        # start = perf_counter()
        with self.serial_lock:
            self.ser.write(bytes(data,'utf-8'))
            rospy.sleep(0.01)
        #rospy.loginfo("ArduinoSerial/cb_get_led_debug - data : " + data)

    
    def cb_get_dock(self, msg):
        #print(msg)
        data = 'RQ:DK\n'
        # start = perf_counter()
        with self.serial_lock:
            self.ser.write(bytes(data,'utf-8'))
            rospy.sleep(0.01)
        #rospy.loginfo("ArduinoSerial/cb_get_dock - data : " + data)
    
    def cb_exit_dock(self, msg):
        #print(msg)
        data = 'EX:\n'
        # start = perf_counter()
        with self.serial_lock:
            self.ser.write(bytes(data,'utf-8'))
            rospy.sleep(0.01)
        #rospy.loginfo("ArduinoSerial/cb_exit_dock - data : " + data)

    def cb_set_brakes(self, msg):
        #self.flag = True
        #print(msg)
        if (msg.data):
            data = 'BK:1\n'
        else:
            data = 'BK:0\n'
        # start = perf_counter()
        with self.serial_lock:
            self.ser.write(bytes(data,'utf-8'))
            rospy.sleep(0.01)
        #rospy.loginfo("ArduinoSerial/cb_set_brakes - data : " + data)
            #print(data)
        # stop = perf_counter()
        # delta = stop-start
        # self.write_time += delta
        # self.flag = False
        # rospy.loginfo("ArduinoSerial/cb_set_brakes- self.write_time : " + f'{round(delta,5):.6f}' + "s")
        # #rospy.loginfo("ArduinoSerial/cb_set_brakes - " + data)
        
    def loop(self):
        while not rospy.is_shutdown():            
            #self.ser.flushInput()
            # start = perf_counter()
            received = b'0'
            line=bytearray()
            while received != b'\n' and not rospy.is_shutdown():
                with self.serial_lock:
                    received = self.ser.read()
                line.extend(received)
            # stop = perf_counter()
            # delta = stop-start
            # self.read_time += delta
            if not rospy.is_shutdown(): 
                # rospy.loginfo("ArduinoSerial/loop- self.readtime : " + str(line) + ", "+ f'{round(0,5):.6f}' + "s")
                if len(line) != 0:
                    self.decode_and_publish(line)
            sleep(0.01)
        try:
            if self.ser != None:
                self.ser.close()
                rospy.loginfo("ArduinoSerial/loop- Closing serial port, exiting program")
        except Exception as e:
            rospy.logerr("ArduinoSerial/loop - Error closing serial port: " + str(e))       


    def decode_and_publish(self, line):
        try :
            parts = line.decode('ascii').strip().split(":")
            if len(parts) == 2:              
                #rospy.loginfo("ArduinoSerial/loop - " + str(parts))
                try:
                    code, values = parts
                    
                    if code == 'TP' :
                        value = int(values) #only int or bools
                        msg = Int8(value)
                        self.ros_pub_temperature_.publish(msg)
                    elif code == 'TX' :
                        value = int(values) #only int or bools
                        msg = Int8(value)
                        self.ros_pub_temperature_ext_.publish(msg)
                    elif code == 'HM' :
                        value = int(values) #only int or bools
                        msg = Int8(value)
                        self.ros_pub_humidity_.publish(msg)
                    elif code == 'HX' :
                        value = int(values) #only int or bools
                        msg = Int8(value)
                        self.ros_pub_humidity_ext_.publish(msg)
                    elif code == 'DK' :
                        value = int(values) #only int or bools
                        msg = Bool(value)
                        self.ros_pub_docked_.publish(msg)
                    elif (code == 'LD') :
                        nb = values.count(',')
                        if nb != 3 :
                            rospy.logerr("ArduinoSerial/loop - Bad number of comma : " + str(values))
                        else :
                            rospy.logwarn("ArduinoSerial/loop - Recv : " + code + ":" + str(values))
                    else:
                        #rospy.logwarn_throttle(60,"ArduinoSerial/loop - Unknown code: " + str(parts))
                        rospy.logwarn("ArduinoSerial/loop - Unknown code: " + str(parts))
                except ValueError:
                    rospy.logerr("ArduinoSerial/loop - ValueErr : " + str(parts) + str(ValueError))
        except Exception as e :
            rospy.logerr("ArduinoSerial/loop - Line error : " + str(e) + ", line : " + str(line))

if __name__ == '__main__':
    rospy.init_node('arduino_serial')

    nh = ArduinoSerial()
    rospy.spin()
