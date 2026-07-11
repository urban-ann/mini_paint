#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include "paintwidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
private:
    PaintWidget *m_paintWidget;
    QComboBox *m_modeBox;
    QComboBox *m_shapeBox;
    QSpinBox *m_widthBox;
    QPushButton *m_penColorBtn;
    QPushButton *m_fillColorBtn;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onModeChanged(int index);
    void onShapeChanged(int index);
    void onWidthChanged(int val);
    void onChoosePenColor();
    void onChooseFillColor();
    void onSave();
    void onLoad();
};

#endif // MAINWINDOW_H