# iPod video 5.5G 研究记录

基线为 t3/coverflow-stock-motion 的 9752f6ab77，Rockbox 目标为 ipodvideo。iPod video 配置为 PP5022、320×240；Classic 6G 为 S5L8702、320×240。

## Fruit Company 分栏首页

5.5G 研究分支合并了上游 dc6c200b2a 的完整主题实现。ipodvideo 的默认 native theme 为 fruit-company。首次启动或配置未指定主题时生效；升级前已明确选用其他主题的用户，可在 Settings → Theme Settings → Native theme 中切换。原始 9752f6a 基线默认使用 Scrim。

Linux 模拟器的独立模拟盘仅添加了一首自制测试曲目 Orbit 和封面。首次启动建立曲库，随后复核了 1 张专辑、1 张封面。下图是本次模拟器窗口的实际截屏。

![iPod Video 模拟器的 Fruit Company 首页](fruit-company-linux.png)

构建包在仓库的 builds/ipod55g 目录。已经装有兼容 Rockbox 引导程序的播放器使用 firmware 包，将其中的 .rockbox 解压到设备根目录。Linux x86_64 桌面使用 linux 包，解压到独立目录后在该目录执行 ./rockboxui。它使用宿主 SDL2 的音频后端，实测 PipeWire。Linux 包带有用于重现截图的测试曲库。两种包的字体来自官方 v0.4.1-beta，stock-art.bin 与 app-icons.bin 从合并后的源码重新生成。已验证固件文件头、校验和与打包完整性，尚未做真机启动测试。

## 固件与构建

iPod_24.1.1.2 的 FamilyID / UpdaterFamilyID 是 11 / 24，目录位于 0x5000，含 rsrc、osos、aupd、hash。5.5G 对照包 iPod_25.1.3 的对应值为 6 / 25，目录位于 0x4200。参见同目录 bcm2722-coverflow.md 的显示驱动及原厂菜单核对。Classic 原厂系统与 5.5G 原厂系统需要各自的硬件模型。

用 ARM GCC 12.3.1 交叉编译时原始布局超出物理 IRAM 616 字节。本分支调整单色位图绘制函数的存放位置后成功链接。配置参数为 --target=ipodvideo --type=n --appsdir=apps-ipod。已检查 ZIP CRC、ipvd 文件头及固件校验和，尚未真机验收。早期 Scrim 测试包复用了 v0.4.1-beta 的 16 个 PBF 字体，不含 Windows 桌面工具。

## Linux 验证

原生模拟器使用 --target=ipodvideo --type=s --appsdir=apps-ipod；从构建目录启动 ./rockboxui，存储位于 simdisk/。在 Linux x86_64 上实测 iPod Video 窗口和主菜单。SDL2 需要可用的宿主音频后端；只编入 dummy 等后端会导致正常启动时音频初始化失败。使用系统 SDL2 后，模拟器报告 pipewire (active) 并列出输出设备。

qemu-ipod-classic 1c33be8 的 iPod-Video,remap=on 曾用早期 Scrim 构建的 rockbox.bin 和包含 .rockbox 的 FAT 分区启动，实测进入 320×240 主菜单。iPod-Classic 的原厂系统需要解密的 osos 和资源磁盘；本次没有验证该系统的原厂画面。

宿主 Cover Flow 回归检查（在仓库根目录运行）：

    cc -O2 -DHOST_PROBE -Iapps-ipod/screens/covers docs/podbox/ipod55g/coverflow_probe.c -o /tmp/coverflow-probe && /tmp/coverflow-probe

检查覆盖一次单步滚动的 101 个时刻，包括最终选中专辑和投影方向。真机的 I/O 延迟和动画帧率仍需单独测量。
