#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class SpinnerWidget;
class QComboBox;
class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private:
    SpinnerWidget *m_spinner;
    QWidget *m_box;
    QComboBox *m_curve;
};
#endif
