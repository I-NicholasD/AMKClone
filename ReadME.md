# Sydney Motorsport Software Recruitment task 
Author: Nicholas Davies, 2026 Chief Engineer

This task is written and designed for the 2026 S2 Sydney motorsport recruitment task. Before attempting the code, please read the breifing also provided. The task is aimed to give you an approximate introduction to the real life systems that software deals with.

Note, this is the first time software as a section is recruiting and this task is the first of it's kind. Hence, there will be many issues associated with giving out a software task, such as hardware and dependancies. Please be patient and let us know immediately if there are issues. We cannot help if you ask on the day of submission.

Enjoy! I have learnt a lot writing this task and im sure you will as well. 

## How To Run
1. Simply download this codebase utilising a unix based system (mac and linux systems should be fine). If you are utilising a windows machine, I would recommend using WSL. 
2. Navigate to the root folder, (I would recommend utilsing VSCODE so that you can have both a terminal and a programming environment at the same time)
3. In a terminal type "make". If correctly working it should pop up with a python Tkinter GUI for you to interact with.
4. If there are any issues come by any drop-in session and ask for Nick or post on the Team's. He will try to help as best as he can.

This program will not work on the university computers unless you can boot them into linux (I know this can be done on the school of comp sci computers, but not on PNR computers). 

## What I have provided in this repository.
1. A make file to easily compile and run the C++ code.
2. A file ErrorCode.md, with descriptions of the errors that may appear on your screen. 
3. The codebase itself, you only need to modify ECU/control.cpp (unless attempting the extension). All files are commented to give better understanding.

## Hints to help (as the release of this code was delayed)
1. A properly working control script should create a status value of 121 when you press RTD, anything outside of this means there is an error. A good place to start debugging is by looking into what makes up the control word.
2. I have given a dummy control script, this gives you the basics needed to write your own. However, the one provided will not work correctly. It is up to you to implement a correctly working system.
3. The control script should only change the target velocity, torque positive limit and torque negative limit. Think about how the throttle will change these values. 
