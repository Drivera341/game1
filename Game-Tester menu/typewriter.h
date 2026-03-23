#ifndef TYPEWRITER_H
#define TYPEWRITER_H

#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <SFML/Audio.hpp>
#include <functional>

using namespace std;

void typewriter(const string& text, int delay_ms = 45);
void playMusic(const std::string& filePath);
void loopMusic(const std::string& filePath, std::function<bool()> isInSection);

#endif
