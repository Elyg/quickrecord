#include "app/NameField.h"

#include <QFileInfo>

namespace qr
{

NameField::NameField(const HistoryEntry& entry, QWidget* parent)
    : QLineEdit(parent)
{
    setToolTip("The name of its file and its edited files; it changes when you save, copy or close");
    setMinimumWidth(160);
    setMaximumWidth(360);
    setClearButtonEnabled(true);
    showName(entry);
}

QString NameField::change(const HistoryEntry& entry) const
{
    QString name = text().trimmed();
    const QString suffix = "." + QFileInfo(entry.master).suffix();
    if(name.endsWith(suffix, Qt::CaseInsensitive))
        name = name.chopped(suffix.size()).trimmed();
    return name.isEmpty() || name == entryName(entry) ? QString() : name;
}

void NameField::showName(const HistoryEntry& entry)
{
    setPlaceholderText(entryName(entry));
    setText(hasGeneratedName(entry) ? QString() : entryName(entry));
}

} // namespace qr
