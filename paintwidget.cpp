#include "paintwidget.h"
#include <QMouseEvent>
#include <QFile>
#include <QDataStream>

PaintWidget::PaintWidget(QWidget *parent)
    : QWidget(parent), m_currentMode(EditorMode::Draw), m_currentShapeType(ShapeType::Line),
    m_currentPenColor(Qt::black), m_currentFillColor(Qt::transparent), m_currentPenWidth(2),
    m_temporaryShape(nullptr), m_selectedShape(nullptr), m_isMovingShape(false)
{
    setAttribute(Qt::WA_StaticContents);
    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);
    m_currentFillColor.setAlpha(0);
}

PaintWidget::~PaintWidget() {
    clearScene();
}

void PaintWidget::clearScene() {
    qDeleteAll(m_shapes);
    m_shapes.clear();
    m_temporaryShape = nullptr;
    m_selectedShape = nullptr;
    update();
}

void PaintWidget::deleteSelected() {
    if (m_selectedShape) {
        m_shapes.removeOne(m_selectedShape);
        delete m_selectedShape;
        m_selectedShape = nullptr;
        update();
    }
}

void PaintWidget::setPenColor(const QColor& color) {
    m_currentPenColor = color;
    updateSelectedShapeProperties();
}

void PaintWidget::setFillColor(const QColor& color) {
    m_currentFillColor = color;
    updateSelectedShapeProperties();
}

void PaintWidget::setPenWidth(int width) {
    m_currentPenWidth = width;
    updateSelectedShapeProperties();
}

void PaintWidget::updateSelectedShapeProperties() {
    if (m_selectedShape && m_currentMode == EditorMode::Select) {
        m_selectedShape->setPenColor(m_currentPenColor);
        m_selectedShape->setFillColor(m_currentFillColor);
        m_selectedShape->setPenWidth(m_currentPenWidth);
        update();
    }
}

void PaintWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    for (Shape* shape : m_shapes) {
        shape->draw(painter);
    }

    if (m_temporaryShape) {
        m_temporaryShape->draw(painter);
    }
}

void PaintWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_lastMousePos = event->pos();

        if (m_currentMode == EditorMode::Draw) {
            m_temporaryShape = Shape::createShape(m_currentShapeType);
            if (m_temporaryShape) {
                m_temporaryShape->setPoints(event->pos(), event->pos());
                m_temporaryShape->setPenColor(m_currentPenColor);
                m_temporaryShape->setFillColor(m_currentFillColor);
                m_temporaryShape->setPenWidth(m_currentPenWidth);
            }
        }
        else if (m_currentMode == EditorMode::Select) {
            if (m_selectedShape) {
                m_selectedShape->setSelected(false);
                m_selectedShape = nullptr;
            }

            for (int i = m_shapes.size() - 1; i >= 0; --i) {
                if (m_shapes[i]->contains(event->pos())) {
                    m_selectedShape = m_shapes[i];
                    m_selectedShape->setSelected(true);
                    m_isMovingShape = true;

                    // Синхронизируем настройки на панели с выбранной фигурой
                    m_currentPenColor = m_selectedShape->penColor();
                    m_currentFillColor = m_selectedShape->fillColor();
                    m_currentPenWidth = m_selectedShape->penWidth();
                    break;
                }
            }
            update();
        }
    }
}

void PaintWidget::mouseMoveEvent(QMouseEvent *event) {
    if (m_currentMode == EditorMode::Draw && m_temporaryShape) {
        m_temporaryShape->setPoints(m_lastMousePos, event->pos());
        update();
    }
    else if (m_currentMode == EditorMode::Select && m_isMovingShape && m_selectedShape) {
        int dx = event->pos().x() - m_lastMousePos.x();
        int dy = event->pos().y() - m_lastMousePos.y();
        m_selectedShape->moveBy(dx, dy);
        m_lastMousePos = event->pos();
        update();
    }
}

void PaintWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        if (m_currentMode == EditorMode::Draw && m_temporaryShape) {
            m_temporaryShape->setPoints(m_lastMousePos, event->pos());
            m_shapes.append(m_temporaryShape);
            m_temporaryShape = nullptr;
            update();
        }
        else if (m_currentMode == EditorMode::Select) {
            m_isMovingShape = false;
        }
    }
}

void PaintWidget::saveToFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return;

    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_6_0);

    out << m_shapes.size();

    for (Shape* shape : m_shapes) {
        out << static_cast<int>(shape->type());
        shape->serialize(out);
    }
}

void PaintWidget::loadFromFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return;

    clearScene();

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_6_0);

    int size = 0;
    in >> size;

    for (int i = 0; i < size; ++i) {
        int typeInt;
        in >> typeInt;

        ShapeType type = static_cast<ShapeType>(typeInt);
        Shape* shape = Shape::createShape(type);
        if (shape) {
            shape->deserialize(in);
            m_shapes.append(shape);
        }
    }
    update();
}