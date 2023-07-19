// ************************************************************************** //
//
//  BornAgain: simulate and fit scattering at grazing incidence
//!
//! @homepage  http://www.bornagainproject.org
//! @license   GNU General Public License v3 or higher
//! @copyright Forschungszentrum Jülich GmbH 2018
//! @authors   Scientific Computing Group at MLZ
//
// ************************************************************************** //

#include "MyDoubleSpinBox.h"
#include <QEvent>
#include <QLineEdit>
#include <QStyleOption>
#include <QStylePainter>
#include <cmath>
namespace {
const double upper_switch = 100;
const double lower_switch = 0.1;
const double min_val = std::numeric_limits<double>::min();
const double max_val = std::numeric_limits<double>::max();

}  // namespace

MyDoubleSpinBox::MyDoubleSpinBox(QWidget* parent) : QDoubleSpinBox(parent), m_value(0.0), m_min(0), m_max(99.99), m_step(1.0), m_decimals(3) {
    setInputMethodHints(Qt::ImhFormattedNumbersOnly);
    connect(this, &QDoubleSpinBox::editingFinished, this, &MyDoubleSpinBox::updateValue);
}

MyDoubleSpinBox::~MyDoubleSpinBox() = default;

QString MyDoubleSpinBox::prefix() const { return m_prefix; }

void MyDoubleSpinBox::setPrefix(const QString& prefix) {
    this->m_prefix = prefix;
    updateText();
}

QString MyDoubleSpinBox::suffix() const { return m_suffix; }

void MyDoubleSpinBox::setSuffix(const QString& suffix) {
    this->m_suffix = suffix;
    updateText();
}

double MyDoubleSpinBox::value() const {
    // return last acceptable input (required for the proper focus-out behaviour)
    double val = toDouble(text(), m_validator, m_min, m_max, m_value);
    return round(val, m_decimals);
}

void MyDoubleSpinBox::setValue(double val) {
    double old_val = m_value;
    m_value = round(val, m_decimals);
    updateText();
    if (std::abs(old_val - m_value) > min_val) emit valueChanged(m_value);
}

void MyDoubleSpinBox::updateValue() {
    double new_val = toDouble(text(), m_validator, m_min, m_max, m_value);
    setValue(new_val);
}

double MyDoubleSpinBox::singleStep() const { return m_step; }

void MyDoubleSpinBox::setSingleStep(const double step) { m_step = step; }

double MyDoubleSpinBox::minimum() const { return m_min; }

void MyDoubleSpinBox::setMinimum(const double min) {
    m_min = min;
    if (m_value < m_min) setValue(m_min);
}

double MyDoubleSpinBox::maximum() const { return m_max; }

void MyDoubleSpinBox::setMaximum(const double max) {
    m_max = max;
    if (m_value > m_max) setValue(m_max);
}

void MyDoubleSpinBox::setDecimals(const int val) {
    if (val < 0) return;
    m_decimals = val;
    setValue(m_value);
}

int MyDoubleSpinBox::decimals() const { return m_decimals; }

void MyDoubleSpinBox::stepBy(int steps) {
    double new_val = round(m_value + m_step * steps, m_decimals);
    if (inRange(new_val)) setValue(new_val);
}

QString MyDoubleSpinBox::toString(double val, int decimal_points) {
    QString result = QString::number(val, 'f', decimal_points);

    return result;  //.replace(QRegExp("(\\.?0+)?((e{1}[\\+|-]{1})(0+)?([1-9]{1}.*))?$"), "\\3\\5");
}

double MyDoubleSpinBox::toDouble(QString text, const QDoubleValidator& validator, double min, double max, double default_value) {
    int pos = 0;
    if (validator.validate(text, pos) == QValidator::Acceptable) {
        double new_val = validator.locale().toDouble(text);
        return new_val >= min && new_val <= max ? new_val : default_value;
    }
    return default_value;
}

double MyDoubleSpinBox::round(double val, int decimals) { return QString::number(val, 'f', decimals).toDouble(); }

QAbstractSpinBox::StepEnabled MyDoubleSpinBox::stepEnabled() const { return isReadOnly() ? StepNone : StepUpEnabled | StepDownEnabled; }

void MyDoubleSpinBox::updateText() {
    if (specialValueText().length() > 0 && !inRange(m_value)) {
        lineEdit()->setText(specialValueText());
        return;
    }
    QString new_text = m_prefix + toString(m_value, m_decimals) + m_suffix;
    if (new_text != text()) lineEdit()->setText(new_text);
}

bool MyDoubleSpinBox::inRange(double val) const { return val >= m_min && val <= m_max; }
//重写paintEvent事件支持QSS
// void MyDoubleSpinBox::paintEvent(QPaintEvent* event) {
//    QStyleOptionSpinBox opt;
//    initStyleOption(&opt);
//    QStylePainter p(this);
//    p.drawComplexControl(QStyle::CC_SpinBox, opt);
//    //    QWidget::paintEvent(event);
//}
