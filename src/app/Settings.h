#pragma once

#include <QRect>
#include <QString>

namespace qr
{

// User preferences, persisted in ~/.config/quickrecord/quickrecord.conf
// (~/Library/Preferences/quickrecord/quickrecord.conf on macOS,
// %LOCALAPPDATA%/quickrecord/quickrecord.conf on Windows).
inline constexpr int kMinHistoryTileWidth = 120;
inline constexpr int kMaxHistoryTileWidth = 480;
inline constexpr int kHistoryTileStep = 20;

#ifdef Q_OS_WIN
// Win+Shift+S and Win+Shift+R belong to the Snipping Tool, which no RegisterHotKey can take over.
inline constexpr auto kHotkeyModifiers = "Ctrl+Alt+Shift+";
#else
inline constexpr auto kHotkeyModifiers = "Meta+Shift+";
#endif

inline constexpr int kMaxScreenshotDelay = 60;

struct Settings
{
    QString theme = "system"; // "system" | "dark" | "light"
    int historyTileWidth = 240; // History grid thumbnails, logical px (16:9)
    int textScale = 100;        // percent of the platform's default font size
    // What opening a contact sheet from the History (double-click, Enter) opens it in: "maker" =
    // the sheet maker (arrange, label), "editor" = the screenshot / video editor (crop, draw, trim).
    QString screenshotSheetOpens = "maker";
    QString recordingSheetOpens = "maker";
    QString sheetFit = "original"; // how new contact sheets size their images (SheetFit), as last chosen

    // Recording
    QString hotkey = kHotkeyModifiers + QStringLiteral("R");
    int fps = 30;
    bool drawMouse = true;
    bool recordMic = false;
    bool countdown = true;
    bool recordInput = false; // log keys and clicks while recording (shown by the editor)
    QRect lastRegion; // physical pixels of the last recorded/screenshotted area; null if none yet

    // Screenshots
    QString screenshotHotkey = kHotkeyModifiers + QStringLiteral("S");
    // Laser pointer on/off. If it ever reaches a terminal it arrives as Ctrl+G, which is harmless
    // there (unlike Ctrl+D = end of input, which closes the shell / tmux pane).
    QString laserHotkey = kHotkeyModifiers + QStringLiteral("G");
    int laserFadeMs = 700;                // how long a stroke stays after release, fade included
    QString screenshotDir; // screenshots, their edited versions and contact sheets
    bool pickerHelp = false; // the area picker shows its full shortcut list (H toggles it)
    int screenshotDelay = 0; // seconds between picking the area and capturing it; 0 = right away

    // Export defaults (the editor remembers the last values used)
    QString exportDir; // recordings and their edited GIF / MP4
    QString lastFormat = "mp4"; // "gif" | "mp4"
    int gifFps = 15;
    int gifMaxWidth = 800;
    int gifQuality = 90;
    int mp4Fps = 0;      // 0 = source rate
    int mp4MaxWidth = 0; // 0 = source width
    bool mp4Audio = true;

    // Caption style in the editor (the text itself is per recording)
    QString textPosition = "bottom-right";
    int textSize = 28;
    QString textColor = "#ffffff";
    bool textBackground = true;

    // Keys & clicks on recordings that have them (last used in the editor)
    bool inputKeys = true;
    bool inputClicks = true;
    QString inputPosition = "bottom-left";

    // Drawing on screenshots (last used)
    QString drawColor = "#ff3b3f";
    int drawWidth = 4;
    QString textPlace; // Text tool: "" = where clicked, else a corner ("bottom-right", …)
    bool shotCursor = false; // show the mouse cursor on new screenshots

    static Settings load();
    void save() const;

    static QString dataDir();    // ~/.local/share/quickrecord (index, thumbnails, input logs)
    static QString thumbsDir();  // ~/.local/share/quickrecord/thumbs
    static QString indexPath();  // ~/.local/share/quickrecord/index.json
    static QString cacheDir();   // ~/.cache/quickrecord (recordings in progress, overlay frames)

    static bool autostartEnabled();
    static bool setAutostart(bool enabled);
};

} // namespace qr
