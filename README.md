<a href="README.md"><img src="img/en.png" alt="Read this in english" width="50px" style="margin-right:20px"></a>
<a href="README_RU.md"><img src="img/ru.png" alt="Читать на русском" width="50px"></a>

# BIM weather monitor
## Weather monitor on ESP8266

<p align="center"><img src="img/main_EN.png" alt="Weather monitor based on ESP8266"></p>

### Brief list of weather monitor features:

* Connect to home WiFi network 2.4 GHz
* Display current weather and weather forecast for 2 days
* Display temperature and humidity in the house
* Clock with NTP synchronization
* Sending and/or receiving data from/to thingspeak
* Sending data to narodmon
* Wireless temperature/pressure/humidity/ambient light sensors
* Support wired temperature/pressure/humidity/ambient light sensors
* Auto-adjust the brightness of the screen backlight (by ambient light sensor, by time or by the fact of sunrise and sunset)
* ILI9341 color display
* Support 7 languages: English, Deutsch, Русский, Polski, Українська, Български, Español
* Very flexible settings via web interface

## Wiring diagram for base weather monitor modules
To start and operate the weather monitor, just connect **display** to **ESP8266**. Connecting all other modules is optional.

Instead of diagrams I post half-drawings/half-photos, so that it is clear to beginners and even non-professionals. I ask professionals not to be upset, normal schematic diagramm will also be.

<p align="center"><img src="img/base.png" alt="weather monitor BIM base wiring diagramm"></p>

## Scheme of connecting wired sensors to the weather monitor
To the **weather monitor** can be connected to wired sensors for temperature, humidity, pressure and ambient light. **The monitor** supports the following sensors:
* BME280
* BMP180
* SHT21
* DS18B20
* MAX44009
* BH1750
* photoresistor

You can connect any one, several, or all sensors from this list at once. The connection diagram is as follows.

<p align="center"><img src="img/wired_sensors.png" alt="weather monitor BIM wired sensors"></p>

## Weather monitor schematic diagramm

Well, as promised, a normal schematic diagramm for general development. 

<p align="center"><img src="Schematic_Diagramm/BIM.png" alt="weather monitor BIM schematic diagramm"></p>

## Weather monitor firmware

To flash **ESP8266** with binary:
1. Download flash_download_tools from Espressif
2. Check the boxes as in the screenshot
3. Select the firmware binary and COM port number
4. Click the Start button

<p align="center"><img src="img/flash_download_tools_v3.6.8.png" alt="weather monitor BIM flashing"></p>

After the flashing **the weather monitor** needs to be configured. An unconfigured device turns on the access point mode (creates a WiFi network) **Weather monitor BIM** with the default network password **1234567890**. And in the future to turn it on again you need to press and hold the **Settings** button until the access point symbol appears on the screen instead of the antenna symbol. After connecting a laptop or a smartphone to the **Weather monitor BIM** network, open a browser and navigate to **http://192.168.4.1**. If needed enter login **admin** and password **1111** to open the settings page. In the future, for security reasons, it is recommended to change the default password.

<p align="center"><img src="img/sett_EN.png" alt="weather monitor BIM login"></p>

Also when the device is already configured and connected to the network you can get into the settings without pressing the **Settings** button just enter the IP address of the **weather monitor** in the browser.

<hr>

And finally a few photos of the resulting device

<p align="center">
    <img src="img/1.jpg" alt="weather monitor BIM">
    <img src="img/2.jpg" alt="weather monitor BIM">
    <img src="img/3.jpg" alt="weather monitor BIM">
    <img src="img/4.jpg" alt="weather monitor BIM">
    <img src="img/5en.jpg" alt="weather monitor BIM">
</p>

## Do you like the project? Buy me a coffee or a beer.

<a href="https://www.buymeacoffee.com/himikat123Q">
    <img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Donate" width="150">
</a>

<a href="https://www.paypal.com/donate/?hosted_button_id=R4QDCRKTC9QA6">
    <img src="https://img.shields.io/badge/Donate-PayPal-green.svg" alt="Donate">
</a>