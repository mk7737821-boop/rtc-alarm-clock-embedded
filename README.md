## Features
- Displays real-time clock on a 16x2 I2C LCD
- Press button to set an alarm 1 minute ahead of current time
- Buzzer sounds continuously when the alarm triggers
- Press button again while ringing to stop the alarm

## Built with
- Arduino Uno (simulated on Wokwi)
- DS1307 RTC module
- 16x2 I2C LCD (I2C bus shared with RTC)
- Push button + piezo buzzer

## Live simulation
[Paste your Wokwi share link here]

## What I learned
Debugged a wiring issue where the push-button's two legs were both 
connected to the same internal contact, making it behave as permanently 
pressed. Fixed by wiring across two different contact pairs (e.g. 1.r and 2.r) 
instead of two pins on the same side.
