#include "bullet.h"
#include<QGraphicsScene>
#include"GameSetting.h"
bullet::bullet(QGraphicsItem *parent):QGraphicsPixmapItem(parent)
{
    setPixmap(QPixmap(":/images/bullet.png"));
    this->setScale(GameSetting::BulletScale);
    startTimer(GameSetting::BulletTimer);
}


void bullet::timerEvent(QTimerEvent *)
{
    setPos(x(),y()-GameSetting::BulletSpeed);
    if(y()+boundingRect().height()*GameSetting::BulletScale<0)
    {
        scene()->removeItem(this);
        delete this;
    }
}
