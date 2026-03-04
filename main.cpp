#include "memory.h"
#include "utils.h"
#include "aim.h"
#include "trigger.h"
#include <iostream>
#include <Windows.h>
#include <thread>
#include <timeapi.h>
#pragma comment(lib, "winmm.lib")

int main() {
	timeBeginPeriod(1);
	cout << "search cs2\n";
	Memory mem("cs2.exe");

	if (!mem.IsValid()) {
		cout << "cs2 not found\n";
		return 1;
	}

	cout << "cs2 found\n";

	const uintptr_t client = mem.GetModuleAddress("client.dll");

	if (!client) {
		cout << "client not found\n";
		return 1;
	}

	cout << "client @0x" << hex << client << dec << "\n";

	Vec2 SCREEN_CENTER = screenSize;
	SCREEN_CENTER.x /= 2;
	SCREEN_CENTER.y /= 2;
	std::thread entList(threadEntList, mem, client);
	std::thread aim(aimbot, mem, client);
	std::thread trig(trigger, mem, client);
	while (1) {
		Sleep(1);
	}
	timeEndPeriod(1);
	return 0;
}