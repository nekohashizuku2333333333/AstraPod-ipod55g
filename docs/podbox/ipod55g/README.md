# iPod video 5.5G 研究记录

基线为 t3/coverflow-stock-motion 的 9752f6ab77，Rockbox 目标为 ipodvideo。iPod video 配置为 PP5022、320×240；Classic 6G 为 S5L8702、320×240。

## 界面和宣传图

本分支 apps-ipod/default-config.cfg 和 settings/settings_list.c 都以 scrim 初始化 native theme。已有 config.cfg 中缺少该项时仍会采用注册的默认值。原生主题选择器列出 Scrim、Light、Classic、Plastic。Classic 提供原厂风格的状态栏、选择条及播放布局。设置路径是 Settings → Theme Settings → Native theme → Classic。若离线修改配置，先退出模拟器，再把 simdisk/.rockbox/config.cfg 中的 native theme 设为 classic。

master 的 dc6c200b2a 版 README 展示的原厂分栏主菜单属于 Fruit Company 系列。这个研究分支的选择器没有 Fruit Company 和 Ultra。分支名 stock-motion 描述的是封面运动，不会改变首次启动的系统主题。比较宣传画面时应记录源码提交、活动主题和测试页面。

## 固件与构建

iPod_24.1.1.2 的 FamilyID / UpdaterFamilyID 是 11 / 24，目录位于 0x5000，含 rsrc、osos、aupd、hash。5.5G 对照包 iPod_25.1.3 的对应值为 6 / 25，目录位于 0x4200。参见同目录 bcm2722-coverflow.md 的显示驱动及原厂菜单核对。Classic 原厂系统与 5.5G 原厂系统需要各自的硬件模型。

用 ARM GCC 12.3.1 交叉编译时原始布局超出物理 IRAM 616 字节。本分支调整单色位图绘制函数的存放位置后成功链接。配置参数为 --target=ipodvideo --type=n --appsdir=apps-ipod。已检查 ZIP CRC、ipvd 文件头及固件校验和，尚未真机验收。测试包复用了 v0.4.1-beta 的 16 个 PBF 字体，不含 Windows 桌面工具。

## Linux 验证

原生模拟器使用 --target=ipodvideo --type=s --appsdir=apps-ipod；从构建目录启动 ./rockboxui，存储位于 simdisk/。在 Linux x86_64 上实测 iPod Video 窗口和主菜单。SDL2 需要可用的宿主音频后端；只编入 dummy 等后端会导致正常启动时音频初始化失败。使用系统 SDL2 后，模拟器报告 pipewire (active) 并列出输出设备。

qemu-ipod-classic 1c33be8 的 iPod-Video,remap=on 可以用本次 rockbox.bin 和包含 .rockbox 的 FAT 分区启动，实测进入 320×240 主菜单。iPod-Classic 的原厂系统需要解密的 osos 和资源磁盘；本次没有验证该系统的原厂画面。

宿主 Cover Flow 回归检查（在仓库根目录运行）：

    cc -O2 -DHOST_PROBE -Iapps-ipod/screens/covers docs/podbox/ipod55g/coverflow_probe.c -o /tmp/coverflow-probe && /tmp/coverflow-probe

检查覆盖一次单步滚动的 101 个时刻，包括最终选中专辑和投影方向。真机的 I/O 延迟和动画帧率仍需单独测量。
