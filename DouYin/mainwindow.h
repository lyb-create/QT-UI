#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListView>
#include <QVBoxLayout>
#include <QWidget>
#include <QResizeEvent>
#include <QMouseEvent>
#include <QPushButton>
#include <QHBoxLayout>
#include <QPoint>
#include <QListWidget>
#include <QListWidgetItem>
#include <QLineEdit>
#include <QLabel>
#include "videolistmodel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void onMinimizeClicked();
    void onMaximizeClicked();
    void onCloseClicked();

private slots:
    void onSidebarItemClicked(QListWidgetItem *item);

private:
    void setupUI();
    void loadStyleSheet();
    void updateGridSize();
    void setupTitleBar();
    void setupNavBar();
    void setupSidebar();

    QWidget *centralWidget;
    QWidget *titleBar;
    QWidget *sidebar;
    QWidget *navBar;  // 导航栏（logo、搜索框、按钮）
    QVBoxLayout *mainLayout;
    QHBoxLayout *contentLayout;  // 内容区域布局（侧边栏+视频列表）
    QHBoxLayout *titleBarLayout;  // 标题栏按钮行布局
    QHBoxLayout *navBarLayout;    // 导航栏布局
    QListView *videoListView;
    QListWidget *sidebarList;
    VideoListModel *videoModel;
    
    QPushButton *minimizeButton;
    QPushButton *maximizeButton;
    QPushButton *closeButton;
    
    // 导航栏组件
    QLabel *logoLabel;
    QLineEdit *searchBox;
    QPushButton *diamondButton;      // 充钻石
    QPushButton *downloadButton;     // 下载客户端
    QPushButton *wallpaperButton;    // 壁纸
    QPushButton *notificationButton; // 通知
    QPushButton *messageButton;      // 私信
    QPushButton *uploadButton;       // 投稿
    
    bool isDragging;
    QPoint dragStartPosition;
    bool isMaximized;
    QString currentCategory;  // 当前选中的分类
    
    static const int ITEM_WIDTH = 200;   // 基础项宽度
    static const int ITEM_HEIGHT = 280;  // 项高度
    static const int MIN_ITEM_WIDTH = 150; // 最小项宽度
    static const int MAX_ITEM_WIDTH = 300; // 最大项宽度
    static const int SPACING = 12;        // 网格间距
    static const int TITLE_BAR_HEIGHT = 40; // 标题栏按钮行高度
    static const int NAV_BAR_HEIGHT = 50;   // 导航栏高度
    static const int SIDEBAR_WIDTH = 180;   // 侧边栏宽度
};

#endif // MAINWINDOW_H

