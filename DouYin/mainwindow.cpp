#include "mainwindow.h"
#include "videodelegate.h"
#include <QFile>
#include <QApplication>
#include <QScrollBar>
#include <QDebug>
#include <QTimer>
#include <QScreen>
#include <QLabel>
#include <QLineEdit>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , isDragging(false)
    , isMaximized(false)
    , currentCategory("精选")
{
    // 设置无边框窗口
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    
    setupUI();
    loadStyleSheet();
    
    setWindowTitle("抖音视频列表");
    resize(900, 700);  // 调整窗口大小以适应网格布局
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    centralWidget->setStyleSheet("background-color: #161823;");
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // 设置标题栏
    setupTitleBar();
    
    // 创建内容区域布局（侧边栏+视频列表）
    contentLayout = new QHBoxLayout();
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    
    // 设置侧边栏
    setupSidebar();
    
    // 创建视频列表视图
    videoListView = new QListView(this);
    videoListView->setViewMode(QListView::IconMode);  // 网格模式
    videoListView->setFlow(QListView::LeftToRight);    // 从左到右排列
    videoListView->setSpacing(SPACING);                // 网格间距
    videoListView->setUniformItemSizes(true);          // 统一大小以便网格对齐
    videoListView->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    
    // 创建模型
    videoModel = new VideoListModel(this);
    videoListView->setModel(videoModel);
    
    // 设置自定义委托
    VideoDelegate *delegate = new VideoDelegate(this);
    videoListView->setItemDelegate(delegate);
    
    // 将侧边栏和视频列表添加到内容布局
    contentLayout->addWidget(sidebar);
    contentLayout->addWidget(videoListView, 1);  // 视频列表占据剩余空间
    
    // 将内容布局添加到主布局
    mainLayout->addLayout(contentLayout);
    
    // 连接滚动信号以实现懒加载
    connect(videoListView->verticalScrollBar(), &QScrollBar::valueChanged,
            this, [this](int value) {
                int maxValue = videoListView->verticalScrollBar()->maximum();
                int currentValue = value;
                
                // 当滚动到接近底部时（80%），加载更多数据
                if (maxValue > 0 && currentValue > maxValue * 0.8) {
                    videoModel->loadMore();
                }
            });
    
    // 延迟更新网格大小，确保窗口已显示
    QTimer::singleShot(0, this, [this]() {
        updateGridSize();
    });
}

void MainWindow::setupSidebar()
{
    // 创建侧边栏
    sidebar = new QWidget(this);
    sidebar->setFixedWidth(SIDEBAR_WIDTH);
    sidebar->setStyleSheet(
        "QWidget {"
        "    background-color: #1e1e1e;"
        "    border: none;"
        "}"
    );
    
    // 创建侧边栏布局
    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(0);
    
    // 创建列表控件
    sidebarList = new QListWidget(sidebar);
    sidebarList->setStyleSheet(
        "QListWidget {"
        "    background-color: #1e1e1e;"
        "    border: none;"
        "    outline: none;"
        "}"
        "QListWidget::item {"
        "    color: #cccccc;"
        "    padding: 10px 20px;"
        "    border: none;"
        "    background-color: transparent;"
        "    font-size: 14px;"
        "    min-height: 40px;"
        "    max-height: 40px;"
        "    height: 40px;"
        "}"
        "QListWidget::item:hover {"
        "    background-color: #2d2d2d;"
        "}"
        "QListWidget::item:selected {"
        "    background-color: #3d3d3d;"
        "    color: #ffffff;"
        "    border-left: 3px solid #ff0050;"
        "    min-height: 40px;"
        "    max-height: 40px;"
        "    height: 40px;"
        "}"
    );
    
    // 添加菜单项
    QStringList menuItems = {"精选", "推荐", "我的", "关注", "收藏", "历史"};
    for (const QString &item : menuItems) {
        QListWidgetItem *listItem = new QListWidgetItem(item, sidebarList);
        listItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        sidebarList->addItem(listItem);
    }
    
    // 设置默认选中第一项
    if (sidebarList->count() > 0) {
        sidebarList->setCurrentRow(0);
        currentCategory = menuItems[0];
    }
    
    // 连接点击信号
    connect(sidebarList, &QListWidget::itemClicked, this, &MainWindow::onSidebarItemClicked);
    
    sidebarLayout->addWidget(sidebarList);
}

void MainWindow::onSidebarItemClicked(QListWidgetItem *item)
{
    if (!item) return;
    
    QString category = item->text();
    currentCategory = category;
    
    qDebug() << "切换到分类:" << category;
    
    // 这里可以添加切换分类的逻辑
    // 例如：刷新视频列表、加载不同分类的数据等
    videoModel->refresh();
}

void MainWindow::setupTitleBar()
{
    // 创建标题栏容器（垂直布局，包含按钮行和导航栏）
    titleBar = new QWidget(this);
    titleBar->setFixedHeight(TITLE_BAR_HEIGHT + NAV_BAR_HEIGHT);
    titleBar->setStyleSheet(
        "QWidget {"
        "    background-color: #2b2b2b;"
        "    border: none;"
        "}"
    );
    
    // 创建标题栏主布局（垂直）
    QVBoxLayout *titleBarMainLayout = new QVBoxLayout(titleBar);
    titleBarMainLayout->setContentsMargins(0, 0, 0, 0);
    titleBarMainLayout->setSpacing(0);
    
    // 第一行：窗口控制按钮
    QWidget *buttonRow = new QWidget(titleBar);
    buttonRow->setFixedHeight(TITLE_BAR_HEIGHT);
    buttonRow->setStyleSheet("background-color: #2b2b2b;");
    
    titleBarLayout = new QHBoxLayout(buttonRow);
    titleBarLayout->setContentsMargins(10, 0, 0, 0);
    titleBarLayout->setSpacing(0);
    
    // 添加标题文本（可拖拽区域）
    QWidget *titleSpacer = new QWidget(buttonRow);
    titleSpacer->setStyleSheet("background: transparent;");
    titleBarLayout->addWidget(titleSpacer, 1);
    
    // 创建按钮
    minimizeButton = new QPushButton("—", buttonRow);
    maximizeButton = new QPushButton("□", buttonRow);
    closeButton = new QPushButton("×", buttonRow);
    
    // 设置按钮样式
    QString buttonStyle = 
        "QPushButton {"
        "    background-color: transparent;"
        "    color: white;"
        "    border: none;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "    padding: 0px 15px;"
        "    min-width: 40px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #3d3d3d;"
        "}"
        "QPushButton#closeButton:hover {"
        "    background-color: #e81123;"
        "}";
    
    minimizeButton->setStyleSheet(buttonStyle);
    maximizeButton->setStyleSheet(buttonStyle);
    closeButton->setStyleSheet(buttonStyle);
    closeButton->setObjectName("closeButton");
    
    // 连接按钮信号
    connect(minimizeButton, &QPushButton::clicked, this, &MainWindow::onMinimizeClicked);
    connect(maximizeButton, &QPushButton::clicked, this, &MainWindow::onMaximizeClicked);
    connect(closeButton, &QPushButton::clicked, this, &MainWindow::onCloseClicked);
    
    // 添加按钮到布局
    titleBarLayout->addWidget(minimizeButton);
    titleBarLayout->addWidget(maximizeButton);
    titleBarLayout->addWidget(closeButton);
    
    // 第二行：导航栏
    setupNavBar();
    
    // 将按钮行和导航栏添加到标题栏主布局
    titleBarMainLayout->addWidget(buttonRow);
    titleBarMainLayout->addWidget(navBar);
    
    // 将标题栏添加到主布局
    mainLayout->insertWidget(0, titleBar);
}

void MainWindow::setupNavBar()
{
    // 创建导航栏
    navBar = new QWidget(titleBar);
    navBar->setFixedHeight(NAV_BAR_HEIGHT);
    navBar->setStyleSheet(
        "QWidget {"
        "    background-color: #2b2b2b;"
        "    border-bottom: 1px solid #3d3d3d;"
        "}"
    );
    
    // 创建导航栏布局
    navBarLayout = new QHBoxLayout(navBar);
    navBarLayout->setContentsMargins(15, 8, 15, 8);
    navBarLayout->setSpacing(15);
    
    // 左侧：Logo
    logoLabel = new QLabel("抖音", navBar);
    logoLabel->setStyleSheet(
        "QLabel {"
        "    color: #ffffff;"
        "    font-size: 20px;"
        "    font-weight: bold;"
        "    background-color: transparent;"
        "    padding: 0px;"
        "}"
    );
    navBarLayout->addWidget(logoLabel);
    
    // 中间：搜索框
    searchBox = new QLineEdit(navBar);
    searchBox->setPlaceholderText("搜索");
    searchBox->setStyleSheet(
        "QLineEdit {"
        "    background-color: #3d3d3d;"
        "    border: 1px solid #4d4d4d;"
        "    border-radius: 20px;"
        "    color: #ffffff;"
        "    padding: 6px 15px;"
        "    font-size: 14px;"
        "    min-height: 20px;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #ff0050;"
        "    background-color: #4d4d4d;"
        "}"
        "QLineEdit::placeholder {"
        "    color: #999999;"
        "}"
    );
    navBarLayout->addWidget(searchBox, 1);  // 搜索框占据剩余空间
    
    // 右侧：按钮组
    QString navButtonStyle = 
        "QPushButton {"
        "    background-color: transparent;"
        "    color: #ffffff;"
        "    border: none;"
        "    font-size: 14px;"
        "    padding: 6px 12px;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #3d3d3d;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #4d4d4d;"
        "}";
    
    diamondButton = new QPushButton("充钻石", navBar);
    diamondButton->setStyleSheet(navButtonStyle);
    
    downloadButton = new QPushButton("下载客户端", navBar);
    downloadButton->setStyleSheet(navButtonStyle);
    
    wallpaperButton = new QPushButton("壁纸", navBar);
    wallpaperButton->setStyleSheet(navButtonStyle);
    
    notificationButton = new QPushButton("通知", navBar);
    notificationButton->setStyleSheet(navButtonStyle);
    
    messageButton = new QPushButton("私信", navBar);
    messageButton->setStyleSheet(navButtonStyle);
    
    uploadButton = new QPushButton("投稿", navBar);
    uploadButton->setStyleSheet(navButtonStyle);
    
    // 添加按钮到布局
    navBarLayout->addWidget(diamondButton);
    navBarLayout->addWidget(downloadButton);
    navBarLayout->addWidget(wallpaperButton);
    navBarLayout->addWidget(notificationButton);
    navBarLayout->addWidget(messageButton);
    navBarLayout->addWidget(uploadButton);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateGridSize();
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // 检查是否点击在标题栏区域（包括按钮行和导航栏）
        if (titleBar && titleBar->geometry().contains(event->pos())) {
            // 如果点击在按钮上，不拖拽
            QWidget *child = childAt(event->pos());
            if (child && (qobject_cast<QPushButton*>(child) || 
                          child->parentWidget() == minimizeButton ||
                          child->parentWidget() == maximizeButton ||
                          child->parentWidget() == closeButton)) {
                QMainWindow::mousePressEvent(event);
                return;
            }
            isDragging = true;
            dragStartPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
            event->accept();
            return;
        }
    }
    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (isDragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPosition().toPoint() - dragStartPosition);
        event->accept();
        return;
    }
    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        isDragging = false;
        event->accept();
        return;
    }
    QMainWindow::mouseReleaseEvent(event);
}

void MainWindow::onMinimizeClicked()
{
    showMinimized();
}

void MainWindow::onMaximizeClicked()
{
    if (isMaximized) {
        // 还原窗口
        showNormal();
        maximizeButton->setText("□");
        isMaximized = false;
    } else {
        // 最大化窗口
        showMaximized();
        maximizeButton->setText("❐");
        isMaximized = true;
    }
}

void MainWindow::onCloseClicked()
{
    close();
}

void MainWindow::updateGridSize()
{
    if (!videoListView || !videoListView->isVisible()) {
        return;
    }
    
    // 获取列表视图的可用宽度（已经减去了侧边栏宽度）
    int availableWidth = videoListView->viewport()->width();
    
    // 如果viewport宽度无效，尝试使用列表视图宽度减去滚动条宽度
    if (availableWidth <= 0) {
        availableWidth = videoListView->width();
        // 如果有垂直滚动条，减去滚动条宽度
        if (videoListView->verticalScrollBar()->isVisible()) {
            availableWidth -= videoListView->verticalScrollBar()->width();
        }
    }
    
    // 确保有最小宽度
    if (availableWidth < MIN_ITEM_WIDTH + SPACING) {
        availableWidth = MIN_ITEM_WIDTH + SPACING;
    }
    
    // 计算每行可以放置多少个项
    // 公式：可用宽度 = 项数 * 项宽度 + (项数 - 1) * 间距
    // 即：availableWidth = n * itemWidth + (n - 1) * SPACING
    // 解出：n = (availableWidth + SPACING) / (itemWidth + SPACING)
    
    int itemsPerRow = (availableWidth + SPACING) / (ITEM_WIDTH + SPACING);
    if (itemsPerRow < 1) {
        itemsPerRow = 1;
    }
    
    // 计算实际项宽度，使项能够均匀分布
    int actualItemWidth = (availableWidth - (itemsPerRow - 1) * SPACING) / itemsPerRow;
    
    // 限制项宽度在合理范围内
    if (actualItemWidth < MIN_ITEM_WIDTH) {
        actualItemWidth = MIN_ITEM_WIDTH;
        itemsPerRow = (availableWidth + SPACING) / (MIN_ITEM_WIDTH + SPACING);
        if (itemsPerRow < 1) itemsPerRow = 1;
        // 重新计算实际宽度
        actualItemWidth = (availableWidth - (itemsPerRow - 1) * SPACING) / itemsPerRow;
    } else if (actualItemWidth > MAX_ITEM_WIDTH) {
        actualItemWidth = MAX_ITEM_WIDTH;
        itemsPerRow = (availableWidth + SPACING) / (MAX_ITEM_WIDTH + SPACING);
        if (itemsPerRow < 1) itemsPerRow = 1;
        // 重新计算实际宽度
        actualItemWidth = (availableWidth - (itemsPerRow - 1) * SPACING) / itemsPerRow;
    }
    
    // 根据项宽度计算项高度（保持宽高比）
    int actualItemHeight = ITEM_HEIGHT * actualItemWidth / ITEM_WIDTH;
    
    // 设置网格大小
    videoListView->setGridSize(QSize(actualItemWidth, actualItemHeight));
}

void MainWindow::loadStyleSheet()
{
    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = QLatin1String(styleFile.readAll());
        qApp->setStyleSheet(style);
        styleFile.close();
    } else {
        // 如果资源文件不存在，尝试从文件系统加载
        QFile fileStyle("style.qss");
        if (fileStyle.open(QFile::ReadOnly)) {
            QString style = QLatin1String(fileStyle.readAll());
            qApp->setStyleSheet(style);
            fileStyle.close();
        }
    }
}

