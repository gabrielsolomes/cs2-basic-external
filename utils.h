#pragma once
#include <Windows.h>
#include <cmath>

#define FLT_MAX 3.402823466e+38F

namespace Offsets {


    const uintptr_t dwEntityList = 0x24AB1B8;
    const uintptr_t dwLocalPlayerController = 0x22F0188;
    const uintptr_t dwLocalPlayerPawn = 0x2065AF0;
    const uintptr_t dwSensitivity = 0x23077B8;
    const uintptr_t dwSensitivity_sensitivity = 0x58;
    const uintptr_t dwViewMatrix = 0x230BEE0;
    const uintptr_t dwViewAngles = 0x23165E8;


    const uintptr_t m_hPlayerPawn = 0x90C;
    const uintptr_t m_iTeamNum = 0x3F3;
    const uintptr_t m_iHealth = 0x354;
    const uintptr_t m_pGameSceneNode = 0x338;
    const uintptr_t m_iIDEntIndex = 0x3EAC;
    const uintptr_t m_vOldOrigin = 0x1588;
    const uintptr_t m_pBoneArray = 0x210;
    const uintptr_t m_vecViewOffset = 0xD58;
    const uintptr_t m_lifeState = 0x35C;
    const uintptr_t m_modelState = 0x160;
}

struct ViewMatrix_ {
    float Matrix[4][4];
};

struct Vec2 {
    float x, y;
    float distance_to(Vec2 b);
};

struct Vec3 {
    float x, y, z;
};


class CPlayer {
public:
    uintptr_t playerPawn;
    int team;
    uintptr_t controller;
    uintptr_t gameSceneNode;
    uintptr_t boneArray;
    uintptr_t spottedState;
    uintptr_t csPlayerPawn;

    float yaw;
    float yawdist;


    int health;
    int armor;


    
    bool is_spotted;
    float flashAlpha;
    
    Vec3 origin;
    Vec3 view;
    Vec3 head;
    
    double distance;
    int lifestate;
};


// Function declarations
float vectorDistance(const Vec3& a, const Vec3& b);
Vec2 calcAngles(const Vec3& from, const Vec3& to);
float GetYaw(Vec3 a, Vec3 b);
Vec2 GetAngles(Vec3 a, Vec3 b);
float NormalizeAngle(float angle);
Vec3 add(const Vec3& a, const Vec3& b);
void move_mouse(int dx, int dy);
Vec2 GetScreenRes();
extern Vec2 screenSize;  // declare, not define
bool WorldToScreen(float Matrix[4][4], const Vec3 worldPos, Vec2& screenPos);