#ifndef UIDEMO08_H
#define UIDEMO08_H

#include <QWidget>
#include "myhelper.h"

#define EXIT_CODE_REBOOT 123456789
class QToolButton;

namespace Ui {
class MainUI;
}

class MainUI : public QWidget {
    Q_OBJECT

   public:
    explicit MainUI(QWidget *parent = nullptr);
    ~MainUI();
    QString user;
    void SetUser(QString user);

   private:
    Ui::MainUI *ui;
    QStatusBar *bar;
    QLabel *verLabel;
    QLabel *statusLabel;
    QWidget *data_view;
    QList<int> pixCharMain;
    QList<QToolButton *> btnsMain;
    QList<int> pixCharConfig;
    QList<QToolButton *> btnsConfig;
    QTimer *timer;

    // StringListModel list_model;
    QMenu *title_menu;
    QMenu *langue_menu;
    QMenu *theme_menu;
    QList<QAction *> updateActs;
    QActionGroup *langueGroup;
    QActionGroup *themeGroup;
    QAction *setChinese;
    QAction *setEnglish;
    QAction *setBlue;
    QAction *setBlack;
    QAction *setWhite;
    QWidget *viewDev;
    QSettings *settings;
    int user_privilege;
    bool load_config();
   private slots:
    void initForm();
    void buttonClick();
    void initLeftMain();
    void initLeftConfig();
    void leftMainClick();
    void leftConfigClick();
    void timerUpDate();

    void menuClick();
    void changeTheme(QAction *);
};

#endif  // UIDEMO08_H
