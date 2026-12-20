I actually kinda understand this already, I've done it in multiple Python projects. This is done by saving the start time and comparing it to the current time:
```C++
if (millis() - start_time >= 1000){
	Serial.println("1 second timer is up!");
}
```

#### Example code
```C++
int start_time_led;
int start_time_uptime;

void setup() {
	start_time_led = millis();
	start_time_uptime = millis();
	pinMode(35, OUTPUT);
	Serial.begin(115200);
}

void loop() {
	if (millis() - start_time_led >= 500){
		digitalWrite(35, !digitalRead(35));
		start_time_led = millis();
	}

	if (millis() - start_time_uptime >= 2000){
		Serial.println(millis());
		start_time_uptime = millis();
	}
}
```
