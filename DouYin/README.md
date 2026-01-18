# 抖音风格视频列表 - Qt6实现

这是一个使用Qt6.10和QSS实现的抖音风格视频缩略图列表，支持虚拟滚动和懒加载功能。

## 功能特性

- ✅ 精美的视频缩略图列表展示
- ✅ 虚拟滚动优化，仅加载可视区域数据
- ✅ 滚动到底部自动加载更多数据
- ✅ 缩略图缓存机制
- ✅ 抖音风格的UI设计
- ✅ 显示视频标题、作者、点赞数、播放量、时长等信息

## 技术实现

### 核心组件

1. **VideoListModel** - 自定义列表模型
   - 实现懒加载机制
   - 管理视频数据缓存
   - 支持虚拟滚动优化

2. **VideoDelegate** - 自定义绘制委托
   - 绘制视频缩略图
   - 绘制视频信息（标题、作者、统计数据）
   - 精美的UI布局

3. **MainWindow** - 主窗口
   - 管理列表视图
   - 监听滚动事件
   - 加载QSS样式表

## 编译和运行

### 使用CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
./DouyinVideoList  # Linux/Mac
# 或
DouyinVideoList.exe  # Windows
```

### 使用qmake（可选）

如果需要使用qmake，可以创建`.pro`文件：

```pro
QT += core widgets
CONFIG += c++17
TARGET = DouyinVideoList
SOURCES += main.cpp mainwindow.cpp videolistmodel.cpp videodelegate.cpp
HEADERS += mainwindow.h videolistmodel.h videodelegate.h
```

## 项目结构

```
.
├── CMakeLists.txt          # CMake构建文件
├── main.cpp                # 程序入口
├── mainwindow.h/cpp        # 主窗口类
├── videolistmodel.h/cpp    # 视频列表模型
├── videodelegate.h/cpp     # 视频项绘制委托
├── style.qss               # 样式表文件
└── README.md               # 说明文档
```

## 自定义和扩展

### 修改数据源

在`VideoListModel::generateMockData()`中，你可以：
- 从网络API加载数据
- 从数据库读取数据
- 从本地文件加载数据

### 修改缩略图加载

在`VideoListModel::loadThumbnail()`中，你可以：
- 从网络URL加载图片
- 从本地文件系统加载
- 使用异步加载机制

### 自定义样式

编辑`style.qss`文件来修改界面样式，支持：
- 颜色主题
- 字体大小
- 间距和边距
- 滚动条样式

## 性能优化

- 使用`QCache`缓存缩略图，避免重复加载
- 实现懒加载，只加载可视区域数据
- 使用`ScrollPerPixel`实现平滑滚动
- 批量加载数据，减少模型更新次数

## 注意事项

- 确保Qt6.10或更高版本已安装
- 样式表文件`style.qss`需要与可执行文件在同一目录，或使用资源文件
- 当前使用模拟数据，实际应用中需要替换为真实数据源

## 许可证

本项目仅供学习和参考使用。

