# Smart Parking Garage

Computer Toolkit

Yaroslava Melnyk

r117077

Level: Tier 2

## Concept

This is a parking helper for a garage. When a car drives in the sensors measure how far it is from the wall and the Arduino shows it with a light and a sound:

1. green LED and slow beeps - enough space
2. yellow LED and faster beeps - slow down
3. red LED and very fast beeps - stop

At the entrance there is a barrier (servo motor). You can open and close it with the IR remote or with a button on the dashboard. There is also a light sensor outside the garage. It shows if there is a day or night outside.
It is for drivers who park in a small garage. The dashboard does not only show a number, but also if the parking was good, how many times the car was too close and if the car is moving closer or away.

## Communication

The Arduino sends one line to Node-RED every 200 ms, for example D:12.4;L:512;B:0

D is the distance in cm, L is the light value and B is the barrier - 1 open, 0 closed.

Node-RED sends commands back to the Arduino. Every command ends with \n:

1. T - open / close the barrier
2. S:6 - stop distance (red zone) 8 cm
3. W:9 - warning distance (yellow zone) 15 cm
4. M:1 - buzzer off
5. M:0 - buzzer on

In Node-RED the function "Parse & validate" checks every message with a regex: ^D:(\d{1,3}\\.\d);L:(\d{1,4});B:([01])$

Wrong messages - ignored.

## Light sensor

The Arduino reads the light sensor on pin A0 and gives a number from 0 to 1023. Dark is a low number and light is a high number.

In Node-RED I change it to %: raw / 1023 x 100. So 512 is 50%.

The dashboard shows the raw value and the %.

## Arduino code

The final code is parking_tier2.ino. I use millis() instead of delay() so the Arduino can do everything at the same time. The code is split into small functions: readSensors(), handleRemote(), handleSerial(), processCommand(), updateFeedback() and sendData().

The zones:

1. more than 11 cm - no car, green, no sound
2. 9 to 11 cm - green, beep every 600 ms
3. 6 to 9 cm - yellow, beep every 250 ms
4. 4 to 6 cm - red, beep every 100 ms
5. less than 4 cm - red, sound all the time

## Dashboard

3 pages:

1. Smart Parking - Distance, Distance over time, Light, Light over time, Raw value (0-1023), Barrier, Open/Close barrier
2. Statistics - Live stats (Moving average, Trend, Closest distance, Furthest distance, "Too close" events, Reset) and Parking log. The Live stats cards are made with my own HTML/CSS.
3. Settings - Stop distance, Warning distance, Mute buzzer

Why the statistics are useful:

1. Moving average - the distance does not jump so much
2. Trend - possible to see if the car is moving or stopped
3. Closest distance - possible to see how close the car is to the wall
4. Too close events - possible to see how many times the car was too close
5. Parking log - possible to see if you park better

Parking log: when the car stands still for 2 seconds Node-RED gives a result: PERFECT, TOO FAR or TOO CLOSE. It counts the parkings, the perfect ones and the corrections. Every parking is saved in an Excel file (parking_log.csv).

\+ Alert. When the car is closer than 4 cm you get a "TOO CLOSE!" message on the dashboard.

## How to run

1. Upload parking_tier2.ino to the Arduino (libraries Servo and IRremote)
2. Close the Serial Monitor
3. Start Node-RED with node-red in cmd
4. Go to localhost:1880 and import flows.json
5. Check the port (COM3, 9600) and press Deploy
6. Open localhost:1880/ui

You need node-red-node-serialport and node-red-dashboard.


## Sources / AI

1. Elegoo UNO R3
2. Computer Toolkit course
3. Node-RED documentation
4. AI: I used Claude to explain how to connect the parts, to help me with the code and to find mistakes. I tested everything myself.

## Reflection

What went well: I really liked the physical part. It was very interesting to connect everything and see it work.

What was difficult: the hardware. I often didn't know in which hole a wire or a leg had to go. Sometimes a wire came loose and something stopped working. Then I checked every wire one by one until I found it.

What I learned: everything here was new for me. I never worked with Arduino or Node-RED before.

Next time: I would make the garage with LEGO and not with cardboard. I think it would look much better.


## Demo Video
https://drive.google.com/file/d/1K6SlZ-gD3DIttw1I5qbJRqgP3t2RaT8o/view?usp=sharing
