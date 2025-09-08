#ifndef ENEMY_H
#define ENEMY_H

#include <QObject>
#include<QGraphicsPixmapItem>
class Enemy : public QObject,public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    Enemy(QGraphicsItem *parent = nullptr);
    ~Enemy(){
        // qDebug("析构Enemy");
    }

    // QObject interface
protected:
    void timerEvent(QTimerEvent *event) override;
};

#endif // ENEMY_H
