#include "app.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>

static C2D_TextBuf textBuf;
static bool ready = false;
static const u32 BG = C2D_Color32(14,12,31,255);
static const u32 PANEL = C2D_Color32(35,27,64,255);
static const u32 PINK = C2D_Color32(255,91,190,255);
static const u32 CYAN = C2D_Color32(74,232,255,255);
static const u32 WHITE = C2D_Color32(250,246,255,255);
static const u32 MUTED = C2D_Color32(174,163,203,255);

static void rect(float x,float y,float w,float h,u32 c) { C2D_DrawRectSolid(x,y,0,w,h,c); }
static void txt(float x,float y,float size,u32 color,const char* s) {
    C2D_Text t;
    C2D_TextParse(&t,textBuf,s);
    C2D_TextOptimize(&t);
    C2D_DrawText(&t,0,x,y,0,size,size,color);
}
static void panel(float x,float y,float w,float h) {
    rect(x+2,y+3,w,h,C2D_Color32(0,0,0,90));
    rect(x,y,w,h,PANEL);
    rect(x,y,w,2,CYAN);
}
static void header(const char* sub) {
    const float pulse = (sinf(g_anim)+1.0f)*0.5f;
    rect(0,0,400,240,BG);
    rect(0,0,400,4,C2D_Color32(255,91,190,(u8)(150+105*pulse)));
    txt(18,15,0.65f,WHITE,"3DS WIFI MANAGER");
    txt(19,43,0.42f,CYAN,sub);
    txt(330,18,0.38f,PINK,"Y2K / 01");
}

static bool promptText(const char* hint, char* buffer, size_t size, bool password) {
    static SwkbdState keyboard;
    swkbdInit(&keyboard, SWKBD_TYPE_NORMAL, 2, -1);
    swkbdSetHintText(&keyboard, hint);
    swkbdSetButton(&keyboard, SWKBD_BUTTON_LEFT, "Cancel", false);
    swkbdSetButton(&keyboard, SWKBD_BUTTON_RIGHT, "Continue", true);
    if (password) {
        swkbdSetPasswordMode(&keyboard, SWKBD_PASSWORD_HIDE_DELAY);
        swkbdSetValidation(&keyboard, SWKBD_ANYTHING, 0, 0);
    }
    const SwkbdButton result = swkbdInputText(&keyboard, buffer, size);
    return result == SWKBD_BUTTON_RIGHT;
}

static void addManualProfile() {
    if (g_profiles.size() >= 64) return;
    char ssid[33] = {0};
    char password[64] = {0};
    if (!promptText("Network name (SSID)", ssid, sizeof(ssid), false) || ssid[0] == '\0') return;
    if (!promptText("Password (leave empty for open Wi-Fi)", password, sizeof(password), true)) return;

    WifiProfile profile;
    profile.ssid = ssid;
    profile.password = password;
    profile.auth = password[0] ? "WPA2" : "nopass";
    profile.favorite = false;

    for (auto& current : g_profiles) {
        if (current.ssid == profile.ssid) {
            current = profile;
            saveProfiles();
            return;
        }
    }
    g_profiles.push_back(profile);
    g_selected = static_cast<int>(g_profiles.size()) - 1;
    saveProfiles();
}

void drawApp() {
    if (!ready) {
        textBuf = C2D_TextBufNew(4096);
        ready = true;
    }
    C2D_TextBufClear(textBuf);
    C2D_SceneBegin(g_topTarget);
    header("WIRELESS CONTROL CENTER");
    panel(18,76,364,143);
    if (g_screen == Screen::Home) {
        txt(32,91,0.58f,WHITE,"WELCOME BACK");
        txt(32,119,0.42f,MUTED,"Your saved networks, one clean place.");
        char n[48];
        snprintf(n,sizeof(n),"%d / 64 SAVED PROFILES",(int)g_profiles.size());
        txt(32,153,0.46f,CYAN,n);
        txt(32,184,0.38f,PINK,"A PROFILES   B QR SCAN   X ADD WIFI");
    } else if (g_screen == Screen::Profiles) {
        txt(32,88,0.52f,WHITE,"SAVED NETWORKS");
        if (g_profiles.empty()) txt(32,124,0.42f,MUTED,"No networks saved yet. Press X to add one.");
        const int first = (g_selected / 4) * 4;
        for (int row=0; row<4 && first+row<(int)g_profiles.size(); ++row) {
            const int index = first + row;
            char line[96];
            snprintf(line,sizeof(line),"%c %s  [%s]",index==g_selected?'>':' ',g_profiles[index].ssid.c_str(),g_profiles[index].auth.c_str());
            txt(34,119+row*23,0.42f,index==g_selected?PINK:WHITE,line);
        }
        txt(32,202,0.34f,MUTED,"UP/DOWN SELECT   A DETAILS   Y DELETE   B BACK");
    } else if (g_screen == Screen::QRScanner) {
        txt(32,91,0.56f,WHITE,"CAMERA QR SCANNER");
        txt(32,125,0.42f,CYAN,"Camera capture / QR decoder");
        txt(32,151,0.38f,MUTED,"is not integrated in this build yet.");
        txt(32,184,0.38f,PINK,"B BACK");
    } else if (g_screen == Screen::AddManual) {
        txt(32,91,0.56f,WHITE,"ADD NETWORK");
        txt(32,126,0.42f,MUTED,"Press A to enter the network details.");
        txt(32,158,0.38f,CYAN,"SSID + password are saved locally.");
        txt(32,184,0.38f,PINK,"A CONTINUE   B BACK");
    } else if (g_screen == Screen::Details) {
        txt(32,91,0.56f,WHITE,"PROFILE DETAILS");
        if (!g_profiles.empty() && g_selected>=0 && g_selected<(int)g_profiles.size()) {
            txt(32,126,0.43f,CYAN,g_profiles[g_selected].ssid.c_str());
            txt(32,153,0.40f,MUTED,g_profiles[g_selected].auth.c_str());
            txt(32,184,0.36f,PINK,"B BACK");
        }
    } else {
        txt(32,91,0.56f,WHITE,"ABOUT");
        txt(32,126,0.40f,MUTED,"Y2K Wi-Fi profile organizer");
        txt(32,151,0.38f,MUTED,"Homebrew prototype / New 3DS");
        txt(32,184,0.38f,PINK,"B BACK");
    }

    C2D_SceneBegin(g_bottomTarget);
    rect(0,0,320,240,BG);
    rect(0,0,320,3,CYAN);
    txt(14,13,0.50f,WHITE,"QUICK MENU");
    const char* items[] = {"A  NETWORK LIBRARY","B  SCAN QR (CAMERA)","X  ADD MANUALLY","Y  ABOUT"};
    for (int i=0;i<4;i++) {
        const float y=51+i*39;
        panel(12,y,296,30);
        txt(24,y+8,0.40f,(i==0 && g_screen==Screen::Profiles)?PINK:WHITE,items[i]);
    }
    txt(14,222,0.31f,MUTED,"D-PAD / TOUCH / BUTTONS");
}

void updateApp(u32 keys,u32 tx,u32 ty,bool touched) {
    if (keys & KEY_START) {
        g_screen=Screen::Home;
        return;
    }

    if (g_screen == Screen::Home) {
        if (keys & KEY_A) g_screen=Screen::Profiles;
        if (keys & KEY_B || keys & KEY_R) g_screen=Screen::QRScanner;
        if (keys & KEY_X) g_screen=Screen::AddManual;
        if (keys & KEY_Y) g_screen=Screen::About;
    } else if (g_screen == Screen::Profiles) {
        if (keys & KEY_B) g_screen=Screen::Home;
        if (keys & KEY_A && !g_profiles.empty()) g_screen=Screen::Details;
        if (keys & KEY_Y && !g_profiles.empty() && g_selected>=0 && g_selected<(int)g_profiles.size()) {
            g_profiles.erase(g_profiles.begin()+g_selected);
            if (g_selected >= (int)g_profiles.size()) g_selected=(int)g_profiles.size()-1;
            saveProfiles();
        }
        if (keys & KEY_UP && g_selected>0) --g_selected;
        if (keys & KEY_DOWN && g_selected+1<(int)g_profiles.size()) ++g_selected;
        if (keys & KEY_X) g_screen=Screen::AddManual;
    } else if (g_screen == Screen::AddManual) {
        if (keys & KEY_B) g_screen=Screen::Home;
        if (keys & KEY_A) {
            addManualProfile();
            g_screen=Screen::Profiles;
        }
    } else if (g_screen == Screen::QRScanner) {
        if (keys & KEY_B) g_screen=Screen::Home;
    } else if (g_screen == Screen::Details) {
        if (keys & KEY_B) g_screen=Screen::Profiles;
    } else if (g_screen == Screen::About) {
        if (keys & KEY_B) g_screen=Screen::Home;
    }

    if (touched) {
        if (ty>=51 && ty<90) g_screen=Screen::Profiles;
        else if (ty>=90 && ty<129) g_screen=Screen::QRScanner;
        else if (ty>=129 && ty<168) g_screen=Screen::AddManual;
        else if (ty>=168 && ty<207) g_screen=Screen::About;
    }
    (void)tx;
}
