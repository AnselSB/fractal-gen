#pragma once
#include <GLFW/glfw3.h>
#include <map>
	void initKeyMaps();
	void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	bool isPressed(int key);
	bool isJustPressed(int key);
	bool isReleased(int key);
	bool isRepeated(int key);





