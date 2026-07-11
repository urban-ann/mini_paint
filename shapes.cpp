#include "shapes.h"
#include <QPainterPath>
#include <cmath>

Shape::Shape(ShapeType type)
    : m_type(type), m_penColor(Qt::black), m_fillColor(Qt::transparent), m_penWidth(2), m_isSelected(false)
{m_fillColor.setAlpha(0);}

void Shape::setPoints(const QPoint& start, const QPoint& end) {
    m_startPoint = start;
    m_endPoint = end;
}

void Shape::moveBy(int dx, int dy) {
    m_startPoint += QPoint(dx, dy);
    m_endPoint += QPoint(dx, dy);
}

QRect Shape::boundingRect() const {
    return QRect(m_startPoint, m_endPoint).normalized();
}

void Shape::serialize(QDataStream& out) const {
    out << m_startPoint << m_endPoint << m_penColor << m_fillColor << m_penWidth;
}

void Shape::deserialize(QDataStream& in) {
    in >> m_startPoint >> m_endPoint >> m_penColor >> m_fillColor >> m_penWidth;
}

Shape* Shape::createShape(ShapeType type) {
    switch (type) {
    case ShapeType::Line:      return new LineShape();
    case ShapeType::Rectangle: return new RectangleShape();
    case ShapeType::Ellipse:   return new EllipseShape();
    case ShapeType::Circle:    return new CircleShape();
    case ShapeType::Triangle:  return new TriangleShape();
    }
    return nullptr;
}

void LineShape::draw(QPainter& painter) {
    painter.setPen(QPen(m_isSelected ? Qt::blue : m_penColor, m_penWidth, m_isSelected ? Qt::DashLine : Qt::SolidLine));
    painter.drawLine(m_startPoint, m_endPoint);
}

bool LineShape::contains(const QPoint& point) {
    QPainterPath path;
    path.moveTo(m_startPoint);
    path.lineTo(m_endPoint);
    return QPainterPathStroker().createStroke(path).contains(point);
}

void RectangleShape::draw(QPainter& painter) {
    painter.setPen(QPen(m_isSelected ? Qt::blue : m_penColor, m_penWidth, m_isSelected ? Qt::DashLine : Qt::SolidLine));
    painter.setBrush(m_fillColor);
    painter.drawRect(boundingRect());
}

bool RectangleShape::contains(const QPoint& point) {
    return boundingRect().contains(point);
}

void EllipseShape::draw(QPainter& painter) {
    painter.setPen(QPen(m_isSelected ? Qt::blue : m_penColor, m_penWidth, m_isSelected ? Qt::DashLine : Qt::SolidLine));
    painter.setBrush(m_fillColor);
    painter.drawEllipse(boundingRect());
}

bool EllipseShape::contains(const QPoint& point) {
    QPainterPath path;
    path.addEllipse(boundingRect());
    return path.contains(point);
}

void CircleShape::draw(QPainter& painter) {
    painter.setPen(QPen(m_isSelected ? Qt::blue : m_penColor, m_penWidth, m_isSelected ? Qt::DashLine : Qt::SolidLine));
    painter.setBrush(m_fillColor);
    QRect r = boundingRect();
    int side = std::min(r.width(), r.height());
    painter.drawEllipse(QRect(r.topLeft(), QSize(side, side)));
}

bool CircleShape::contains(const QPoint& point) {
    QRect r = boundingRect();
    int side = std::min(r.width(), r.height());
    QPainterPath path;
    path.addEllipse(QRect(r.topLeft(), QSize(side, side)));
    return path.contains(point);
}

void TriangleShape::draw(QPainter& painter) {
    painter.setPen(QPen(m_isSelected ? Qt::blue : m_penColor, m_penWidth, m_isSelected ? Qt::DashLine : Qt::SolidLine));
    painter.setBrush(m_fillColor);
    QRect r = boundingRect();
    QPolygon triangle;
    triangle << QPoint(r.left() + r.width() / 2, r.top()) << r.bottomLeft() << r.bottomRight();
    painter.drawPolygon(triangle);
}

bool TriangleShape::contains(const QPoint& point) {
    QRect r = boundingRect();
    QPolygon triangle;
    triangle << QPoint(r.left() + r.width() / 2, r.top()) << r.bottomLeft() << r.bottomRight();
    return triangle.containsPoint(point, Qt::OddEvenFill);
}