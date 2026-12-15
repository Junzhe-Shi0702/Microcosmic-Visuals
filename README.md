# Microcosmic Evolution

[![星鲸游过金色的行星环和钟城](images/whale.jpg)](https://junzhe-shi0702.github.io/Microcosmic-Visuals/)

> 下一颗音来了，上一颗音长出来的那截楼还在。

这是我和小龙（GPT）为 polysha & daph 的《Microcosmic Evolution》做的三维视觉实验。水面上的两颗露珠先合在一起，镜头再慢慢交给睡莲。等后半段的主奏回来，城市里原有的塔楼、齿圈和琴键开始接力。

**[读交互手记《做完之后想说的话》](https://junzhe-shi0702.github.io/Microcosmic-Visuals/)**　[去 TunerGames 听原曲](https://www.youtube.com/watch?v=pxCKG67dy_w)

在手记里可以翻看八个水下时刻，拆开六组转场，也可以关掉一个音，看看塔楼和它在水里的倒影一起少了多少。最喜欢的是钟城那一组。

| 睡莲从夜色里醒来 | 钟城里的一音 | 机械莲花 |
| --- | --- | --- |
| ![波纹切换到白天](images/masks-4319-mix.jpg) | ![从塔基上升起的楼层](images/lab-6549-played.png) | ![机械莲花绽开](images/frame-8719.jpg) |

这里提供原创视觉源码和无声示例。测试信号等间隔触发机关，运行时无需原曲。手记只在点击后加载 TunerGames 的官方 YouTube 播放器。仓库不含原声、原曲转写、官方视频和带声 MV。

在线版可直接阅读。离线时把仓库里的 `index.html`、`journal.css`、`journal.js`、`mark.svg` 和 `images` 保持在同一目录，双击 `index.html` 即可翻阅。离线版不加载播放器。

## 运行

已按 Apple Silicon Mac 编写。需要 Xcode 命令行工具、Python 3、Metal 与 Homebrew 布局下的 FFmpeg 开发库。编译脚本默认使用 /opt/homebrew/opt/ffmpeg。文件准备好后可以断网运行。无需曲目、字体文件或 Blender。

在当前目录执行下列命令，各行可以独立运行。

```zsh
zsh demo.zsh stills
zsh demo.zsh clip
zsh demo.zsh build
```

第一条在 Film/review 生成七张跨章节剧照。第二条用同样的三维程序拍摄 120 帧无声钟城片段。第三条只编译和生成自绘字标。重跑前请留意输出文件名，已有成片不会被覆盖。

## 局部重拍

运行过 build 之后，可选定帧号进行拍摄。第一帧为 0，最后一帧为 9581。所有输出都应使用新的文件名。

```zsh
./Film/build/evolution -frames 448,907,3443,4207,5524,6553,6931,8337 -w 1920 -q 2 -n 4 -shutter 0.52 -out Film/review/look
```

| 代码 | 内容 |
| --- | --- |
| Film/source/geometry.hpp | 参数化网格、实例、局部坐标和变换 |
| Film/source/overture.hpp | 开锁时序、齿条行程与字标嵌座 |
| Film/source/wordmark.py | 自绘曲名和演示版线条署名 |
| Film/source/flight.hpp | 钟城、塔楼、水面和星鲸 |
| Film/source/orchestra.inc | 用等间隔测试信号驱动机关 |
| Film/source/glide.inc | 以分镜段为单位的相机弧线 |
| Film/source/renderer.hpp | 阴影、镜面机位与曝光累积 |
| Film/source/light.metal | 材质、灯光与光学处理 |
| Film/source/masks.metal | 两个场景之间的遮罩合成 |

## 与本地完整作品的区别

手记展示原制作工程的渲染结果和实验，音乐活动只用四秒分箱的统计图表示。示例程序保留手工分镜、相机路径、几何和着色，改用每 24 帧重复的测试脉冲和固定的测试音高参数。动作与亮度会和原片略有差异。没有附上或自动获取任何音频、视频、旋律转写、原曲波形、原曲鼓谱、参考 PV 或对话记录。程序没有音频解码及合成步骤。

《Microcosmic Evolution》作曲署名为 polysha & daph，收录于《范式：起源》。本项目是独立、非官方的视觉实验，使用了 AI 编程辅助。曲名和作者信息用于说明创作对象。音乐、录音、游戏和官方素材的权利归相应权利人。此示例不提供这些内容的使用或转发授权。
