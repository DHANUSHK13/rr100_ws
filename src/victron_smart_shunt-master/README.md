# MPPT ROS Package
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![made-with-python](https://img.shields.io/badge/Made%20with-Python-1f425f.svg)](https://www.python.org/)
[![Maintenance](https://img.shields.io/badge/Maintained%3F-yes-green.svg)](https://github.com/AaronPB/ros_mppt/graphs/commit-activity)
[![Documentation Status](https://readthedocs.org/projects/ansicolortags/badge/?version=latest)](http://wiki.ros.org/ros_mppt)
[![Build Status](http://build.ros.org/job/Kdev__ros_mppt__ubuntu_xenial_amd64/badge/icon)](http://build.ros.org/job/Kdev__ros_mppt__ubuntu_xenial_amd64/)

ROS package for Victron smart shunt devices via VE-Direct Protocol from serial USB

## Introduction
This repository is to manage a lithium ion battery

## How it works
### MPPT Connection
This software is tested with a [VE.Direct to USB Interface cable](https://www.victronenergy.com.es/accessories/ve-direct-to-usb-interface)

### Topic publisher
At the moment, it sends the most important data from the ve-direct protocol, which are defined in mppt.msg:

 - Battery Voltage (v_bat) - float64
 - Battery Current (i_bat) - float64
 - Battery State-of-charge (soc_bat) - float64
 - Instantaneous power (p_bat) - float64
 - Battery consumed Amp Hours (ce_bat) - float64
 - Alarm condition active (alarm) - float64

## Installing the package
You can clone the package from github repo into your catkin workspace and build as usual
```sh

$ git clone git@gitlabholder.GENERATION-ROBOTS.COM:ROS/victron_smart_shunt.git

```

## Customize the sender packets
Depending on the interested values from the serial communication interface, it is possible to define more values into the package.
> Check the [ros_mppt documentation](http://wiki.ros.org/ros_mppt) to learn how to define more values.

**MPPT valid values:**

| Implemented | Label | Units | Description |
| :---: | :---: | :---: | :--- |
| ✓ | V | mV | Main (battery) voltage |
| ✓ | I | mA | Battery current |
| ✓ | SOC | ‰ | State-of-charge |
| ✓ | P | W | Instantaneous power |
| ✓ | CE  | mAh | Consumed Amp Hours |
| ✓ | Alarm | - | Alarm condition active |
| X | VPV | mV | Panel voltage |
| X | PPV | W | Panel power |
| X | PID | - | Product ID |
| X | SER# | - | Serial Number |
| X | HSDS | - | Day sequence number (0...364) |
| X | MPPT | - | Tracker operation mode |
| X | ERR | - | Error code |
| X | CS | - | State of operation |
| X | H19 | 0.01 kW/h | Yield Total (user resettable counter) |
| X | H20 | 0.01 kW/h | Yield today |
| X | H21 | W | Maximum power today |
| X | H22 | 0.01 kW/h | Yield yesterday |
| X | H23 | W | Maximum power yesterday |

## Documentation
### MPPT ROS WIKI

 - [[ROS org] ros_mppt](http://wiki.ros.org/ros_mppt)

### My other repositories for MPPT data management
#### VE Direct MPPT data reader
Visit this repository if you are looking for a ve-direct protocol registration into a file (in this case, in a .xls file)

 - [[Github] VE.Direct MPPT reader](https://github.com/AaronPB/vemppt_reader)

### VE.Direct Protocol Documentation

 - [[PDF] VE.Direct Protocol - Version 3.33](https://www.victronenergy.com/upload/documents/VE.Direct-Protocol-3.33.pdf)

 - [[PDF] BlueSolar HEX protocol MPPT](https://www.victronenergy.com.es/download-document/4459/bluesolar-hex-protocol-mppt.pdf)
  
 - [[WIKI] MPPT Solar Charger Error Codes](https://www.victronenergy.com/live/mppt-error-codes)
  

## TODO List
 - [x] Custom ros messages sender (mppt topic)
 - [x] Log system
 - [ ] Automatic USB port identification
 - [ ] Disconnection handler with timeout requests

## License
ros_mppt is licensed under the GNU General Public License v3.0, detailed in the [LICENSE](https://github.com/AaronPB/ros_mppt/blob/master/LICENSE) file.
