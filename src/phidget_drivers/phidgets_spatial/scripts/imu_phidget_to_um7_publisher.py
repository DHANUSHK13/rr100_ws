#!/usr/bin/env python

import rospy
from sensor_msgs.msg import Imu
from geometry_msgs.msg import Vector3Stamped
import numpy as np
import tf
import math
from tf.transformations import euler_from_quaternion, quaternion_matrix, inverse_matrix, quaternion_from_matrix, euler_from_matrix
from copy import deepcopy

class ImuPhidgetPublisher:
    def __init__(self):
        self.listener = tf.TransformListener(True,rospy.Duration(1000))
        self.linear_acceleration = []
        self.angular_velocity = []
        self.ros_pub_imu = rospy.Publisher("/imu_out/data", Imu, queue_size=9999)
        self.ros_pub_rpy = rospy.Publisher("/imu_out/rpy", Vector3Stamped, queue_size=9999)

        self.ros_sub_imu = rospy.Subscriber("/imu_in/data", Imu, self.ros_cb_imu, queue_size=9999)

        
    def ros_cb_imu(self,msg):
        imu_out = deepcopy(msg)
        q = msg.orientation
        rpy = euler_from_quaternion([q.x,q.y,q.z,q.w])
        # print rpy
        vector = Vector3Stamped()
        vector.header = msg.header
        # vector.vector.x = rpy[0]
        # vector.vector.y = rpy[1]
        # vector.vector.z = rpy[2]
        
        # Remap to be identical to UM7
        vector.vector.x = rpy[1]
        vector.vector.y = rpy[0]
        vector.vector.z = -rpy[2]

        # Remap angular_velocity to match UM7
        imu_out.angular_velocity.x = msg.angular_velocity.x
        imu_out.angular_velocity.y = - msg.angular_velocity.y
        imu_out.angular_velocity.z = - msg.angular_velocity.z
        
        self.ros_pub_rpy.publish(vector)
        self.ros_pub_imu.publish(imu_out)
        

    


if __name__ == '__main__':

    rospy.init_node('imu_phidget_publisher')

    node = ImuPhidgetPublisher()
        
    rospy.spin()
