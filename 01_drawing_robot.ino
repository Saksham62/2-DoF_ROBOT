#include <Servo.h>
#include <math.h>
#define switchesNumber 3
float d;
float x;
float y;
int L1 = 17;
int L2 = 17;
float x1 = 2, y1 = 25;
float x2 = -15, y2 = 15;
float x3 = -15, y3 = 25;
float x5 = 9, y5 = 14;
float x6 = -5, y6 = 15;
float x7 = -25, y7 = 15;
int switchState[switchesNumber];

static float rad2deg(float rad) {
  return rad * 180.0 / M_PI;
}

void inverseKinematics(float x, float y, float &theta1, float &theta2) {
  float r2 = x * x + y * y;
  if (r2 > (18 + 18) * (18 + 18)) {
    Serial.print("unable to make the triangle");
    return;
  }

  float d = (r2 - 18 * 18 - 18 * 18) / (2.0f * 18 * 18);

  theta2 = atan2(sqrt(1 - d * d), d);
  theta1 = atan2(y, x) - atan2(18 * sin(theta2), 18 - 18 * cos(theta2));
}

Servo servoX, servoY;

void setup() {
  servoX.attach(10);
  servoY.attach(11);
  Serial.begin(9600);
  for (int a = 0; a < switchesNumber; a++) {
    pinMode(a + 2, INPUT_PULLUP);
    switchState[a] = HIGH;
  }
}

void drawLine(float xStart, float yStart, float xEnd, float yEnd, int steps) {
  float currentTheta1 = servoX.read();
  float currentTheta2 = servoY.read();

  for (int i = 0; i <= steps; i++) {
    float alpha = (float)i / steps;
    x = xStart + alpha * (xEnd - xStart);
    y = yStart + alpha * (yEnd - yStart);

    float theta1, theta2;
    inverseKinematics(x, y, theta1, theta2);

    servoX.write(rad2deg(theta1));
    servoY.write(rad2deg(theta2));
    Serial.print("Moving to theta1: ");
    Serial.println(theta1);
    Serial.print("theta2: ");
    Serial.println(theta2);
    // servoY.write(0);
    // servoX.write(0);
    delay(100);
  }
}

void drawTriangle() {
  Serial.print("Drawing a birthday cap!!");
  drawLine(x1, y1, x1, y1, 10);
  delay(2000);
  drawLine(x1, y1, x2, y2, 10);
  delay(2000);
  drawLine(x2, y2, x3, y3, 10);
  delay(2000);
  drawLine(x3, y3, x1, y1, 10);
  delay(2000);
}

void drawRectangle() {
  Serial.print("Drawing an arrow!!");
  drawLine(x5, y5, x5, y5, 10);
  delay(2000);
  drawLine(x5, y5, x6, y6, 10);
  delay(2000);
  drawLine(x6, y6, x2, y2, 10);
  delay(2000);
  drawLine(x2, y2, x1, y1, 10);
  delay(2000);
  drawLine(x1, y1, x5, y5, 10);
  delay(2000);
}

void drawPentagon() {
  Serial.print("Drawing a sailor's boat!!");
  drawLine(x5, y5, x5, y5, 10);
  delay(2000);
  drawLine(x5, y5, x2, y2, 10);
  delay(2000);
  drawLine(x2, y2, x6, y6, 10);
  delay(2000);
  drawLine(x6, y6, x7, y7, 10);
  delay(2000);
  drawLine(x7, y7, x1, y1, 10);
  delay(2000);
  drawLine(x1, y1, x5, y5, 10);
  delay(2000);
}

void loop() {
  for (int a = 0; a < switchesNumber; a++) {
    int currentState = digitalRead(a + 2);

    if (currentState == LOW && switchState[a] == HIGH) {
      delay(50);
      if (digitalRead(a + 2) == LOW) {
        switchState[a] = LOW;

        if (a == 0) {
          Serial.println("Button 1 Pressed!");
          drawTriangle();
        } else if (a == 1) {
          Serial.println("Button 2 Pressed!");
          drawRectangle();
        } else if (a == 2) {
          Serial.println("Button 3 Pressed!");
          drawPentagon();
        }
      }
    } else if (currentState == HIGH) {
      switchState[a] = HIGH;
    }
  }
}