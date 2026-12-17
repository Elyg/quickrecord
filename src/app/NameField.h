#pragma once

#include "core/HistoryStore.h"

#include <QLineEdit>
#include <functional>

namespace qr
{

// Renames the item an editor has open, and gives `entry` its new paths. Returns why not, or "".
using Renamer = std::function<QString(const QString& name, HistoryEntry& entry)>;

// The item's name, editable in its editor. Empty, with the name the app gave it as the
// placeholder, until it has one of its own.
class NameField : public QLineEdit
{
    Q_OBJECT

public:
    NameField(const HistoryEntry& entry, QWidget* parent);

    // The name typed, if `entry` isn't already called that; else "".
    QString change(const HistoryEntry& entry) const;
    // Shows `entry`'s name now that it has been renamed.
    void showName(const HistoryEntry& entry);
};

} // namespace qr
