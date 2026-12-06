#pragma once

#define FOODSCAN_WIFI_SSID ""
#define FOODSCAN_WIFI_PASSWORD ""
#define FOODSCAN_EXTRA_ORIGIN ""
// Use the camera's mDNS name or its IPv4 address on the same Wi-Fi network.
#define FOODSCAN_CAMERA_HOST "foodscan-cam.local"

// Use 1 for SSD1306, 0 for SH1106 (128x64 I2C).
#define FOODSCAN_OLED_SSD1306 0
#define FOODSCAN_LED_ACTIVE_HIGH 1
// Enable only for photo-based demonstrations. The OLED labels the estimate.
#define FOODSCAN_VISUAL_DEMO 0
