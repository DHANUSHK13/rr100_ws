cmake_minimum_required(VERSION 2.8.3)
project(rr100_led)


find_package(catkin REQUIRED COMPONENTS
  geometry_msgs
  nav_msgs
  rospy
  std_msgs
)

file(GLOB python_scripts_DIR
    "scripts/*.py"
)

# catkin_python_setup()

catkin_package(
 CATKIN_DEPENDS geometry_msgs nav_msgs rospy std_msgs)


include_directories(
  ${catkin_INCLUDE_DIRS}
)

###INSTALL
install(DIRECTORY launch/
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/launch)

install(DIRECTORY scripts/
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/scripts)

catkin_install_python(PROGRAMS ${python_scripts_DIR} 
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})