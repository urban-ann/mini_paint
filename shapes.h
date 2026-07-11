#ifndef SHAPES_H
#define SHAPES_H

#include <QPainter>
#include <QPoint>
#include <QColor>
#include <QRect>
#include <QDataStream>

enum class ShapeType : int {
    Line = 0,
    Rectangle,
    Ellipse,
    Circle,
    Triangle
};

class Shape {
protected:
    ShapeType m_type;
    QPoint m_startPoint;
    QPoint m_endPoint;
    QColor m_penColor;
    QColor m_fillColor;
    int m_penWidth;
    bool m_isSelected;

public:
    Shape(ShapeType type);
    virtual ~Shape() = default;

    void setPoints(const QPoint& start, const QPoint& end);
    void moveBy(int dx, int dy);

    void setPenColor(const QColor& color) { m_penColor = color; }
    QColor penColor() const { return m_penColor; }

    void setFillColor(const QColor& color) { m_fillColor = color; }
    QColor fillColor() const { return m_fillColor; }

    void setPenWidth(int width) { m_penWidth = width; }
    int penWidth() const { return m_penWidth; }

    void setSelected(bool selected) { m_isSelected = selected; }
    bool isSelected() const { return m_isSelected; }

    ShapeType type() const { return m_type; }
    QRect boundingRect() const;

    virtual void draw(QPainter& painter) = 0;
    virtual bool contains(const QPoint& point) = 0;

    virtual void serialize(QDataStream& out) const;
    virtual void deserialize(QDataStream& in);

    static Shape* createShape(ShapeType type);
};

class LineShape : public Shape {
public:
    LineShape() : Shape(ShapeType::Line) {}
    void draw(QPainter& painter) override;
    bool contains(const QPoint& point) override;
};

class RectangleShape : public Shape {
public:
    RectangleShape() : Shape(ShapeType::Rectangle) {}
    void draw(QPainter& painter) override;
    bool contains(const QPoint& point) override;
};

class EllipseShape : public Shape {
public:
    EllipseShape() : Shape(ShapeType::Ellipse) {}
    void draw(QPainter& painter) override;
    bool contains(const QPoint& point) override;
};

class CircleShape : public Shape {
public:
    CircleShape() : Shape(ShapeType::Circle) {}
    void draw(QPainter& painter) override;
    bool contains(const QPoint& point) override;
};

class TriangleShape : public Shape {
public:
    TriangleShape() : Shape(ShapeType::Triangle) {}
    void draw(QPainter& painter) override;
    bool contains(const QPoint& point) override;
};

#endif // SHAPES_H