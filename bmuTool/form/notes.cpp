#include "notes.h"
#include "ui_notes.h"

notes::notes(QDialog *parent) : QDialog(parent), ui(new Ui::notes) {
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle(tr("软件手册"));
}

notes::~notes() { delete ui; }
