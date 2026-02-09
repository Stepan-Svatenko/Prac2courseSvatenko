#include "hermite.h"
#include <QPainter>
#include <QPen>
#include <cmath>

HermiteWidget::HermiteWidget(QWidget *parent)
    : QWidget(parent), dragMode(None), pointRadius(8)
{
    // default values
    P1 = QPointF(100, 300);
    P2 = QPointF(500, 300);
    V1 = QPointF(150, -100);
    V2 = QPointF(150, 100);
    
    setMinimumSize(600, 400);
    setMouseTracking(true);
    
    calculateHermiteCurve();
}

QPointF HermiteWidget::hermitePoint(double t)
{
    double h1 = 2*t*t*t - 3*t*t + 1;
    double h2 = -2*t*t*t + 3*t*t;
    double h3 = t*t*t - 2*t*t + t;
    double h4 = t*t*t - t*t;
    
    double x = h1 * P1.x() + h2 * P2.x() + h3 * V1.x() + h4 * V2.x();
    double y = h1 * P1.y() + h2 * P2.y() + h3 * V1.y() + h4 * V2.y();
    
    return QPointF(x, y);
}

void HermiteWidget::calculateHermiteCurve()
{
    curvePoints.clear();
    
    int numPoints = 100;
    for (int i = 0; i <= numPoints; ++i) {
        double t = static_cast<double>(i) / numPoints;
        curvePoints.append(hermitePoint(t));
    }
}

void HermiteWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Background
    painter.fillRect(rect(), Qt::white);
    
    // Draw grid
    painter.setPen(QPen(QColor(230, 230, 230), 1));
    for (int x = 0; x < width(); x += 50) {
        painter.drawLine(x, 0, x, height());
    }
    for (int y = 0; y < height(); y += 50) {
        painter.drawLine(0, y, width(), y);
    }
    
    // Draw Hermite curve
    painter.setPen(QPen(Qt::blue, 3));
    for (int i = 0; i < curvePoints.size() - 1; ++i) {
        painter.drawLine(curvePoints[i], curvePoints[i + 1]);
    }
    
    // Draw tangent
    drawVector(painter, P1, V1, QColor(255, 100, 100));
    drawVector(painter, P2, V2, QColor(100, 255, 100));
    
    // Draw control
    drawPoint(painter, P1, Qt::red, "P1");
    drawPoint(painter, P2, Qt::darkGreen, "P2");
    
    // Draw endpoints
    drawPoint(painter, P1 + V1, QColor(255, 150, 150), "V1");
    drawPoint(painter, P2 + V2, QColor(150, 255, 150), "V2");
    
}

void HermiteWidget::drawPoint(QPainter &painter, const QPointF &point, const QColor &color, const QString &label)
{
    painter.setBrush(color);
    painter.setPen(QPen(color.darker(), 2));
    painter.drawEllipse(point, pointRadius, pointRadius);
    
    painter.setPen(Qt::black);
    painter.drawText(point.x() + 12, point.y() - 5, label);
}

void HermiteWidget::drawVector(QPainter &painter, const QPointF &start, const QPointF &vector, const QColor &color)
{
    QPointF end = start + vector;
    
    // line
    painter.setPen(QPen(color, 2, Qt::DashLine));
    painter.drawLine(start, end);
    
    // arrow
    double angle = std::atan2(vector.y(), vector.x());
    double arrowSize = 10;
    
    QPointF arrowP1 = end - QPointF(arrowSize * std::cos(angle - M_PI / 6),
                                     arrowSize * std::sin(angle - M_PI / 6));
    QPointF arrowP2 = end - QPointF(arrowSize * std::cos(angle + M_PI / 6),
                                     arrowSize * std::sin(angle + M_PI / 6));
    
    painter.setBrush(color);
    painter.setPen(QPen(color, 2));
    QPolygonF arrowHead;
    arrowHead << end << arrowP1 << arrowP2;
    painter.drawPolygon(arrowHead);
}

bool HermiteWidget::isNearPoint(const QPointF &click, const QPointF &point)
{
    return (click - point).manhattanLength() < pointRadius * 2;
}

void HermiteWidget::mousePressEvent(QMouseEvent *event)
{
    QPointF pos = event->pos();
    
    if (isNearPoint(pos, P1)) {
        dragMode = DragP1;
    } else if (isNearPoint(pos, P2)) {
        dragMode = DragP2;
    } else if (isNearPoint(pos, P1 + V1)) {
        dragMode = DragV1;
    } else if (isNearPoint(pos, P2 + V2)) {
        dragMode = DragV2;
    }
}

void HermiteWidget::mouseMoveEvent(QMouseEvent *event)
{
    QPointF pos = event->pos();
    
    if (dragMode == DragP1) {
        P1 = pos;
        calculateHermiteCurve();
        update();
    } else if (dragMode == DragP2) {
        P2 = pos;
        calculateHermiteCurve();
        update();
    } else if (dragMode == DragV1) {
        V1 = pos - P1;
        calculateHermiteCurve();
        update();
    } else if (dragMode == DragV2) {
        V2 = pos - P2;
        calculateHermiteCurve();
        update();
    }
}

void HermiteWidget::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    dragMode = None;
}
