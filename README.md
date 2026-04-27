the simulator consists of two ardunio unos
one is setup the exact same way as the Sunfish except the motor driver runs off 5 volst instead of 12
the other reads the motor driver output as a sensor on pin A0
the master arduino sends a pwm signal throuhg an RC filter to the pin A0 of the slave arduino
the RC filter uses a 100 ohm resister, and a 33 micro fehrad capacitor
the master aruino runs the "Atlantisim" code
and the slave arduino runs the "competition" code
