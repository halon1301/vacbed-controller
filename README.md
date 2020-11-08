# Vac Bed controller

 
 I AM NOT RESPONSIBLE FOR MISUSE OF THIS PROJECT.  FOR THE LOVE OF ALL THATS GOOD
 AND HOLY DO NOT USE THIS THING ALONE.
 

This project is a "simple" pressure sensor based controller for a vac bed.
It works by reading the pressure inside of the sealed vacbed, and determining
if the vacuum needs to be turned on. (Duh?)

##### Components
* Arduino Mega 2560 (v3 is the latest, mine is older)
* Adafruit MPRLS pressure sensor
* 16x2 LCD Display
* Digital Loggers Inc IoT Relay (https://www.adafruit.com/product/2935)

##### Other things
You may need to adjust the code, specifically around the pressures for your 
environment.

In my prototype I use a micro button, it's a pain in the ass, I'd recommend 
something else, in my final version I plan on using a capped micro button.

The LCD contrast is set static in code, because I don't want to mess around 
with a 10k potentiometer.