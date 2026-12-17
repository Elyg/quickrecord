#pragma once

#include "app/GlobalHotkey.h"
#include "app/InputMonitor.h"
#include "app/LaserOverlay.h"
#include "app/Recorder.h"
#include "app/RegionOverlay.h"
#include "app/Settings.h"
#include "app/Tray.h"
#include "core/HistoryStore.h"

#include <QHash>
#include <QObject>
#include <QPointer>
#include <QFileSystemWatcher>
#include <QRect>
#include <QSet>
#include <QTimer>
#include <functional>

namespace qr
{

class HistoryWindow;
enum class OpenWith;
class RecordBar;
class RecordFrame;
class SettingsDialog;
class ShotTimerBar;

// Tray daemon: hotkey → overlay → recorder → editor (or screenshot → screenshot editor),
// plus history and settings.
class App : public QObject
{
    Q_OBJECT

public:
    App();
    ~App() override;

    // Answers a command that waits for one: one line, "ok …" or "error …".
    using Reply = std::function<void(const QString&)>;

    // Commands from the CLI / a second instance: toggle, last, screenshot, history, settings, quit,
    // "edit <id>". For scripts, without any UI (fields tab-separated, answered through `reply`):
    // "record-rect\tX,Y,W,H[\tkeys]" (logical pixels; answered once capturing), "stop" (answered
    // "ok <id>\t<master>" once written) and "export\t<id>\t<output.mp4>[\t<corner>]" (keys and
    // clicks burned in at `corner`, e.g. bottom-right).
    void handleCommand(const QString& command, const Reply& reply = {});

private:
    void toggle();
    void recordRect(const QStringList& args, const Reply& reply);
    void stopRecording(const Reply& reply);
    void exportRecording(const QStringList& args, const Reply& reply);
    void screenshot();
    void startSelection(CapturePurpose purpose);
    void recordLastRegion();
    void onRegionSelected(QRect physical, CapturePurpose purpose);
    void takeScreenshot(QRect physical);
    void captureScreenshot(const QRect& physical);
    void startShotTimer(const QRect& physical, int seconds);
    void finishShotTimer(bool capture);
    bool shotTimerActive() const { return m_shotTimer.isActive(); }
    void onStateChanged(Recorder::State state);
    void onRecordingFinished(const QString& id, const QString& master, double duration, bool hasAudio);
    void onRecordingFailed(const QString& message);
    void teardownRecordingUi();
    void toggleLaser();
    void placeBar(const QRect& regionLogical, const QRect& screenLogical);
    static bool placeBeside(QWidget* widget, const QRect& regionLogical, const QRect& screenLogical);

    void showHistory();
    void showSettings();
    // A contact sheet opens in the sheet maker or in the editor of its kind (Default: as the
    // settings say), one window per sheet at a time.
    void openEditor(const QString& id, OpenWith with);
    void openSheet(const QStringList& ids);
    void showEditor(QWidget* editor);
    void onEdited(const QString& id, const QString& path);
    void onSheetSaved(const HistoryEntry& entry);
    void confirmDelete(const QStringList& ids, QWidget* parent);
    void promptRename(const QString& id, QWidget* parent);
    // Returns why it couldn't, or "".
    QString renameEntry(const QString& id, const QString& name);
    // Forgets the entries and deletes their files: source, edited files, thumbnail, keys log.
    void deleteEntries(const QStringList& ids);
    void saveStore();
    void refreshHistory();
    void applyHotkeys();
    void bindHotkey(GlobalHotkey& hotkey, const QString& sequence, const QString& title,
                    void (Tray::*setText)(const QString&));
    void quit();
    void watchFolders();
    void pruneMissing();
    // Adds videos put into the recordings folder by hand to the history. One that can't be read
    // (yet: still copying) is tried again on the next pass.
    void importVideos();
    // Copies videos dropped on the History into the recordings folder, which adds them.
    void importDropped(const QStringList& paths);

    Settings m_settings;
    HistoryStore m_store;
    Recorder m_recorder;
    GlobalHotkey m_hotkey;
    GlobalHotkey m_shotHotkey;
    InputMonitor m_input; // keys & clicks, only while recording with Settings::recordInput
    GlobalHotkey m_laserHotkey;
    GlobalHotkey m_laserEscape; // Esc turns the laser off; only taken while it is on
    Tray m_tray;

    QPointer<RegionOverlay> m_overlay;
    RecordFrame* m_frame = nullptr;
    RecordBar* m_bar = nullptr;
    QRect m_recordRect;    // physical
    QRect m_recordLogical; // the same area in global logical coordinates
    // A recording a script started (record-rect): no frame or bar, no editor when it ends.
    bool m_headless = false;
    Reply m_startedReply; // record-rect, once capturing
    Reply m_stoppedReply; // stop, once the master is written
    LaserOverlay* m_laser = nullptr;

    // Delayed screenshot: counts down with a frame and a small bar, both hidden before the grab.
    QTimer m_shotTimer;
    int m_shotRemaining = 0;
    QRect m_shotRect; // physical
    RecordFrame* m_shotFrame = nullptr;
    ShotTimerBar* m_shotBar = nullptr;
    QPointer<HistoryWindow> m_history;
    QPointer<SettingsDialog> m_settingsDialog;
    QHash<QString, QPointer<QWidget>> m_editors; // EditorWindow / ScreenshotEditor / SheetEditor by entry id
    QFileSystemWatcher m_watcher; // the recordings and screenshots folders, so History follows the files
    QTimer m_pruneTimer;
    QSet<QString> m_importing; // videos being probed
};

} // namespace qr
