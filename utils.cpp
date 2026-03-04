#include "utils.h"
#include <String>

double pi = 3.14159265358979323846;
float Vec2::distance_to(Vec2 b) {
    return sqrt((x - b.x) * (x - b.x) + (y - b.y) * (y - b.y));
}
float vectorDistance(const Vec3& a, const Vec3& b) {
    return std::sqrt(
        (b.x - a.x) * (b.x - a.x) +
        (b.y - a.y) * (b.y - a.y) +
        (b.z - a.z) * (b.z - a.z)
    );
}

void move_mouse(int dx, int dy)
{
        INPUT input = { 0 };
        input.type = INPUT_MOUSE;
        input.mi.dx = dx;
        input.mi.dy = dy;
        input.mi.dwFlags = MOUSEEVENTF_MOVE;

        SendInput(1, &input, sizeof(INPUT));
}
  
float GetYaw(Vec3 a, Vec3 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    float radians = atan2(dy, dx);
    float degrees = radians * (180.0f / pi);

    return degrees; // -180 to 180
}

Vec2 GetAngles(Vec3 a, Vec3 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = b.z - a.z;

    // Yaw (horizontal angle)
    float yawRad = atan2(dy, dx);
    float yaw = yawRad * (180.0f / pi);

    // Distance on horizontal plane
    float horizontalDist = sqrt(dx * dx + dy * dy);

    // Pitch (vertical angle)
    float pitchRad = atan2(dz, horizontalDist);
    float pitch = pitchRad * (180.0f / pi);

    return { yaw, pitch };
}

float NormalizeAngle(float angle)
{
    while (angle > 180.0f)  angle -= 360.0f;
    while (angle < -180.0f) angle += 360.0f;
    return angle;
}

Vec2 GetScreenRes() {
    RECT desktop;
    const HWND hDesktop = GetDesktopWindow();
    GetWindowRect(hDesktop, &desktop);
    return {
        static_cast<float>(desktop.right),
        static_cast<float>(desktop.bottom)
    };
}

Vec3 add(const Vec3& a, const Vec3& b) {
    return { a.x + b.x, a.y + b.y, a.z + b.z };
}

Vec2 screenSize = GetScreenRes();

Vec2 calcAngles(const Vec3& from, const Vec3& to) {
    
    float yaw;
    float pitch;

    float deltaX = to.x - from.x;
    float deltaY = to.y - from.y;

    yaw = (float)(std::atan2(deltaX, deltaY) * 180.0f / pi);

    float deltaZ = to.z - from.z;

    double dist = pow(deltaX, 2) + pow(deltaY, 2);
    pitch = -(float)(atan2(deltaZ, dist) * 180 / pi);

    Vec2 vecreturn;
    vecreturn.x = yaw;
    vecreturn.y = pitch;
    return vecreturn;
}

bool WorldToScreen(float Matrix[4][4], const Vec3 worldPos, Vec2& screenPos)
{
    float View = 0.f;
    float SightX = screenSize.x / 2, SightY = screenSize.y / 2;

    View = Matrix[3][0] * worldPos.x + Matrix[3][1] * worldPos.y + Matrix[3][2] * worldPos.z + Matrix[3][3];

    if (View <= 0.01f)
        return false;

    screenPos.x = SightX + (Matrix[0][0] * worldPos.x + Matrix[0][1] * worldPos.y + Matrix[0][2] * worldPos.z + Matrix[0][3]) / View * SightX;
    screenPos.y = SightY - (Matrix[1][0] * worldPos.x + Matrix[1][1] * worldPos.y + Matrix[1][2] * worldPos.z + Matrix[1][3]) / View * SightY;

    return true;
}



