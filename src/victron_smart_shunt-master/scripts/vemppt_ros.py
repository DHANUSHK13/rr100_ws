#!/usr/bin/env python3

"""
    This file is part of ros_mppt.
    ros_mppt is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    any later version.
    ros_mppt is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
    You should have received a copy of the GNU General Public License
    along with ros_mppt.  If not, see <https://www.gnu.org/licenses/>.
"""


import rospy
import time
import serial
import logging
from std_msgs.msg import Float32MultiArray, MultiArrayDimension


def create_dim(label):
    dim = MultiArrayDimension()
    dim.label = label
    dim.size = 1
    dim.stride = 1
    return dim


def init_msg():
    msg = Float32MultiArray()
    msg.layout.dim.append(create_dim("v_bat"))
    msg.layout.dim.append(create_dim("i_bat"))
    msg.layout.dim.append(create_dim("soc_bat"))
    msg.layout.dim.append(create_dim("p_bat"))
    msg.layout.dim.append(create_dim("ce_bat"))
    msg.layout.dim.append(create_dim("alarm"))

    for data in range(6):
        msg.data.append(-1)

    return msg


def sender():
    pub = rospy.Publisher('~info', Float32MultiArray, queue_size=1)
    rospy.loginfo("Vemppt_ros/sender - Init")
    r = rospy.Rate(10)
    msg = init_msg()
    first = False

    # Predefined values of msg
    ve_read = None
    rospy.loginfo("Vemppt_ros/sender - Starting serial read.")
    while not rospy.is_shutdown():
        
        try:
            ve_read = ser.readline().decode("utf-8")
        except:
            rospy.logdebug(
                'Vemppt_ros/sender - Skipping decoding from ve_read line: ' + ve_read)
            # break
    
        #sort by code names
        if ve_read is not None:
            if ve_read.startswith('V'):
                try:
                    parts = ve_read.split()
                    if len(parts) == 2 and parts[0] == 'V':  
                        value = int(parts[1]) 
                        msg.data[0] = value * 0.001
                except Exception as e:
                    rospy.logdebug('Vemppt_ros/sender - Exception ocurred in V', exc_info=True)  

            elif ve_read.startswith('I'):
                try:
                    parts = ve_read.split()
                    if len(parts) == 2 and parts[0] == 'I':  
                        value = int(parts[1]) 
                        msg.data[1] = value * 0.001
                except Exception as e:
                    rospy.logdebug('Vemppt_ros/sender - Exception ocurred in I', exc_info=True)  

            elif ve_read.startswith('SOC'):
                try:
                    parts = ve_read.split()
                    if len(parts) == 2 and parts[0] == 'SOC':  
                        value = int(parts[1]) 
                        msg.data[2] = value / 10.0
                except Exception as e:
                    rospy.logdebug('Vemppt_ros/sender - Exception ocurred in SOC', exc_info=True)   
                    
            elif ve_read.startswith('P'):
                try:
                    parts = ve_read.split()
                    if len(parts) == 2 and parts[0] == 'P':  
                        value = int(parts[1]) 
                        msg.data[3] = value * 1.0
                except Exception as e:
                    rospy.logdebug('Vemppt_ros/sender - Exception ocurred in P', exc_info=True) 
                    
            elif ve_read.startswith('CE'):
                try:
                    parts = ve_read.split()
                    if len(parts) == 2 and parts[0] == 'CE':  
                        value = int(parts[1]) 
                        msg.data[4] = value * 0.001
                except Exception as e:
                    rospy.logdebug('Vemppt_ros/sender - Exception ocurred in CE', exc_info=True) 
                    
            elif ve_read.startswith('Alarm'):
                try:
                    ve_read = ve_read.split("\t")

                    if "OFF" in ve_read:
                        msg.data[5] = float(0)
                    else:
                        msg.data[5] = float(1)
                except Exception as e:
                    rospy.logdebug('Vemppt_ros/sender - Exception ocurred in CE', exc_info=True) 
            
            else:
                rospy.logdebug('Vemppt_ros/sender - Value not used: ' + ve_read)

           
            # rospy.loginfo(msg)
            # if not first and msg.data[5] != -1:
            #     rospy.loginfo(
            #         "'Vemppt_ros/sender - First complete message was publish msg:\n"+str(msg))
            #     first = True
            pub.publish(msg)


if __name__ == '__main__':

    rospy.init_node(name="vemppt_ros", anonymous=True, log_level=rospy.INFO)
    udev = rospy.get_param("~udev", "/dev/ttyUSB0")
    

    ser = None
    try:
        ser = serial.Serial(udev, 19200, timeout=10)
        logging.info(f"Successfully opened serial port: {ser.name}")
        sender()
    except serial.SerialException as e:
        logging.error(f"Vemppt_ros/main - Error in serial opening: {str(e)}")
    except rospy.ROSInterruptException:
        logging.info("ROS node interrupted.")
    except Exception as e:
        logging.error(f"Vemppt_ros/main - Unexpected error: {str(e)}")
    finally:
        if ser is not None and ser.is_open:
            ser.close()
            logging.info("Serial port closed.")
