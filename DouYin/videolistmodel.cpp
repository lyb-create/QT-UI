#include "videolistmodel.h"
#include <QRandomGenerator>
#include <QPainter>
#include <QColor>
#include <QDebug>

VideoListModel::VideoListModel(QObject *parent)
    : QAbstractListModel(parent)
    , m_totalCount(1000)  // 模拟1000个视频
    , m_loadedCount(0)
    , m_batchSize(20)     // 每次加载20个
    , m_visibleStart(0)
    , m_visibleEnd(0)
{
    m_thumbnailCache.setMaxCost(100); // 最多缓存100张缩略图
    
    // 初始加载一批数据
    loadMore();
}

int VideoListModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_loadedCount;
}

QVariant VideoListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_loadedCount) {
        return QVariant();
    }
    
    const VideoItem &item = m_videos.at(index.row());
    
    switch (role) {
    case Qt::DisplayRole:
        return item.title;
    case Qt::UserRole + 1:  // 标题
        return item.title;
    case Qt::UserRole + 2:  // 作者
        return item.author;
    case Qt::UserRole + 3:  // 缩略图
        return item.thumbnail;
    case Qt::UserRole + 4:  // 点赞数
        return item.likes;
    case Qt::UserRole + 5:  // 播放量
        return item.views;
    case Qt::UserRole + 6:  // 时长
        return item.duration;
    default:
        return QVariant();
    }
}

Qt::ItemFlags VideoListModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

void VideoListModel::loadMore()
{
    if (m_loadedCount >= m_totalCount) {
        return; // 已加载全部数据
    }
    
    int startRow = m_loadedCount;
    int count = qMin(m_batchSize, m_totalCount - m_loadedCount);
    
    beginInsertRows(QModelIndex(), startRow, startRow + count - 1);
    
    generateMockData(count);
    m_loadedCount += count;
    
    endInsertRows();
    
    qDebug() << "Loaded" << count << "items, total:" << m_loadedCount;
}

void VideoListModel::refresh()
{
    beginResetModel();
    m_videos.clear();
    m_loadedCount = 0;
    m_thumbnailCache.clear();
    endResetModel();
    
    loadMore();
}

VideoItem VideoListModel::getVideoItem(int index) const
{
    if (index >= 0 && index < m_videos.size()) {
        return m_videos.at(index);
    }
    return VideoItem();
}

void VideoListModel::setVisibleRange(int start, int end)
{
    m_visibleStart = start;
    m_visibleEnd = end;
    
    // 可以在这里实现更精细的虚拟滚动优化
    // 例如：只加载可视区域附近的数据
}

void VideoListModel::generateMockData(int count)
{
    QStringList titles = {
        "超美风景，一定要看！", "搞笑日常分享", "美食制作教程",
        "旅行vlog记录", "音乐分享", "舞蹈挑战", "宠物日常",
        "科技评测", "穿搭分享", "健身打卡", "读书心得",
        "电影推荐", "游戏实况", "手工制作", "生活小技巧"
    };
    
    QStringList authors = {
        "用户123", "创作者456", "视频达人789", "生活记录者",
        "旅行家", "美食家", "音乐人", "舞蹈家", "宠物爱好者"
    };
    
    for (int i = 0; i < count; ++i) {
        VideoItem item;
        item.id = QString("video_%1").arg(m_loadedCount + i);
        item.title = titles.at(QRandomGenerator::global()->bounded(titles.size())) 
                     + QString(" #%1").arg(m_loadedCount + i + 1);
        item.author = authors.at(QRandomGenerator::global()->bounded(authors.size()));
        item.duration = 30 + QRandomGenerator::global()->bounded(300); // 30-330秒
        item.likes = QRandomGenerator::global()->bounded(100000);
        item.views = QRandomGenerator::global()->bounded(1000000);
        item.coverUrl = QString("cover_%1").arg(m_loadedCount + i);
        
        // 生成模拟缩略图（实际应用中应该从网络或文件加载）
        item.thumbnail = loadThumbnail(item.coverUrl);
        
        m_videos.append(item);
    }
}

QPixmap VideoListModel::loadThumbnail(const QString &url) const
{
    // 检查缓存
    if (m_thumbnailCache.contains(url)) {
        return *m_thumbnailCache.object(url);
    }
    
    // 生成模拟缩略图（实际应用中应该从网络或文件加载）
    QPixmap pixmap(320, 180);
    pixmap.fill(QColor(
        QRandomGenerator::global()->bounded(50, 200),
        QRandomGenerator::global()->bounded(50, 200),
        QRandomGenerator::global()->bounded(50, 200)
    ));
    
    // 在缩略图上绘制一些装饰
    QPainter painter(&pixmap);
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 24, QFont::Bold));
    painter.drawText(pixmap.rect(), Qt::AlignCenter, 
                     QString("视频\n%1").arg(m_loadedCount + m_videos.size()));
    
    // 缓存缩略图
    QPixmap *cached = new QPixmap(pixmap);
    m_thumbnailCache.insert(url, cached);
    
    return pixmap;
}

