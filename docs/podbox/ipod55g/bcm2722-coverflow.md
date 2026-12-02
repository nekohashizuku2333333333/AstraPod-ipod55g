# iPod video 5.5G 上的 BCM2722 与 Cover Flow

## BCM2722 移植核对

检查了 snshn/rockbox-bcm2722 的唯一公开分支 master（3ad4726）。该仓库固定了 Rockbox 515a3c5、omxplayer dae98a8 和 videocoreiv 03f8725，另附 bcm2835-1.37 和两份 Broadcom 文档。随附的 2722-PB01-R 产品简介将 BCM2722 标为 VideoCore II，列出 MPEG-4 编解码能力。BCM2835 的寄存器定义和树莓派播放器不能据此用作 BCM2722 的解码接口。[上游源码](https://github.com/snshn/rockbox-bcm2722/tree/3ad47269058b26769f5c74117689b859b7be3014)

比较固定 Rockbox 版本与 AstraPod 9752f6a 的 firmware/target/arm/ipod/video/lcd-video.c 后，两者均有 BCM 地址及数据端口、局部刷屏和 YUV 显示路径。AstraPod 还有端口锁、E2 传输和复合视频输出逻辑。用旧驱动覆盖会丢失这些行为。YUV 显示入口接收已经解码的像素平面。要增加压缩视频硬解，还缺少可验证的 BCM2722 解码服务调用、码流提交、输出缓冲区管理和错误恢复接口。指定仓库没有把这些接口接入 Rockbox 的实现。

## Apple 原厂菜单

Apple 的 iPod classic 使用手册给出的路径是「音乐 → Cover Flow」。滚动点按式转盘浏览专辑，按中央键打开所选专辑的曲目，再选曲并按中央键播放。[Apple 使用手册，第 26 页](https://cdsassets.apple.com/live/6GJYWVAV/user/ma1195_ipod_classic_160gb_user_guide.pdf#page=26)

对提供的 iPod_25.1.3.ipsw 解包后，在 Firmware-25.6.3 中搜索了 Cover Flow 和 CoverFlow 的 ASCII、UTF-16LE、UTF-16BE 编码，忽略 ASCII 大小写。均未命中；同一检查能找到 ASCII 的 Music 和 Albums。这项检查无法覆盖压缩资源或以编号引用的菜单。Apple 的操作说明适用于 classic，不能据此推断 5.5G 原厂固件内有可开启的隐藏菜单。

AstraPod 在 apps-ipod/root_menu.c 注册了 album_covers_item 和 GO_TO_ALBUM_COVERS_TRACKS，屏幕切换包含从封面进入曲目以及从曲目返回的逻辑。apps-ipod/screens/covers/stock_motion.h 负责投影、滚动和翻转。原厂体验的验证应覆盖从菜单进入、滚轮快速反向、中央键进曲目、播放和 Menu 返回时的选中项。真机测试还要观察从磁盘加载封面时的帧间隔。
