#include "SerialPortComboBox.h"

#include <QSerialPortInfo>
static void updatePorts(QComboBox *_this) {
    QList<QSerialPortInfo> portlist = QSerialPortInfo::availablePorts();
    QStringList portNames;
    _this->clear();
    foreach (auto port, portlist) {
        QString port_name = port.portName();
        QString port_desc = QString("%1 [%2]").arg(port_name, port.description());

        portNames.append(port_name);

        _this->insertItem(_this->count(), port_name, port_desc);
    }

    QString selectedPort = _this->currentText();
    if (portNames.contains(selectedPort)) _this->setCurrentText(selectedPort);

    int maxWidth = _this->minimumWidth();
    for (int i = 0; i < _this->count(); i++) {
        QFontMetrics fm = _this->fontMetrics();
        int width = fm.width(_this->itemData(i).toString());
        maxWidth = maxWidth > width ? maxWidth : width;
    }
    _this->view()->setMinimumWidth(maxWidth + 20);
}

SerialPortComboBox::SerialPortComboBox(QWidget *parent) : QComboBox(parent) {
    this->setItemDelegate(new ComboBoxDelegate(this));
    updatePorts(this);
}

void SerialPortComboBox::showPopup() {
    updatePorts(this);
    QComboBox::showPopup();
}
