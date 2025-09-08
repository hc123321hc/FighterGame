#include "player.h"
#include<QKeyEvent>
#include"GameSetting.h"
#include<QGraphicsScene>
#include"enemy.h"
#include"bullet.h"
#include"health.h"
#include<QFontMetrics>
#include"score.h"
using namespace GameSetting;
Player::Player(QGraphicsItem *parent):QGraphicsPixmapItem(parent)
{
    bulletSound.setSource(QUrl("qrc:/sounds/bullet.wav"));
    setPixmap(QPixmap(":/images/fighter.png"));
    setScale(PlayerScale);
    setPos(SceneWidth/2-boundingRect().width()*PlayerScale/2,SceneHeight-boundingRect().height()*PlayerScale);
    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();
    startTimer(500);
}


void Player::keyPressEvent(QKeyEvent *event)
{
    switch(event->key()){
    case Qt::Key_Left:
        if(pos().x()>0)
            setPos(x()-PlayerMoveSpeed,y());
        break;
    case Qt::Key_Right:
        if(pos().x()<SceneWidth-boundingRect().width()*PlayerScale)
            setPos(x()+PlayerMoveSpeed,y());
        break;
    case Qt::Key_S:
        if(playing)return;
        playing=true;
        Health::getInstance().reset();
        Score::getInstance().reset();
        messageItem->hide();
        break;

    case Qt::Key_Space:
        bulletSound.play();
        bullet* bulle=new bullet;
        int temp=x()+boundingRect().width()*PlayerScale/2;
        temp-=bulle->boundingRect().width()*BulletScale/2;
        bulle->setPos(temp,y());
        scene()->addItem(bulle);

        break;
    }
}

void Player::enemySpawn()
{

    Enemy* enemy=new Enemy;
    scene()->addItem(enemy);

}

void Player::gameOver()
{
    playing =false;
    for(auto item:scene()->items()){
        if(typeid(*item)==typeid(Enemy)){
            scene()->removeItem(item);
            delete item;
        }
    }

    if(!messageItem){
        messageItem=new QGraphicsTextItem;
        scene()->addItem(messageItem);
        QString message("Game Over!按S键重新开始！");
        messageItem->setPlainText(message);
        messageItem->setDefaultTextColor(Qt::black);
        QFont font("Courier New",16*2,QFont::Bold);
        messageItem->setFont(font);
        QFontMetrics fm(font);
        int msgWidth=fm.horizontalAdvance(message);
        messageItem->setPos(GameSetting::SceneWidth/2-msgWidth/2,
                            GameSetting::SceneHeight/2);

    }
    else{
        messageItem->show();
    }
}


void Player::timerEvent(QTimerEvent *)
{
    if(playing){
        enemySpawn();
    }
    if(Health::getInstance().getHealth()<=0){
        gameOver();
    }
}
