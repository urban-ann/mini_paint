#include "mainwindow.h"
#include <QToolBar>
#include <QColorDialog>
#include <QFileDialog>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    m_paintWidget = new PaintWidget(this);
    setCentralWidget(m_paintWidget);
    resize(950, 650);
    setWindowTitle("Векторный графический редактор");

    QToolBar *toolBar = addToolBar("Панель инструментов");

    toolBar->addWidget(new QLabel(" Режим: ", this));
    m_modeBox = new QComboBox(this);
    m_modeBox->addItem("Рисование");
    m_modeBox->addItem("Выделение");
    toolBar->addWidget(m_modeBox);
    connect(m_modeBox, &QComboBox::currentIndexChanged, this, &MainWindow::onModeChanged);

    toolBar->addWidget(new QLabel("  Фигура: ", this));
    m_shapeBox = new QComboBox(this);
    m_shapeBox->addItem("Линия");
    m_shapeBox->addItem("Прямоугольник");
    m_shapeBox->addItem("Эллипс");
    m_shapeBox->addItem("Окружность");
    m_shapeBox->addItem("Треугольник");
    toolBar->addWidget(m_shapeBox);
    connect(m_shapeBox, &QComboBox::currentIndexChanged, this, &MainWindow::onShapeChanged);

    toolBar->addWidget(new QLabel("  Толщина: ", this));
    m_widthBox = new QSpinBox(this);
    m_widthBox->setRange(1, 20);
    m_widthBox->setValue(2);
    toolBar->addWidget(m_widthBox);
    connect(m_widthBox, &QSpinBox::valueChanged, this, &MainWindow::onWidthChanged);

    toolBar->addSeparator();
    m_penColorBtn = new QPushButton("Цвет контура", this);
    toolBar->addWidget(m_penColorBtn);
    connect(m_penColorBtn, &QPushButton::clicked, this, &MainWindow::onChoosePenColor);

    m_fillColorBtn = new QPushButton("Цвет заливки", this);
    toolBar->addWidget(m_fillColorBtn);
    connect(m_fillColorBtn, &QPushButton::clicked, this, &MainWindow::onChooseFillColor);

    toolBar->addSeparator();

    QPushButton *delBtn = new QPushButton("Удалить", this);
    toolBar->addWidget(delBtn);
    connect(delBtn, &QPushButton::clicked, m_paintWidget, &PaintWidget::deleteSelected);

    QPushButton *clearBtn = new QPushButton("Очистить", this);
    toolBar->addWidget(clearBtn);
    connect(clearBtn, &QPushButton::clicked, m_paintWidget, &PaintWidget::clearScene);

    QPushButton *saveBtn = new QPushButton("Сохранить", this);
    toolBar->addWidget(saveBtn);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSave);

    QPushButton *loadBtn = new QPushButton("Открыть", this);
    toolBar->addWidget(loadBtn);
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoad);
}

void MainWindow::onModeChanged(int index) {
    m_paintWidget->setEditorMode(static_cast<EditorMode>(index));
    m_shapeBox->setEnabled(index == 0);

    if (index == 1) {
        m_widthBox->setValue(m_paintWidget->penWidth());
    }
}

void MainWindow::onShapeChanged(int index) {
    m_paintWidget->setShapeType(static_cast<ShapeType>(index));
}

void MainWindow::onWidthChanged(int val) {
    m_paintWidget->setPenWidth(val);
}

void MainWindow::onChoosePenColor() {
    QColor col = QColorDialog::getColor(m_paintWidget->penColor(), this, "Выберите цвет линии");
    if (col.isValid()) {
        m_paintWidget->setPenColor(col);
    }
}

void MainWindow::onChooseFillColor() {
    QColor initialColor = m_paintWidget->fillColor();
    if (initialColor.alpha() == 0) {
        initialColor = QColor(Qt::white);
    }

    QColor col = QColorDialog::getColor(initialColor, this, "Выберите цвет заливки", QColorDialog::ShowAlphaChannel);
    if (col.isValid()) {
        if (col.alpha() == 0) {
            col.setAlpha(255);
        }

        m_paintWidget->setFillColor(col);
    }
}

void MainWindow::onSave() {
    QString path = QFileDialog::getSaveFileName(this, "Сохранить сцену", "", "Binary Scene (*.bin)");
    if (!path.isEmpty()) {
        m_paintWidget->saveToFile(path);
    }
}

void MainWindow::onLoad() {
    QString path = QFileDialog::getOpenFileName(this, "Открыть сцену", "", "Binary Scene (*.bin)");
    if (!path.isEmpty()) {
        m_paintWidget->loadFromFile(path);
        m_widthBox->setValue(m_paintWidget->penWidth());
    }
}