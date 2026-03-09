#include <FastLED.h>

#define LED_PIN     2       // Pin 2 for LED data
#define NUM_LEDS    128     // Number of LEDs
#define LED_TYPE    WS2812B // Change to your LED type
#define COLOR_ORDER GRB     // Color order for WS2812B
#define JOYSTICK_PIN A1

CRGB leds[NUM_LEDS];
// LED ring offsets: 8-16-24-35-45
#define DETECTED_ANGLE 90   // Angle where the object is detected
#define DETECTED_RING 3     // Ring number for the object (0-based: 0=8, 1=16, 2=24, 3=35, 4=45)

int joystickXValue = 0;
int angle = 180;

void setup()
{
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(30); // Set brightness (0-255)
}

void loop()
{
  joystickXValue = analogRead(JOYSTICK_PIN);

  int ringOffsets[] = {0, 8, 24, 48, 83}; // Starting indices for each ring
  int ringSizes[] = {8, 16, 24, 35, 45};  // Circumference of each ring

  // Calculate the pixel index for the detected object (done once per loop)
  int ringIndex = DETECTED_RING;
  int detectedPixel = ringOffsets[ringIndex] + getPixelOnCircle(ringSizes[ringIndex], DETECTED_ANGLE);


  // Fade all LEDs except the detected pixel
  for (int i = 0; i < NUM_LEDS; i++)
  {
    if (i != detectedPixel)
    {
      leds[i].fadeToBlackBy(20); // Normal fade for non-detected pixels
    }
    else
    {
      leds[i].fadeToBlackBy(10); // Slower fade for detected pixel
    }
  }

  //movement logic based on joystick input
  if(joystickXValue < 462)
  {
    if(angle == 0)
    {
      angle = 360;
    }
    else
    {
      angle--;
    }
  }
  else if(joystickXValue > 562)
  {
    if(angle == 360)
    {
      angle = 0;
    }
    else
    {
      angle++;
    }
  }

  // Draw the radar sweep (green pixels)
  leds[getPixelOnCircle(8, angle)] = CHSV(88, 255, 255);               // Ring 1
  leds[8 + getPixelOnCircle(16, angle)] = CHSV(88, 255, 255);          // Ring 2
  leds[24 + getPixelOnCircle(24, angle)] = CHSV(88, 255, 255);         // Ring 3
  leds[48 + getPixelOnCircle(35, angle)] = CHSV(88, 255, 255);         // Ring 4
  leds[83 + getPixelOnCircle(45, angle)] = CHSV(88, 255, 255);         // Ring 5

  // Add red pixel for detected object when the sweep is near DETECTED_ANGLE
  int sweepTolerance = 20; // Tolerance in degrees to show the red pixel
  if (abs(angle - DETECTED_ANGLE) <= sweepTolerance && detectedPixel < NUM_LEDS)
  {
    leds[detectedPixel] = CRGB::Red; // Set the pixel to red
  }

  FastLED.show();
  delay(1);
}

int getPixelOnCircle(int circumference, int angle)
{
  return (angle * circumference) / 360;
}