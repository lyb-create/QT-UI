#ifndef VIDEODELEGATE_H
#define VIDEODELEGATE_H

#include <QStyledItemDelegate>
#include <QSize>

class VideoDelegate : public QStyledItemDelegate
{
    Q_OBJECT

public:
    explicit VideoDelegate(QObject *parent = nullptr);
    
    // 重写绘制方法
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;
    
    // 重写大小方法
    QSize sizeHint(const QStyleOptionViewItem &option,
                   const QModelIndex &index) const override;

private:
    void drawThumbnail(QPainter *painter, const QRect &rect, 
                      const QPixmap &pixmap) const;
    void drawVideoInfo(QPainter *painter, const QRect &rect,
                      const QString &title, const QString &author,
                      int likes, int views, int duration) const;
    QString formatDuration(int seconds) const;
    QString formatNumber(int number) const;
    
    static const int ITEM_WIDTH = 200;      // 网格项宽度
    static const int ITEM_HEIGHT = 280;     // 网格项高度
    static const int THUMBNAIL_WIDTH = 180; // 缩略图宽度
    static const int THUMBNAIL_HEIGHT = 180;// 缩略图高度（正方形）
    static const int PADDING = 10;
};

#endif // VIDEODELEGATE_H

