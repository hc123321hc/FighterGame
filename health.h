#ifndef HEALTH_H
#define HEALTH_H

#include <QGraphicsTextItem>
#include <QObject>
#include"GameSetting.h"

class Health : public QGraphicsTextItem
{
    Q_OBJECT
public:
    Health(QGraphicsItem *parent = nullptr);
    void decrease();
    void reset();
    int getHealth();
    static Health& getInstance(){
        static Health obj;
        return obj;
    }
private:

    int health=GameSetting::Health;
};

#endif // HEALTH_H
