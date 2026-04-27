
float timestep = 0.040;
float drag_coefficient = 2.2;
float area = 0.357;
float mass = 5;
float velocity = 0;
int fluid_density = 1000;
float bouyancy_force = 0;
int throttle = 0;
float surface = 0.8;
float depth = surface;
float gravitational_force = mass * 9.81;
float max_bouyancy_force = 0.67689 + gravitational_force;
float max_thrust = bouyancy_force + 0.09;


float drag_force() { //calculates the drag force in newtons from velocity
float force;
   if (velocity < 0) {
    force = (velocity) * (velocity);
    force *= -1;
  } else {
    force = (velocity) * (velocity);
  }
  force *= fluid_density;
  force *= area;
  force *= drag_coefficient;
  force *= 0.5;
  force *= constrain (depth / surface, 0, 1);
  return force;
}

float thrust() { //calculates the thrust in newtons from the throttle percent
  float force = max_thrust * (throttle / 100);
  return force;
}

float acceleration() { //finds the net force and uses it to calculate acceleration in m/s squared
  float net_force = thrust();
  net_force -= drag_force();
  net_force -= bouyancy_force;
  net_force += gravitational_force;
  float acc = net_force / mass;
  return acc;
}

void find_velocity() { //finds the velocity based off of the acceleration and timestep
  velocity += acceleration() * timestep;
}

void find_bouyancy_force() { // finds how much of the float is out of the water and adjusts the bouyant force
    float force = depth / surface;
    force = force * max_bouyancy_force;
    force = constrain (force, 0.0, max_bouyancy_force);
    bouyancy_force = force;
}

void find_depth() { // finds the depth of the float
  depth += velocity * timestep;
}

void find_throttle() { // reads the throttle of the float
  int recieved = analogRead(A0);
  throttle = recieved;//map(recieved, 0, 1023, 0, 100);
}

void send_pressure(float num) { // sends pressure back to the float arduino
  num -= 0.03;
  num /= 6.58;
  num *= 255;
  num = constrain(num, 0, 255);
  int num_2 = num;
  analogWrite(10, num);
}


void setup() {
  Serial.begin(9600);
  pinMode(10, OUTPUT);
}

unsigned long lastUpdate = 0;

void loop() {
   if (millis() - lastUpdate >= 40) {  // Every 40ms
    lastUpdate = millis();
  find_throttle();
  find_bouyancy_force();
  find_velocity();
  find_depth();
  send_pressure(depth);
  Serial.print(depth, 6);
  Serial.print(", ");
  Serial.print(throttle, 9);
  Serial.print(", ");
  Serial.println(velocity, 6);
  }
  if (Serial.available()) {
    depth = Serial.parseInt();
    while(Serial.available() > 0){
    Serial.read();
    }
  }
}
