#ifndef PLAYER_H
#define PLAYER_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include<QGraphicsTextItem>
#include<QSoundEffect>
class Player : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    Player(QGraphicsItem *parent = nullptr);

    // QGraphicsItem interface
protected:
    void keyPressEvent(QKeyEvent *event) override;
private:
    void enemySpawn();
    void gameOver();
private:
    bool playing=true;
    QSoundEffect bulletSound;
    QGraphicsTextItem *messageItem=nullptr;
    // QObject interface
protected:
    void timerEvent(QTimerEvent *event) override;
};

#endif // PLAYER_H
