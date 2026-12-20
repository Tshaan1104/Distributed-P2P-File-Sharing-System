#pragma once //Prevents a header file from being included multiple times within the same compilation unit.

constexpr int TRACKER_PORT = 5000;
constexpr const char* TRACKER_IP = "127.0.0.1";
constexpr int BUFFER_SIZE = 1024;
//A shared header lets us change settings, like the tracker port, in one place instead of changing many files. 
//Later, we will use a configuration file to support multiple trackers.