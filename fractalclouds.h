// fractalclouds.h
#ifndef FRACTALCLOUDS_H
#define FRACTALCLOUDS_H

#include <QWidget>
#include <QVector>
#include <QPointF>
#include <QColor>
#include <QTimer>
#include <random>

struct CloudSegment {
    QPointF start;
    QPointF end;
    QColor color;
    int order;
};

class FractalCloudsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FractalCloudsWidget(QWidget *parent = nullptr);
    void setOrder(int order);
    void regenerateClouds();

protected:
    void paintEvent(QPaintEvent *event) override;


private:
    void generateCloud(const QPointF &start, const QPointF &end, int order, const QColor &baseColor);
    void harterHeighwayFractal(const QPointF &p1, const QPointF &p2, int order, const QColor &color);
    QColor randomBlueShade();
    QPointF randomPoint();
    
    QVector<CloudSegment> cloudSegments;
    int fractalOrder;
    int numClouds;
    
    double windOffset;
    
    // Random
    std::mt19937 rng;
    std::uniform_real_distribution<double> colorDist;
    std::uniform_real_distribution<double> posDist;
};

#endif // FRACTALCLOUDS_H
