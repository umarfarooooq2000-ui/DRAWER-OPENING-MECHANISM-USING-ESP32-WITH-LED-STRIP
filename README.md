# DRAWER-OPENING-MECHANISM-USING-ESP32-WITH-LED-STRIP
It is ESP32 firmware that controls a 30-LED warm-orange WS2811 strip using a magnetic drawer sensor on GPIO 4. It detects open/closed states with debounce, sends *A# or *V# through serial at 9600 baud, turns the strip on or off, and updates the onboard LED accordingly.
