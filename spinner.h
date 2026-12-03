#ifndef SPINNER_H
#define SPINNER_H
#include <QWidget>
#include <QColor>
class QPropertyAnimation;
class QGraphicsOpacityEffect;
class SpinnerWidget : public QWidget {
    Q_OBJECT
    Q_PROPERTY(int angle READ angle WRITE setAngle)
    Q_PROPERTY(QColor spinColor READ spinColor WRITE setSpinColor)
public:
    explicit SpinnerWidget(QWidget *parent = nullptr);
    int angle() const { return m_angle; }
    void setAngle(int angle);
    QColor spinColor() const { return m_color; }
    void setSpinColor(const QColor &color);
    void startSpin();
    void stopSpin();
    bool spinning() const;
    void fadeIn();
    void fadeOut();
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    int m_angle = 0;
    QColor m_color = QColor("#2878c8");
    QPropertyAnimation *m_spin = nullptr;
    QGraphicsOpacityEffect *m_opacity = nullptr;
};
#endif
