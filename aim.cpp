// from cazz's GitHub, a bit modified

#pragma once
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <TlHelp32.h>
#include <cstdint>
#include <string_view>
#include "memory.h"
#include "utils.h"
#include <iostream>
#include <list>
#include <timeapi.h>
#define FOV 2

list<CPlayer> players;
CPlayer closest;
CPlayer player;
CPlayer localPlayer;
uintptr_t listEntry2, listEntry3, controller, playerPawn, sceneNode, boneMatrix;

void threadEntList(Memory mem, uintptr_t client) {
	timeBeginPeriod(1);
	while (1) {
		uintptr_t entityList = mem.Read<uintptr_t>(client + Offsets::dwEntityList);
		if (!entityList) { printf("no listentry2 \n"); }

		localPlayer.controller = mem.Read<uintptr_t>(client + Offsets::dwLocalPlayerController);
		localPlayer.playerPawn = mem.Read<uintptr_t>(localPlayer.controller + Offsets::m_hPlayerPawn);

		uintptr_t listEntry = mem.Read<uintptr_t>(entityList + 0x8 * ((localPlayer.playerPawn & 0x7FFF) >> 9) + 0x10);

		localPlayer.csPlayerPawn = mem.Read<uintptr_t>(listEntry + 112 * (localPlayer.playerPawn & 0x1FF));

		uintptr_t viewMatrix = mem.Read<uintptr_t>(client + Offsets::dwViewMatrix);

		localPlayer.team = mem.Read<int>(localPlayer.playerPawn + Offsets::m_iTeamNum);
		localPlayer.origin = mem.Read<Vec3>(localPlayer.csPlayerPawn + Offsets::m_vOldOrigin);
		localPlayer.view = mem.Read<Vec3>(localPlayer.csPlayerPawn + Offsets::m_vecViewOffset);


		//if (GetAsyncKeyState(VK_XBUTTON2)) {

		//printf("%i", localTeam);

		players.clear();
		//iterate over 64
		for (int i = 0; i < 64; i++) {
			listEntry2 = mem.Read<uintptr_t>(entityList + (0x8 * (i & 0x7FFF) >> 9) + 0x10);
			if (!listEntry2) { printf("no listentry2 \n"); continue; }

			player.controller = mem.Read<uintptr_t>(listEntry2 + 0x70 * (i & 0x1FF));
			if (!player.controller) { /*printf("no controller\n"); */ continue; }

			//player.playerPawn = mem.Read<uint32_t>(player.entity + Offsets::m_hPlayerPawn);

			int pawnHandle = mem.Read<int>(player.controller + Offsets::m_hPlayerPawn);
			if (!pawnHandle) { continue; }


			listEntry3 = mem.Read<uintptr_t>(entityList + 0x8 * ((pawnHandle & 0x7FFF) >> 9) + 0x10);
			//printf("team:");

			player.playerPawn = mem.Read<uintptr_t>(listEntry3 + 0x70 * (pawnHandle & 0x1FF));
			if (!player.playerPawn || player.playerPawn == localPlayer.playerPawn) { /*printf("no pawn\n")*/ continue; }

			player.team = mem.Read<int>(player.playerPawn + Offsets::m_iTeamNum);
			player.health = mem.Read<int>(player.playerPawn + Offsets::m_iHealth);
			player.lifestate = mem.Read<int>(player.playerPawn + Offsets::m_lifeState);
			//printf("health: %i \n", player.health);

			if (player.lifestate != 256) { continue; }
			if (player.team == localPlayer.team) { continue; }

			sceneNode = mem.Read<uintptr_t>(player.playerPawn + Offsets::m_pGameSceneNode);
			boneMatrix = mem.Read<uintptr_t>(sceneNode + Offsets::m_modelState + 0x80);


			player.origin = mem.Read<Vec3>(player.playerPawn + Offsets::m_vOldOrigin);
			player.head = mem.Read<Vec3>(boneMatrix + 6 * 32); // 6= head, 32 step
			player.view = mem.Read<Vec3>(player.playerPawn + Offsets::m_vecViewOffset);
			player.distance = vectorDistance(player.origin, localPlayer.origin);


			float yaw = GetYaw(player.origin, localPlayer.origin);
			Vec3 Angles = mem.Read<Vec3>(client + Offsets::dwViewAngles);
			float delta = NormalizeAngle(yaw - Angles.y);
			player.yawdist = abs(delta);


			//printf("%f, %i \n", player.distance, i);

			//if (players.empty()) { players.push_front(player); }
			//else if (player.distance < players.front().distance) { players.push_front(player); }
			if (player.yawdist < FOV && (player.team != localPlayer.team)) { players.push_front(player); }
		}



		players.sort([](const CPlayer& a, const CPlayer& b)
			{
				return a.distance < b.distance;
			});
		closest = players.front();
		Sleep(1);
		timeEndPeriod(1);
	}
}

void aimbot(Memory mem, uintptr_t client) 
{
	
	timeBeginPeriod(1);
	while (1) 
	{
		while (players.size() > 0 && GetAsyncKeyState(VK_XBUTTON2)) {
			POINT pt;
			int movex;
			int movey;
			movex = 0;
			movey = 0;

			
			Vec3 playerView = add(localPlayer.origin, localPlayer.view);
			Vec3 entView = add(closest.origin, closest.view);
			Vec3 entHead = closest.head;


			Vec2 degvec = GetAngles(entHead, playerView);
			float degx = degvec.x;
			float degy = degvec.y;


			Vec3 curAngles = mem.Read<Vec3>(client + Offsets::dwViewAngles);

			closest.team = mem.Read<int>(closest.playerPawn + Offsets::m_iTeamNum);


			float deltax = NormalizeAngle(degx - curAngles.y);
			float deltay = NormalizeAngle(degy - curAngles.x);
			float absDeltax = abs(deltax);
			float absDeltay = abs(deltay);

			//printf("deltay = %f, abs = %f \n", deltax, absDeltax);


			closest.lifestate = mem.Read<int>(closest.playerPawn + Offsets::m_lifeState);
			if (closest.lifestate != 256 || closest.team == localPlayer.team) { printf("%d, %d\n", closest.team, localPlayer.team); break; }


			GetCursorPos(&pt);
			if (absDeltax < FOV && absDeltay < (FOV*3)) 
			{
				//printf("Loop\n");
				if (deltax > 0.07) 
				{
					movex = -3;
					if (deltax < 1) 
					{
						movex = -2;
					}
				}
				else if (deltax < -0.07)
				{
					movex =  3;
					if (-0.4 < deltax)
					{
						movex = 2;
					}
				}
				else { movex = 0; }

				if (deltay > 0.2)
				{
					movey = 2;
					if (0.4 > deltay && deltay > 0.07)
					{
						movey = 2;
					}
				}
				else if (deltay < -0.2)
				{
					movey = -2;
					if (-0.4 < deltay < -0.07)
					{
						movey = -2;
					}
				}
				else { movey = 0; }


				if (absDeltax > 0.07 && absDeltay > 0.2)
				{
					move_mouse(movex, movey);
				}
				else if (absDeltay > 0.2 && absDeltax < 1) 
				{
					move_mouse(0, movey);
				}
				else if (absDeltax > 0.07 && absDeltay < 1)
				{
					move_mouse(movex, 0);
				}
				else
				{
					movex = 0; movey = 0;
				}
			}



			localPlayer.team = mem.Read<int>(localPlayer.playerPawn + Offsets::m_iTeamNum);
			localPlayer.origin = mem.Read<Vec3>(localPlayer.csPlayerPawn + Offsets::m_vOldOrigin);
			localPlayer.view = mem.Read<Vec3>(localPlayer.csPlayerPawn + Offsets::m_vecViewOffset);
			closest.origin = mem.Read<Vec3>(closest.playerPawn + Offsets::m_vOldOrigin);
			closest.view = mem.Read<Vec3>(closest.playerPawn + Offsets::m_vecViewOffset);
			Sleep(2);
		}
		Sleep(1);
	}
	timeEndPeriod(1);
}

