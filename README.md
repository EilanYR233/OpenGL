\# OpenGL 学习笔记 — 环境搭建与说明



本仓库包含多个 OpenGL 练习项目（如 DrawHeart、Triangle），

基于 Visual Studio 2022 + GLEW + GLFW + ImGui + glm + stb\_image，纯原生 vcxproj 工程（非 CMake）。



\## 一、仓库里有什么 / 没什么



| 内容 | 是否入库 | 说明 |

|---|---|---|

| src/、res/、\*.vcxproj、\*.sln | 是 | 源码、资源、工程文件 |

| vendor/（glm / imgui / stb\_image） | 是 | 源码级库，参与编译 |

| Dependencies/\*\*/include/\*.h | 是 | 头文件（文本，体积小） |

| Dependencies/\*\*/\*.lib、\*.dll | 否 | 二进制库，换机后需手动补 |

| bin/、build/、obj/、.vs/、\*.exe、\*.pdb | 否 | 编译产物与 VS 缓存 |



所以本仓库体积很小（约几 MB）。clone 下来后必须补齐 .lib 才能编译。



\## 二、从零搭环境（新电脑，按顺序做）



\### 1. 安装工具

\- Visual Studio 2022（勾选「使用 C++ 的桌面开发」）

\- Git for Windows

\- 显卡驱动需支持 OpenGL 3.3+



\### 2. 拉取代码

&#x20;   git clone https://github.com/你的用户名/OpenGL.git

&#x20;   cd OpenGL



\### 3. 补齐二进制依赖（关键！仓库里没有 .lib）



| 库 | 版本 | 下载地址 | 需要的 .lib | 放置位置 |

|---|---|---|---|---|

| GLEW | 2.2.0 | https://glew.sourceforge.net/ | glew32s.lib（静态版） | Dependencies\\GLEW\\lib\\Release\\Win32\\ 与 ...\\x64\\ |

| GLFW | 3.4（Windows pre-compiled vc2022） | https://www.glfw.org/download | glfw3.lib | Dependencies\\GLFW\\lib-vc2022\\ |



\- Win32 / x64 两套都要有。

\- 用 GLEW 静态版（glew32s.lib + GLEW\_STATIC）则不需要 dll；若用动态版，要把 glew32.dll 放到 exe 旁边。

\- vendor（glm / imgui / stb）是源码，无需下载。



\### 4. 打开并编译

1\. 双击 DrawHeart\\DrawHeart.sln 用 VS 打开

2\. 平台选 x86（Win32），删掉多余的 x64

3\. Ctrl+Shift+B 重新生成

4\. F5 运行



\## 三、VS 工程关键配置（配置丢失时对照）



| 项 | 位置 | 值 |

|---|---|---|

| 输出目录 | 常规 | $(SolutionDir)bin\\$(Platform)\\$(Configuration)\\ |

| 中间目录 | 常规 | $(SolutionDir)build\\$(Platform)\\$(Configuration)\\ |

| 附加包含目录 | C/C++ → 常规 | Dependencies\\GLEW\\include；Dependencies\\GLFW\\include；vendor；vendor\\glm；src |

| 附加库目录 | 链接器 → 常规 | Dependencies\\GLEW\\lib\\Release\\Win32；Dependencies\\GLFW\\lib-vc2022 |

| 附加依赖项 | 链接器 → 输入 | glew32s.lib、glfw3.lib、opengl32.lib、user32.lib、gdi32.lib、shell32.lib |

| 预处理器定义 | C/C++ → 预处理器 | GLEW\_STATIC;%(PreprocessorDefinitions)  ← 锚点别删 |

| 运行库 | C/C++ → 代码生成 | Debug=/MTd，Release=/MT |

| C++ 标准 | C/C++ → 语言 | ISO C++17 |



注意：

\- glm 是纯头文件库，vendor\\glm 下不要添加任何 .cpp 到工程（否则 MSB8027）。

\- ImGui 的 imgui.cpp / imgui\_draw.cpp / imgui\_tables.cpp / imgui\_widgets.cpp 及 backends 下两个 .cpp 必须加入工程。

\- stb\_image：只能有一个 .cpp 写 #define STB\_IMAGE\_IMPLEMENTATION 再 include，多了会重复定义。



\## 四、常见坑速查



| 现象 | 原因 | 解决 |

|---|---|---|

| 无法打开 glew32s.lib / glfw3.lib | .lib 没补 | 按第二节第 3 步下载放置 |

| 找不到 glew32.dll | 用了动态版 GLEW | 拷 dll 到 bin 下对应目录，或改用静态版 |

| LNK4098 / CRT 不匹配 | 运行库设成 /MD | 改 /MTd（Debug）、/MT（Release） |

| MSB8027 重复项 | 同一 .cpp 重复添加 / 多了 x64 平台 | 删重复项，只留 Win32 |

| git add 时 Permission denied .vs\\\*.vsidx | VS 开着锁文件 | 关 VS，并确认 .gitignore 含 .vs/ |

| 资源（shader/贴图）加载失败 | 工作目录与 exe 路径不一致 | 路径相对 $(ProjectDir)，或把 res 拷到 exe 旁 |



\## 五、日常 Git 流程



&#x20;   git add .

&#x20;   git commit -m "说明这次改了什么"

&#x20;   git status --short

&#x20;   git log --oneline



推送（首次）：

&#x20;   git remote add origin https://github.com/你的用户名/OpenGL.git

&#x20;   git push -u origin main



首次 push 会弹 GCM 登录窗（VS 里「凭据帮助程序」设为 GCM），登录一次后免密。



\## 六、目录结构



&#x20;   OpenGL/

&#x20;   ├─ DrawHeart/     项目 1（src res vendor Dependencies \*.sln \*.vcxproj）

&#x20;   ├─ Triangle/      项目 2（结构同上）

&#x20;   ├─ .gitignore     全局忽略规则（根目录这份才全局生效）

&#x20;   └─ README.md      本文件



新增练习项目直接在 OpenGL 下建文件夹即可，不要在里面再 git init（会变成 submodule）。

