#pragma once

#include "app/NameField.h"
#include "core/HistoryStore.h"

#include <QImage>
#include <QTimer>
#include <QWidget>
#include <functional>
#include <optional>

class QComboBox;
class QCheckBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QToolButton;

namespace qr
{

struct Settings;
class CaptionBar;
class VideoView;

// Post-screenshot window: draw on, crop and caption the original. Save writes its one edited
// version ("<id>-edited.png" next to it, replaced each time), Copy also puts it on the clipboard;
// without edits nothing is written and Copy copies the original. Drawings are kept per
// screenshot like the other edits, with undo/redo; closing keeps them. A name typed in its Name
// field renames it (and its edited version) on Save, Copy or Close.
class ScreenshotEditor : public QWidget
{
    Q_OBJECT

public:
    ScreenshotEditor(const HistoryEntry& entry, Settings& settings);

    QString id() const { return m_entry.id; }
    void setRenamer(Renamer rename) { m_rename = std::move(rename); }

signals:
    void exported(QString id, QString path); // the edited PNG was (re)written
    void editsChanged(QString id, qr::EditState edits); // debounced; flushed on close
    void notify(QString title, QString text, bool error);

protected:
    void closeEvent(QCloseEvent*) override;
    bool eventFilter(QObject* watched, QEvent* event) override; // Move tool keys on the preview

private:
    enum class Action
    {
        Save, // and close
        Copy, // save, copy and close
    };

    QImage composed() const; // crop + caption, as previewed
    bool hasEdits() const;
    void finish(Action action);
    QString applyName(); // renames it to what the Name field says; why not, or ""
    QSize outputSize() const;
    QRect frame() const; // the crop, or the whole image
    EditState currentEdits() const;
    void restoreEdits(const EditState& edits);
    void scheduleEditsSave();
    void setCrop(const QRect& crop);
    void updateOverlay();
    void applyCursor(); // m_image = m_original, plus the cursor if it is switched on

    // Drawing
    void setTool(int index); // into the tool buttons (0 = Move); -1 = pan/zoom only
    // The eyedropper: click or drag on the screenshot to take a colour from it, as the drawing
    // colour (and the selected drawing's). The tool in use comes back after.
    void startPicking();
    void stopPicking(bool keep); // false = back to the colour from before
    void pickAt(QPointF pos);    // shows the colour under `pos`
    std::optional<AnnotationTool> drawingTool() const;
    bool moveToolActive() const { return m_activeTool == 0; }
    void select(int index); // -1 = nothing
    const Annotation* selectedText() const; // Move tool selection, when it is text
    void addText(QPointF pos);              // asks for it; placed at `pos` or the chosen corner
    void updateTextPlace();                 // shown for the Text tool and selected text
    void editSelected(const std::function<void(Annotation&)>& change); // undoable
    void deleteSelected();
    void onDrawPressed(QPointF pos);
    void onDrawMoved(QPointF pos);
    void onDrawReleased(QPointF pos);
    void changeAnnotations(const QList<Annotation>& annotations); // undoable
    void undo();
    void redo();
    void rebuildBase();
    void refreshView();
    void updateDrawButtons();

    HistoryEntry m_entry;
    Settings& m_settings;
    QImage m_original; // as captured
    QImage m_image;    // m_original, with the mouse cursor if shown: what everything else draws on
    QImage m_cursorImage; // null if none was captured

    VideoView* m_view;
    QToolButton* m_cropEdit;
    QToolButton* m_cropReset;
    QLabel* m_cropLabel;
    QCheckBox* m_cursor;
    CaptionBar* m_caption;
    QLabel* m_status;
    NameField* m_name;
    Renamer m_rename;
    QPushButton* m_close;
    QPushButton* m_save;
    QPushButton* m_copy;
    QRect m_crop; // empty = whole image

    QList<QToolButton*> m_toolButtons; // indexed by AnnotationTool
    QToolButton* m_drawColorButton;
    QToolButton* m_pickButton;
    QSpinBox* m_drawWidth;
    QComboBox* m_textPlace;
    QToolButton* m_undo;
    QToolButton* m_redo;
    QToolButton* m_clear;
    QColor m_drawColor;
    int m_activeTool = -1;
    bool m_picking = false;       // the eyedropper is on; m_activeTool is what comes back after it
    std::optional<QColor> m_picked; // last taken while the mouse is held down
    int m_selected = -1;     // Move tool selection, index into m_annotations
    bool m_dragging = false; // Move tool drag in progress
    QPointF m_dragStart;
    Annotation m_dragOriginal;
    QImage m_dragBase; // everything except the dragged annotation
    QList<Annotation> m_annotations;
    QList<QList<Annotation>> m_undoStack;
    QList<QList<Annotation>> m_redoStack;
    std::optional<Annotation> m_current; // being drawn
    QImage m_base;                       // m_image with m_annotations painted on

    QTimer m_editsTimer;
    bool m_restoring = false;
};

} // namespace qr
