#include "health.h"
#include "qfont.h"

Health::Health(QGraphicsItem *parent):QGraphicsTextItem(parent)
{
    reset();
}

void Health::decrease()
{
    --health;
    setPlainText("健康值："+QString::number(health));
}

int Health::getHealth()
{
    return health;
}

void Health::reset()
{
    health=GameSetting::Health;
    setPlainText("健康值："+QString::number(health));
    setDefaultTextColor(Qt::blue);
    setFont(QFont("Courier New",16,QFont::Bold));
    setPos(x(),16*2);
}
