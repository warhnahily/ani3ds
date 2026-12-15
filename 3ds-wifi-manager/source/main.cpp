#include "app.hpp"

std::vector<WifiProfile> g_profiles;
Screen g_screen = Screen::Home;
int g_selected = 0;
float g_anim = 0.0f;
C3D_RenderTarget* g_topTarget = nullptr;
C3D_RenderTarget* g_bottomTarget = nullptr;

int main() {
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    g_topTarget = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    g_bottomTarget = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
    loadProfiles();

    while (aptMainLoop()) {
        hidScanInput();
        const u32 keys = hidKeysDown();
        touchPosition touch{};
        hidTouchRead(&touch);
        const bool touched = (hidKeysHeld() & KEY_TOUCH) != 0;
        updateApp(keys, touch.px, touch.py, touched);

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(g_topTarget, C2D_Color32(14, 12, 31, 255));
        C2D_TargetClear(g_bottomTarget, C2D_Color32(14, 12, 31, 255));
        drawApp();
        C3D_FrameEnd(0);
        g_anim += 0.045f;
    }

    saveProfiles();
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    return 0;
}
