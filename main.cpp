#include<QGraphicsView>
#include<QIcon>
#include <QApplication>
#include"GameSetting.h"
#include"player.h"
#include"score.h"
#include"health.h"
#include<QMediaPlayer>
#include<QtMultimedia>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //设置标题
    a.setApplicationDisplayName("飞机大战");
    QApplication::setWindowIcon(QIcon(":/images/fighter.png"));
    //创建场景
    Player *player=new Player;
    QGraphicsScene* scene=new QGraphicsScene;
    scene->addItem(player);
    scene->setStickyFocus(true);//不会再不点击时候，取消player的focus
    scene->setSceneRect(0,0,GameSetting::SceneWidth,GameSetting::SceneHeight);
    scene->setBackgroundBrush(QImage(":/images/bg.jpg"));
    //创建分数
    scene->addItem(&Score::getInstance());
    //创建健康值
    scene->addItem(&Health::getInstance());

    //创建摄像机
    QGraphicsView view(scene);
    view.setFixedSize(GameSetting::SceneWidth,GameSetting::SceneHeight);
    view.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view.show();

    QMediaPlayer bgMusic;
    QAudioOutput audioOutput;
    bgMusic.setAudioOutput(&audioOutput);
    bgMusic.setSource(QUrl("qrc:/sounds/bgsound.mp3"));
    bgMusic.play();

    return a.exec();
}
