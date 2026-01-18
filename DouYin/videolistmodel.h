#ifndef VIDEOLISTMODEL_H
#define VIDEOLISTMODEL_H

#include <QAbstractListModel>
#include <QString>
#include <QPixmap>
#include <QCache>
#include <QTimer>

struct VideoItem {
    QString id;
    QString title;
    QString author;
    QString coverUrl;  // 缩略图URL或路径
    int duration;      // 视频时长（秒）
    int likes;         // 点赞数
    int views;         // 播放量
    QPixmap thumbnail; // 缓存的缩略图
};

class VideoListModel : public QAbstractListModel
{
    Q_OBJECT

public:
    explicit VideoListModel(QObject *parent = nullptr);
    
    // QAbstractItemModel接口
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    
    // 自定义方法
    void loadMore();
    void refresh();
    VideoItem getVideoItem(int index) const;
    
    // 设置可视区域范围（用于虚拟滚动优化）
    void setVisibleRange(int start, int end);

private:
    void generateMockData(int count);
    QPixmap loadThumbnail(const QString &url) const;
    
    QList<VideoItem> m_videos;
    int m_totalCount;  // 模拟的总数据量
    int m_loadedCount; // 已加载的数据量
    int m_batchSize;   // 每次加载的数量
    
    // 可视区域缓存
    int m_visibleStart;
    int m_visibleEnd;
    
    // 缩略图缓存
    mutable QCache<QString, QPixmap> m_thumbnailCache;
};

#endif // VIDEOLISTMODEL_H

