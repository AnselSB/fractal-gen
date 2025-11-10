#include "InputHandler.h"
#include <GLFW/glfw3.h>
#include <iostream>

std::map<int, bool> pressedMap;
std::map<int, bool> releaseMap;
std::map<int, bool> repeatedMap;
void initKeyMaps() {
	pressedMap = { {GLFW_KEY_UP, false}, {GLFW_KEY_DOWN, false} };
	repeatedMap = { {GLFW_KEY_UP, false}, {GLFW_KEY_DOWN, false} };
	releaseMap = { {GLFW_KEY_UP, false}, {GLFW_KEY_DOWN, false} };
}
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (pressedMap.count(key) < 1 || repeatedMap.count(key) < 1 || releaseMap.count(key) < 1) {
		return;
	}
	if (action == GLFW_PRESS) {	
		pressedMap.at(key) = true;
		releaseMap.at(key) = false;
		repeatedMap.at(key) = false;
		
	}
	else if (action == GLFW_RELEASE) {
		releaseMap.at(key) = true;
		pressedMap.at(key) = false;
		repeatedMap.at(key) = false;

	}
	else if (pressedMap.at(key)) {
		repeatedMap.at(key) = true;

	}
	
}

bool isPressed(int key) {
	return pressedMap.at(key);
}

bool isJustPressed(int key) {
	return pressedMap.at(key) && !repeatedMap.at(key);
}

bool isRepeated(int key) {
	return repeatedMap.at(key);
}

bool isReleased(int key) {
	return releaseMap.at(key);
}