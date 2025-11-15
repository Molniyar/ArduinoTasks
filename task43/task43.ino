/*#include "LittleFS.h"
 
void listDir(String path, bool showPath) {
  Serial.println();
  File dir = LittleFS.open(path, "r");
  File file = dir.openNextFile();
  while (dir) {
    Serial.print("name: ");
    if (showPath) Serial.print(file.fullName());
    else Serial.print(file.name()); 
 
    if (file.isDirectory()) Serial.print(", type: folder, "); 
    else Serial.print(" type: file, "); 
 
    Serial.print("size: ");
    Serial.println(file.size());
 
    file = dir.openNextFile();
  }
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
 
  LittleFS.format();
  LittleFS.begin();
 
  File file = LittleFS.open("/test.txt", "w");
  file.print("Some text");
  file.close();
  listDir("/", false);
 
  LittleFS.mkdir("/dir");
  listDir("/", false);
 
  file = LittleFS.open("/dir/test2.txt", "w");
  file.print("Some other text");
  file.close();
  listDir("/dir/", false);
  listDir("/dir/", true);
 
  LittleFS.remove("/dir/test2.txt");
  LittleFS.rmdir("/dir");
  listDir("/", false);
 
  LittleFS.rename("/test.txt", "/test_new.txt");
  listDir("/", false);
}
 
void loop() {
}//*/