#include "mainwindow.h"
#include "spinner.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QSequentialAnimationGroup>
#include <QPauseAnimation>
#include <QEasingCurve>
#include <QGraphicsOpacityEffect>
#include <QAbstractAnimation>
#include <QPoint>
#include <QSize>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Анимация свойств — QPropertyAnimation");
    resize(640, 500);
    auto *root = new QVBoxLayout(this);
    auto *stage = new QWidget(this);
    stage->setMinimumHeight(190);
    stage->setStyleSheet("background:#f1f3f5;border:1px solid #d5d9dd;");
    root->addWidget(stage);
    m_box = new QWidget(stage);
    m_box->setGeometry(20, 20, 70, 70);
    m_box->setStyleSheet("background:#e67e22;border-radius:8px;");
    m_spinner = new SpinnerWidget(stage);
    m_spinner->move(260, 45);
    auto *row = new QHBoxLayout;
    auto *spin = new QPushButton("Старт / стоп спиннера", this);
    auto *fade = new QPushButton("Прозрачность", this);
    auto *geometry = new QPushButton("Геометрия", this);
    m_curve = new QComboBox(this);
    m_curve->addItems({"Linear", "InOutQuad", "OutBounce"});
    row->addWidget(spin); row->addWidget(fade); row->addWidget(geometry); row->addWidget(m_curve);
    root->addLayout(row);
    auto *groups = new QPushButton("Группа анимаций", this);
    root->addWidget(groups);
    root->addWidget(new QLabel("Поле ниже можно использовать во время анимации: GUI не блокируется.", this));
    auto *probe = new QLineEdit(this);
    probe->setPlaceholderText("Введите текст во время анимации");
    root->addWidget(probe);

    connect(spin, &QPushButton::clicked, this, [this] {
        if (m_spinner->spinning()) { m_spinner->stopSpin(); m_spinner->fadeOut(); }
        else { m_spinner->show(); m_spinner->startSpin(); m_spinner->fadeIn(); }
    });
    connect(fade, &QPushButton::clicked, this, [this] {
        auto *fx = new QGraphicsOpacityEffect(m_box);
        m_box->setGraphicsEffect(fx);
        auto *a = new QPropertyAnimation(fx, "opacity", this);
        a->setDuration(500); a->setStartValue(fx->opacity());
        a->setEndValue(fx->opacity() < 0.5 ? 1.0 : 0.15);
        a->setEasingCurve(QEasingCurve::InOutQuad);
        a->start(QAbstractAnimation::DeleteWhenStopped);
    });
    connect(geometry, &QPushButton::clicked, this, [this] {
        auto *a = new QPropertyAnimation(m_box, "geometry", this);
        a->setDuration(800);
        a->setStartValue(m_box->geometry());
        a->setEndValue(m_box->x() < 100 ? QRect(430, 90, 110, 70) : QRect(20, 20, 70, 70));
        const int i = m_curve->currentIndex();
        a->setEasingCurve(i == 0 ? QEasingCurve::Linear :
                          i == 1 ? QEasingCurve::InOutQuad : QEasingCurve::OutBounce);
        a->start(QAbstractAnimation::DeleteWhenStopped);
    });
    connect(groups, &QPushButton::clicked, this, [this] {
        auto *seq = new QSequentialAnimationGroup(this);
        auto *parallel = new QParallelAnimationGroup(seq);
        auto *pos = new QPropertyAnimation(m_box, "pos");
        pos->setDuration(650); pos->setStartValue(m_box->pos()); pos->setEndValue(QPoint(430, 20));
        auto *size = new QPropertyAnimation(m_box, "size");
        size->setDuration(650); size->setStartValue(m_box->size()); size->setEndValue(QSize(110, 110));
        parallel->addAnimation(pos); parallel->addAnimation(size);
        seq->addAnimation(parallel);
        seq->addPause(400);
        auto *back = new QPropertyAnimation(m_box, "pos");
        back->setDuration(650); back->setStartValue(QPoint(430, 20)); back->setEndValue(QPoint(20, 20));
        seq->addAnimation(back);
        seq->start(QAbstractAnimation::DeleteWhenStopped);
    });
}
