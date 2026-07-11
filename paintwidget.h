#ifndef PAINTWIDGET_H
#define PAINTWIDGET_H

#include <QWidget>
#include <QList>
#include "shapes.h"

enum class EditorMode {
    Draw,
    Select
};

class PaintWidget : public QWidget {
    Q_OBJECT
private:
    QList<Shape*> m_shapes;
    EditorMode m_currentMode;
    ShapeType m_currentShapeType;

    QColor m_currentPenColor;
    QColor m_currentFillColor;
    int m_currentPenWidth;

    Shape* m_temporaryShape;
    Shape* m_selectedShape;
    QPoint m_lastMousePos;
    bool m_isMovingShape;

public:
    explicit PaintWidget(QWidget *parent = nullptr);
    ~PaintWidget();

    void setEditorMode(EditorMode mode) { m_currentMode = mode; }
    void setShapeType(ShapeType type) { m_currentShapeType = type; }

    void setPenColor(const QColor& color);
    QColor penColor() const { return m_currentPenColor; }

    void setFillColor(const QColor& color);
    QColor fillColor() const { return m_currentFillColor; }

    void setPenWidth(int width);
    int penWidth() const { return m_currentPenWidth; }

    void clearScene();
    void deleteSelected();
    void updateSelectedShapeProperties();

    void saveToFile(const QString& filename);
    void loadFromFile(const QString& filename);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
};

#endif // PAINTWIDGET_H