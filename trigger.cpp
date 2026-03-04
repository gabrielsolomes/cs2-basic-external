#pragma once
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <TlHelp32.h>
#include <cstdint>
#include <string_view>
#include "memory.h"
#include "utils.h"
#include <iostream>

uintptr_t localPlayerPawn;

void trigger(Memory mem, uintptr_t client) {
	while (1 == 1) {
		Sleep(1);
		localPlayerPawn = mem.Read<uintptr_t>(client + Offsets::dwLocalPlayerPawn);
		int entIndex = mem.Read<int>(localPlayerPawn + Offsets::m_iIDEntIndex);
		if (entIndex == 0) { continue; }
		//int localTeam = mem.Read<int>(localPlayerPawn + Offsets::m_iTeamNum);
		//int entTeam = mem.Read<int>(entIndex + Offsets::m_iTeamNum);
		if (GetAsyncKeyState(VK_MENU) && entIndex > 0 && !GetAsyncKeyState(VK_LBUTTON)) {
			Sleep(30);
			mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
			Sleep(50);
			mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
			Sleep(150);
		}

		Sleep(1);
	}
}