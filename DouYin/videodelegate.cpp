#include "videodelegate.h"
#include <QPainter>
#include <QFontMetrics>
#include <QApplication>
#include <QStyleOptionViewItem>
#include <QModelIndex>
#include <QPixmap>
#include <QColor>
#include <QPen>
#include <QBrush>

VideoDelegate::VideoDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void VideoDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const
{
    if (!index.isValid()) {
        return;
    }
    
    painter->save();
    
    // 获取数据
    QString title = index.data(Qt::UserRole + 1).toString();
    QString author = index.data(Qt::UserRole + 2).toString();
    QPixmap thumbnail = index.data(Qt::UserRole + 3).value<QPixmap>();
    int likes = index.data(Qt::UserRole + 4).toInt();
    int views = index.data(Qt::UserRole + 5).toInt();
    int duration = index.data(Qt::UserRole + 6).toInt();
    
    QRect rect = option.rect;
    
    // 绘制背景
    if (option.state & QStyle::State_Selected) {
        painter->fillRect(rect, QColor(240, 240, 245));
    } else if (option.state & QStyle::State_MouseOver) {
        painter->fillRect(rect, QColor(250, 250, 255));
    } else {
        painter->fillRect(rect, Qt::white);
    }
    
    // 绘制边框
    painter->setPen(QPen(QColor(230, 230, 230), 1));
    painter->setBrush(Qt::NoBrush);
    painter->drawRoundedRect(rect.adjusted(1, 1, -1, -1), 8, 8);
    
    // 计算布局（网格模式：缩略图在上，信息在下）
    int padding = PADDING;
    // 根据实际项宽度动态计算缩略图大小（保持比例）
    int thumbnailWidth = rect.width() - padding * 2;
    int thumbnailHeight = thumbnailWidth; // 正方形缩略图
    int thumbnailX = rect.left() + padding;
    int thumbnailY = rect.top() + padding;
    QRect thumbnailRect(thumbnailX, thumbnailY, thumbnailWidth, thumbnailHeight);
    
    int infoX = rect.left() + padding;
    int infoY = thumbnailRect.bottom() + padding;
    int infoWidth = rect.width() - padding * 2;
    int infoHeight = rect.height() - infoY - padding;
    QRect infoRect(infoX, infoY, infoWidth, infoHeight);
    
    // 绘制缩略图
    drawThumbnail(painter, thumbnailRect, thumbnail);
    
    // 在缩略图右上角绘制时长
    QString durationStr = formatDuration(duration);
    QFont durationFont = painter->font();
    durationFont.setPointSize(9);
    durationFont.setBold(true);
    painter->setFont(durationFont);
    QFontMetrics durationMetrics(durationFont);
    int durationWidth = durationMetrics.horizontalAdvance(durationStr);
    int durationX = thumbnailRect.right() - durationWidth - 8;
    int durationY = thumbnailRect.top() + 6;
    QRect durationBgRect(durationX - 4, durationY - 2, durationWidth + 8, 18);
    painter->fillRect(durationBgRect, QColor(0, 0, 0, 180));
    painter->setPen(Qt::white);
    painter->drawText(durationX, durationY + durationMetrics.ascent(), durationStr);
    
    // 绘制视频信息
    drawVideoInfo(painter, infoRect, title, author, likes, views, duration);
    
    painter->restore();
}

QSize VideoDelegate::sizeHint(const QStyleOptionViewItem &option,
                              const QModelIndex &index) const
{
    Q_UNUSED(index)
    // 如果option.rect有有效宽度，使用它；否则使用默认大小
    if (option.rect.width() > 0) {
        // 保持宽高比
        int height = ITEM_HEIGHT * option.rect.width() / ITEM_WIDTH;
        return QSize(option.rect.width(), height);
    }
    return QSize(ITEM_WIDTH, ITEM_HEIGHT);
}

void VideoDelegate::drawThumbnail(QPainter *painter, const QRect &rect,
                                 const QPixmap &pixmap) const
{
    // 绘制缩略图背景
    painter->fillRect(rect, QColor(240, 240, 240));
    
    // 绘制缩略图（填充整个区域）
    if (!pixmap.isNull()) {
        QPixmap scaled = pixmap.scaled(rect.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        // 居中裁剪
        int x = (scaled.width() - rect.width()) / 2;
        int y = (scaled.height() - rect.height()) / 2;
        QRect sourceRect(x, y, rect.width(), rect.height());
        painter->drawPixmap(rect, scaled, sourceRect);
    }
    
    // 绘制圆角边框
    painter->setPen(QPen(QColor(200, 200, 200), 1));
    painter->setBrush(Qt::NoBrush);
    painter->drawRoundedRect(rect, 8, 8);
}

void VideoDelegate::drawVideoInfo(QPainter *painter, const QRect &rect,
                                 const QString &title, const QString &author,
                                 int likes, int views, int duration) const
{
    int y = rect.top();
    int lineHeight = 18;
    int spacing = 4;
    
    // 绘制标题（最多显示2行）
    painter->setPen(QPen(QColor(20, 20, 20), 1));
    QFont titleFont = painter->font();
    titleFont.setPointSize(11);
    titleFont.setBold(true);
    painter->setFont(titleFont);
    
    QFontMetrics titleMetrics(titleFont);
    QString elidedTitle = titleMetrics.elidedText(title, Qt::ElideRight, rect.width());
    painter->drawText(rect.left(), y + titleMetrics.ascent(), elidedTitle);
    y += lineHeight + spacing;
    
    // 绘制作者
    painter->setPen(QPen(QColor(100, 100, 100), 1));
    QFont authorFont = painter->font();
    authorFont.setPointSize(9);
    authorFont.setBold(false);
    painter->setFont(authorFont);
    
    QFontMetrics authorMetrics(authorFont);
    QString elidedAuthor = authorMetrics.elidedText(author, Qt::ElideRight, rect.width() - 40);
    painter->drawText(rect.left(), y + authorMetrics.ascent(), elidedAuthor);
    y += lineHeight;
    
    // 绘制统计信息
    painter->setPen(QPen(QColor(150, 150, 150), 1));
    QFont infoFont = painter->font();
    infoFont.setPointSize(8);
    painter->setFont(infoFont);
    
    QFontMetrics infoMetrics(infoFont);
    QString stats = QString("❤ %1  👁 %2").arg(formatNumber(likes), formatNumber(views));
    painter->drawText(rect.left(), y + infoMetrics.ascent(), stats);
    
    // 绘制时长（在缩略图右上角，需要在绘制缩略图时处理）
    // 这里暂时不绘制，因为网格模式下时长应该在缩略图上
}

QString VideoDelegate::formatDuration(int seconds) const
{
    int minutes = seconds / 60;
    int secs = seconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0'))
                          .arg(secs, 2, 10, QChar('0'));
}

QString VideoDelegate::formatNumber(int number) const
{
    if (number >= 10000) {
        return QString("%1万").arg(number / 10000.0, 0, 'f', 1);
    } else if (number >= 1000) {
        return QString("%1k").arg(number / 1000.0, 0, 'f', 1);
    }
    return QString::number(number);
}

