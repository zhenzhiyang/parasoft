                    Parasoft C/C++test Professional 2023.2
                   ========================================
                    
                             2023 年  12 月 08 日


引言
=============
Parasoft C/C++test 是 C/C++ 语言开发人员在代码分析，
自动化单元测试和模块测试、覆盖率分析、以及回归测试的一个
完整工具包 - 运行在桌面上领先的 IDE 插件和批处理过程中。

针对 Eclipse 的 C/C++test 直接提供以下完整的功能
Eclipse IDE (https://www.eclipse.org)、Wind River Workbench
(https://www.windriver.com)、Texas Instruments Code Composer Studio IDE
(https://www.ti.com)、ARM Development Studio 5 IDE (https://www.arm.com/ds5)、
QNX Software Development Platform (https://blackberry.qnx.com)。

有关系统需求和支持的环境的更多信息，请参阅 C/C++test 专业版用户指南。


1. 安装过程
========================
为了安装 C++test 独立版本:

1) 将安装包中的内容提取到所需位置。
      将创建 'cpptest' 目录（<INSTALL_DIR>）。
      注意: 在 Windows 上，如果到提取位置的路径超过 98 个字符，
      则某些解压缩实用程序可能会阻止提取分发软件包的内容。
2) (可选) 将 <INSTALL_DIR> 和 <INSTALL_DIR>/bin 添加到 PATH，
       以便于访问 C/C++test 的可执行文件和实用程序。
 
要启动  C/C++test GUI, 请运行 <INSTALL_DIR>/cpptest。
要在命令行模式下使用 C/C++test，请使用 <INSTALL_DIR>/cpptestcli。

要卸载 C/C++test，请关闭 Eclipse 并从磁盘上删除 <INSTALL_DIR>。

      
2. 常规配置
=========================
C/C++test 应该在运行分析之前被配置。从 Eclipse 菜单中选择
"Parasoft->首选项"，在 "许可证" 子页面上配置许可证明细。
要获取一个许可证密钥，请从 "本地许可证" 字段中复制机器码 (Machine ID)
并通过电子邮件联系您的 Parasoft 联系人。


3. 支持
===========
您可以通过发送技术问题的电子邮件 (email) 到 cpptest-support@parasoft.com (中国技术支持)
联系 Parasoft C/C++test 技术支持。


4. 帮助文档
================
完整的用户帮助文档可以在线使用 https://docs.parasoft.com/display/CPPTESTPROEC20232。
这个指南的 PDF 版本位于 <INSTALL_DIR>/manuals。


5. 第三方致谢
===============================
有关第三方致谢、版权和许可证的信息，请参阅
https://docs.parasoft.com/display/CPPTESTPROEC20232/Third-Party+Acknowledgements
或位于 "<INSTALL_DIR>/manuals" 中的 C/C++test 用户指南中的 "第三方致谢" 一章。
