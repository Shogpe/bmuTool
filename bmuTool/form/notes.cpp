#include "notes.h"
#include "ui_notes.h"

#include <qurl.h>

notes::notes(QDialog *parent) : QDialog(parent), ui(new Ui::notes) {
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle(tr("软件手册"));

}

notes::~notes() { delete ui; }

void notes::SetNoteLanguage(QString &str)
{
    if(str == "zh_TW")
    {
        ui->textBrowser->setSource(QUrl("qrc:/release_notes - tw.md"));
    }
    else if(str == "zh_CN")
    {
        ui->textBrowser->setSource(QUrl("qrc:/release_notes.md"));
    }
}
