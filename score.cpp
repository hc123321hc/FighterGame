#include "score.h"
#include<QFont>
Score::Score(QGraphicsItem *parent): QGraphicsTextItem{parent}
{
    reset();
}

void Score::increase()
{
    ++score;
    setPlainText("分 数："+QString::number(score));
}

void Score::reset()
{
    score=0;
    setPlainText("分 数："+QString::number(score));
    setDefaultTextColor(Qt::green);
    setFont(QFont("Courier New",16,QFont::Bold));
}

