// hermite.h
#ifndef HERMITE_H
#define HERMITE_H

#include <QWidget>
#include <QPoint>
#include <QVector>
#include <QPainter>
#include <QMouseEvent>

class HermiteWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HermiteWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void calculateHermiteCurve();
    QPointF hermitePoint(double t);
    
    QPointF P1;  // Start point
    QPointF P2;  // End point
    QPointF V1;  // Start vector
    QPointF V2;  // End vector
    
    QVector<QPointF> curvePoints;
    
    enum DragMode { None, DragP1, DragP2, DragV1, DragV2 };
    DragMode dragMode;
    int pointRadius;
    
    bool isNearPoint(const QPointF &click, const QPointF &point);
    void drawPoint(QPainter &painter, const QPointF &point, const QColor &color, const QString &label);
    void drawVector(QPainter &painter, const QPointF &start, const QPointF &vector, const QColor &color);
};

#endif // HERMITE_H
