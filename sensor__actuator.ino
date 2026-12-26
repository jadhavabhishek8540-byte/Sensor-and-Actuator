{
  "version": 1,
  "author": "student",
  "editor": "wokwi",
  "parts": [
    { "type": "wokwi-arduino-uno", "id": "uno", "top": 200, "left": 0, "attrs": {} },
    { "type": "wokwi-hc-sr04", "id": "sonar", "top": 0, "left": 0, "attrs": { "distance": "250" } },
    { "type": "wokwi-led", "id": "red", "top": 0, "left": 260, "attrs": { "color": "red" } },
    { "type": "wokwi-led", "id": "yellow", "top": 0, "left": 320, "attrs": { "color": "yellow" } },
    { "type": "wokwi-led", "id": "green", "top": 0, "left": 380, "attrs": { "color": "green" } },
    { "type": "wokwi-resistor", "id": "r1", "top": 90, "left": 240, "attrs": { "value": "220" } },
    { "type": "wokwi-resistor", "id": "r2", "top": 115, "left": 310, "attrs": { "value": "220" } },
    { "type": "wokwi-resistor", "id": "r3", "top": 140, "left": 380, "attrs": { "value": "220" } }
  ],
  "connections": [
    ["sonar:VCC", "uno:5V", "red", []],
    ["sonar:TRIG", "uno:9", "blue", []],
    ["sonar:ECHO", "uno:10", "purple", []],
    ["sonar:GND", "uno:GND.2", "black", []],
    ["uno:2", "r1:1", "red", []],
    ["r1:2", "red:A", "red", []],
    ["uno:3", "r2:1", "gold", []],
    ["r2:2", "yellow:A", "gold", []],
    ["uno:4", "r3:1", "green", []],
    ["r3:2", "green:A", "green", []],
    ["red:C", "uno:GND.1", "black", []],
    ["yellow:C", "uno:GND.1", "black", []],
    ["green:C", "uno:GND.1", "black", []]
  ],
  "dependencies": {}
}
