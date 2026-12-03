#include "spinner.h"
#include <QPainter>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QEasingCurve>
#include <QAbstractAnimation>
SpinnerWidget::SpinnerWidget(QWidget *parent) : QWidget(parent) {
    setFixedSize(100, 100);
    m_opacity = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(m_opacity);
    m_opacity->setOpacity(0.0);
    m_spin = new QPropertyAnimation(this, "angle", this);
    m_spin->setStartValue(0);
    m_spin->setEndValue(360);
    m_spin->setDuration(1200);
    m_spin->setLoopCount(-1);
    m_spin->setEasingCurve(QEasingCurve::Linear);
}
void SpinnerWidget::setAngle(int angle) { m_angle = angle; update(); }
void SpinnerWidget::setSpinColor(const QColor &color) { m_color = color; update(); }
void SpinnerWidget::startSpin() { m_spin->start(); }
void SpinnerWidget::stopSpin() { m_spin->stop(); }
bool SpinnerWidget::spinning() const { return m_spin->state() == QAbstractAnimation::Running; }
void SpinnerWidget::fadeIn() {
    auto *a = new QPropertyAnimation(m_opacity, "opacity", this);
    a->setDuration(300); a->setStartValue(m_opacity->opacity()); a->setEndValue(1.0);
    a->setEasingCurve(QEasingCurve::OutQuad);
    a->start(QAbstractAnimation::DeleteWhenStopped);
}
void SpinnerWidget::fadeOut() {
    auto *a = new QPropertyAnimation(m_opacity, "opacity", this);
    a->setDuration(300); a->setStartValue(m_opacity->opacity()); a->setEndValue(0.0);
    a->setEasingCurve(QEasingCurve::OutQuad);
    a->start(QAbstractAnimation::DeleteWhenStopped);
}
void SpinnerWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.save();
    p.translate(rect().center());
    p.rotate(m_angle);
    for (int i = 0; i < 12; ++i) {
        p.save();
        p.rotate(i * 30);
        QColor c = m_color;
        c.setAlpha(40 + (215 * i) / 11);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(QRect(-4, -35, 8, 8));
        p.restore();
    }
    p.restore();
}
