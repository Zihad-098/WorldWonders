// Airport.h - airport home screen.
#pragma once
void drawAirport();
void updateAirport(int value);          // value = milliseconds since the previous update
int  airportButtonAt(float x, float y); // 0..4 = China..Peru, -1 = none (drawing coordinates)
void airportHover(float x, float y);    // updates the hover highlight
