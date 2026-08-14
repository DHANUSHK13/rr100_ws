cmake_minimum_required(VERSION 2.8.3)
project(victron_smart_shunt)

find_package(catkin REQUIRED COMPONENTS
  message_generation
  rospy
  std_msgs
)

########################################
## ROS messages, services and actions ##
########################################


## Generate added messages dependecies
generate_messages(
  DEPENDENCIES
  std_msgs
)

###################################
## catkin specific configuration ##
###################################

catkin_package(
  CATKIN_DEPENDS message_runtime
  CATKIN_DEPENDS rospy
  CATKIN_DEPENDS std_msgs
)

###########
## Build ##
###########

include_directories(
# include
  ${catkin_INCLUDE_DIRS}
)

#############
## Install ##
#############

## Mark executable scripts for installation
install(PROGRAMS
  scripts/vemppt_ros.py
  DESTINATION ${CATKIN_PACKAGE_PYTHON_DESTINATION}
)

install(DIRECTORY launch/ DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/launch)

catkin_install_python(PROGRAMS ${python_scripts_DIR} 
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
