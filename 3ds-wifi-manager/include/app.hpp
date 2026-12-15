#pragma once
#include <3ds.h>
#include <citro2d.h>
#include <string>
#include <vector>

struct WifiProfile {
    std::string ssid;
    std::string password;
    std::string auth;
    bool favorite = false;
};

enum class Screen { Home, Profiles, AddManual, QRScanner, Details, About };

extern std::vector<WifiProfile> g_profiles;
extern Screen g_screen;
extern int g_selected;
extern float g_anim;
extern C3D_RenderTarget* g_topTarget;
extern C3D_RenderTarget* g_bottomTarget;

void loadProfiles();
void saveProfiles();
void drawApp();
void updateApp(u32 keys, u32 touchX, u32 touchY, bool touched);
bool parseWifiQr(const std::string& payload, WifiProfile& out);
