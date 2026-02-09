
#include "fractalclouds.h"
#include <QPainter>
#include <QPen>
#include <cmath>
#include <QRandomGenerator>

FractalCloudsWidget::FractalCloudsWidget(QWidget *parent)
    : QWidget(parent), 
      fractalOrder(4), 
      numClouds(15),
      windOffset(0.0),
      rng(std::random_device{}()),
      colorDist(0.0, 1.0),
      posDist(0.0, 1.0)
{
    setMinimumSize(800, 600);
    
    
    regenerateClouds();
}

void FractalCloudsWidget::setOrder(int order)
{
    fractalOrder = qBound(1, order, 8);
    regenerateClouds();
}

QColor FractalCloudsWidget::randomBlueShade(){
    int blueVariant = QRandomGenerator::global()->bounded(5);
    
    switch(blueVariant) {
        case 0:
            return QColor(135 + QRandomGenerator::global()->bounded(40), 
                         206 + QRandomGenerator::global()->bounded(40), 
                         235 + QRandomGenerator::global()->bounded(20));
        case 1:
            return QColor(100 + QRandomGenerator::global()->bounded(50), 
                         149 + QRandomGenerator::global()->bounded(50), 
                         237 + QRandomGenerator::global()->bounded(18));
        case 2:
            return QColor(176 + QRandomGenerator::global()->bounded(50), 
                         224 + QRandomGenerator::global()->bounded(20), 
                         230 + QRandomGenerator::global()->bounded(20));
        case 3:
            return QColor(70 + QRandomGenerator::global()->bounded(60), 
                         130 + QRandomGenerator::global()->bounded(60), 
                         180 + QRandomGenerator::global()->bounded(60));
        default:
            return QColor(100 + QRandomGenerator::global()->bounded(50), 
                         149 + QRandomGenerator::global()->bounded(50), 
                         237 + QRandomGenerator::global()->bounded(18));
    }
}

QPointF FractalCloudsWidget::randomPoint()
{
    double x = posDist(rng) * width();
    double y = posDist(rng) * height() * 0.7; // Upper 70% of screen
    return QPointF(x, y);
}

void FractalCloudsWidget::harterHeighwayFractal(const QPointF &p1, const QPointF &p2, 
                                                int order, const QColor &color)
{
    if (order == 0) {
        // Base case: draw line segment
        CloudSegment segment;
        segment.start = p1;
        segment.end = p2;
        segment.color = color;
        segment.order = order;
        cloudSegments.append(segment);
        return;
    }

    QPointF mid = (p1 + p2) / 2.0;
    

    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    double length = std::sqrt(dx * dx + dy * dy);
    
    double perpX = -dy / 2.0;
    double perpY = dx / 2.0;
    
    double randomFactor = 0.3 + colorDist(rng) * 0.4;
    perpX *= randomFactor;
    perpY *= randomFactor;
    
    QPointF offset(perpX, perpY);
    QPointF newPoint = mid + offset;
    
    // color for depth
    QColor newColor = color;
    int variation = QRandomGenerator::global()->bounded(-15, 15);
    newColor.setRed(qBound(0, color.red() + variation, 255));
    newColor.setGreen(qBound(0, color.green() + variation, 255));
    newColor.setBlue(qBound(0, color.blue() + variation, 255));
    
    // generate fractals
    harterHeighwayFractal(p1, newPoint, order - 1, newColor);
    harterHeighwayFractal(newPoint, p2, order - 1, newColor);
}

void FractalCloudsWidget::generateCloud(const QPointF &start, const QPointF &end, 
                                       int order, const QColor &baseColor)
{
    harterHeighwayFractal(start, end, order, baseColor);
}

void FractalCloudsWidget::regenerateClouds()
{
    cloudSegments.clear();
    
    for (int i = 0; i < numClouds; ++i) {
        QPointF start = randomPoint();
        
        // Random width
        double cloudWidth = 50 + posDist(rng) * 200;
        QPointF end = start + QPointF(cloudWidth, posDist(rng) * 30 - 15);
        
        QColor cloudColor = randomBlueShade();
        
        generateCloud(start, end, fractalOrder, cloudColor);
    }
    
    update();
}


void FractalCloudsWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // gradient background
    QLinearGradient gradient(0, 0, 0, height());
    gradient.setColorAt(0.0, QColor(135, 206, 250));
    gradient.setColorAt(0.5, QColor(176, 224, 230));
    gradient.setColorAt(1.0, QColor(230, 240, 255));
    painter.fillRect(rect(), gradient);
    
    // cloud fractals
    for (const CloudSegment &segment : cloudSegments) {
        QPointF start = segment.start + QPointF(windOffset * 0.1, 0);
        QPointF end = segment.end + QPointF(windOffset * 0.1, 0);        

        if (start.x() > width()) {
            start.setX(start.x() - width() - 200);
            end.setX(end.x() - width() - 200);
        }
        
        int lineWidth = qMax(1, 4 - segment.order);
        painter.setPen(QPen(segment.color, lineWidth, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(start, end);
    }
    
    // Draw title and controls
    painter.setPen(Qt::black);
    QFont font = painter.font();
    font.setPointSize(12);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(10, 25, "Хмарне небо");
    
    font.setBold(false);
    font.setPointSize(10);
    painter.setFont(font);
    painter.drawText(10, 45, QString("Порядок фракталу: %1").arg(fractalOrder));
    painter.drawText(10, 65, QString("Кількість хмар: %1").arg(numClouds));
}
