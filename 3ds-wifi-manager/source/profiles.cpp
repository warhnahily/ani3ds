#include "app.hpp"
#include <cstdio>
#include <cstring>
#include <sys/stat.h>

static const char* DB_PATH = "sdmc:/3ds/3ds-wifi-manager/profiles.db";

static std::string hexEncode(const std::string& value) {
    static const char digits[] = "0123456789ABCDEF";
    std::string encoded;
    encoded.reserve(value.size() * 2);
    for (unsigned char c : value) {
        encoded.push_back(digits[c >> 4]);
        encoded.push_back(digits[c & 0x0F]);
    }
    return encoded;
}

static bool hexDecode(const char* input, std::string& output) {
    if (!input) return false;
    const size_t length = std::strlen(input);
    if (length % 2 != 0) return false;
    output.clear();
    output.reserve(length / 2);
    for (size_t i = 0; i < length; i += 2) {
        auto digit = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            return -1;
        };
        const int hi = digit(input[i]);
        const int lo = digit(input[i + 1]);
        if (hi < 0 || lo < 0) return false;
        output.push_back(static_cast<char>((hi << 4) | lo));
    }
    return true;
}

void loadProfiles() {
    mkdir("sdmc:/3ds", 0777);
    mkdir("sdmc:/3ds/3ds-wifi-manager", 0777);
    FILE* f = std::fopen(DB_PATH, "r");
    if (!f) return;

    char line[2048];
    while (std::fgets(line, sizeof(line), f) && g_profiles.size() < 64) {
        line[std::strcspn(line, "\r\n")] = '\0';
        if (std::strncmp(line, "V1|", 3) != 0) continue;
        char* ssidHex = line + 3;
        char* passHex = std::strchr(ssidHex, '|');
        if (!passHex) continue;
        *passHex++ = '\0';
        char* authHex = std::strchr(passHex, '|');
        if (!authHex) continue;
        *authHex++ = '\0';
        char* favText = std::strchr(authHex, '|');
        if (!favText) continue;
        *favText++ = '\0';

        WifiProfile profile;
        if (!hexDecode(ssidHex, profile.ssid) || !hexDecode(passHex, profile.password) || !hexDecode(authHex, profile.auth)) continue;
        if (profile.ssid.empty() || (profile.auth != "WPA" && profile.auth != "WPA2" && profile.auth != "WPA3" && profile.auth != "WEP" && profile.auth != "nopass")) continue;
        profile.favorite = std::strcmp(favText, "1") == 0;
        g_profiles.push_back(profile);
    }
    std::fclose(f);
}

void saveProfiles() {
    mkdir("sdmc:/3ds", 0777);
    mkdir("sdmc:/3ds/3ds-wifi-manager", 0777);
    FILE* f = std::fopen(DB_PATH, "w");
    if (!f) return;
    for (const auto& profile : g_profiles) {
        const std::string ssid = hexEncode(profile.ssid);
        const std::string pass = hexEncode(profile.password);
        const std::string auth = hexEncode(profile.auth);
        std::fprintf(f, "V1|%s|%s|%s|%d\n", ssid.c_str(), pass.c_str(), auth.c_str(), profile.favorite ? 1 : 0);
    }
    std::fclose(f);
}

bool parseWifiQr(const std::string& s, WifiProfile& out) {
    if (s.rfind("WIFI:", 0) != 0) return false;
    auto field = [&](const char* key) -> std::string {
        const std::string marker = std::string(key) + ":";
        size_t p = s.find(marker, 5);
        if (p == std::string::npos) return {};
        p += marker.size();
        std::string value;
        bool escaped = false;
        for (; p < s.size(); ++p) {
            const char c = s[p];
            if (escaped) { value += c; escaped = false; continue; }
            if (c == '\\') { escaped = true; continue; }
            if (c == ';') break;
            value += c;
        }
        return value;
    };
    out.auth = field("T");
    out.ssid = field("S");
    out.password = field("P");
    out.favorite = false;
    return !out.ssid.empty() && (out.auth == "WPA" || out.auth == "WPA2" || out.auth == "WPA3" || out.auth == "WEP" || out.auth == "nopass");
}
