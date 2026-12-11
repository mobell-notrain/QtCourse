# Lab5 实验日志：多线程程序设计（多用户聊天室）

- 课程：Qt 应用程序开发（2026 年秋季）
- 实验：实验四 多线程程序设计（Lab5）
- 分支：`Lab5`
- 工程位置：`Lab5/`（ChatServer + ChatClent 两个子工程）

按实验报告“实验步骤及结果”列出的 7 个要点拆分：完成一个要点提交一次、记录一条日志，
提交顺序与要点顺序一致，每条日志对应本分支上的一次提交。

> 补录说明：实验过程中没有及时提交 Git 日志，本日志于 2026-12-11 依据最终工程与实验报告
> 按步骤拆分补录。每个提交只包含该步骤所需的代码，最后一步的代码与本地工程完全一致。

---

## 步骤 1 / 7：创建 subdirs 项目，完成界面设计

- 目标：把工程骨架和两边界面先搭好：一个 subdirs 工程、两个独立可运行的窗口。
- 改动文件：
  - `README.md`
  - `.gitignore`
  - `Lab5/ChatClent/ChatClent.pro`
  - `Lab5/ChatClent/main.cpp`
  - `Lab5/ChatClent/mainwindow.cpp`
  - `Lab5/ChatClent/mainwindow.h`
  - `Lab5/ChatClent/mainwindow.ui`
  - `Lab5/ChatServer/ChatServer.pro`
  - `Lab5/ChatServer/main.cpp`
  - `Lab5/ChatServer/mainwindow.cpp`
  - `Lab5/ChatServer/mainwindow.h`
  - `Lab5/ChatServer/mainwindow.ui`
  - `Lab5/Lab5.pro`
- 关键实现：
  - Lab5.pro：TEMPLATE = subdirs，SUBDIRS 为 ChatClent、ChatServer
  - ChatServer/mainwindow.ui：startStopButton + logEditor（QPlainTextEdit）
  - ChatClent/mainwindow.ui：stackedWidget（LoginPage/chatPage）、serverEdit、usernameEdit、roomTextEdit、sayLineEdit、userListWidget
  - 两个 mainwindow.cpp 只做 setupUi，客户端默认停在登录页
- 验证：
  - qmake + make 两个子工程分别构建通过
  - 运行后服务器窗口有按钮和日志框，客户端窗口显示登录页
- 备注：此时还没有网络代码。

## 步骤 2 / 7：实现基本的槽函数原型及辅助调试功能

- 目标：把界面上的按钮都接上槽函数，先不联网，确认交互和日志输出正常。
- 改动文件：
  - `Lab5/ChatClent/mainwindow.cpp`
  - `Lab5/ChatClent/mainwindow.h`
  - `Lab5/ChatServer/mainwindow.cpp`
  - `Lab5/ChatServer/mainwindow.h`
- 关键实现：
  - MainWindow 增加 private slots 并在 .cpp 里实现对应函数
  - 服务器按钮切换文字 + loginMessage 追加日志
  - 客户端登录/注销按钮切换 stackedWidget 页面；发送按钮本地回显
  - 发送后清空输入框并重新聚焦
- 验证：
  - 构建通过
  - 服务器点按钮能看到「启动/停止」文字变化和日志
  - 客户端点登录进入聊天页、点注销回登录页，发送按钮能把文字显示在聊天区
- 备注：这一阶段还没有 socket，发送的消息只在本地显示。

## 步骤 3 / 7：服务器端基本通讯实现

- 目标：让服务器真正监听 1967 端口、能接受客户端连接，并把收到的事件写进日志。
- 改动文件：
  - `Lab5/ChatServer/ChatServer.pro`
  - `Lab5/ChatServer/chatserver.cpp`
  - `Lab5/ChatServer/chatserver.h`
  - `Lab5/ChatServer/mainwindow.cpp`
  - `Lab5/ChatServer/mainwindow.h`
  - `Lab5/ChatServer/serverworker.cpp`
  - `Lab5/ChatServer/serverworker.h`
- 关键实现：
  - ChatServer：incomingConnection → new ServerWorker → connect(logMessage) → m_clients.append
  - ServerWorker：创建 QTcpSocket、setSocketDescriptor、readyRead 读原始数据并 emit logMessage
  - MainWindow 持有 ChatServer，启动/停止按钮调用 listen/stopServer
  - ChatServer.pro 增加 QT += network 与 chatserver/serverworker 文件
- 验证：
  - 构建通过
  - 点「启动服务器」后 netstat 能看到 0.0.0.0:1967 LISTENING
  - 用 telnet 或测试客户端连上后，日志出现「新的用户连接上了」，停止后端口释放
- 备注：这一阶段服务器只收原始字节，还不解析 JSON。

## 步骤 4 / 7：客户端基本通讯实现

- 目标：让客户端能连上服务器、发出登录消息和聊天消息，并接收服务器发回的数据。
- 改动文件：
  - `Lab5/ChatClent/ChatClent.pro`
  - `Lab5/ChatClent/chatclient.cpp`
  - `Lab5/ChatClent/chatclient.h`
  - `Lab5/ChatClent/mainwindow.cpp`
  - `Lab5/ChatClent/mainwindow.h`
- 关键实现：
  - ChatClient：构造函数建 socket 并连 connected/readyRead
  - sendMessage：组装 {type,text} 的 JSON，用 QDataStream 写出
  - onReadyRead：事务方式读包，emit messageReceived(原始字符串)
  - MainWindow：登录按钮 → connectToServer；connected → 切页并发 login；发送按钮 → sendMessage
- 验证：
  - 构建通过
  - 客户端填 127.0.0.1 登录后，服务器日志出现「新的用户连接上了」
  - 客户端发消息后，服务器日志能看到收到的原始 JSON
- 备注：此时客户端把收到的内容原样显示，服务器也还没解析 JSON。

## 步骤 5 / 7：服务器端解析 Json 数据

- 目标：服务器不再只转发字节，而是把消息解析成 JSON，按类型处理并转发给所有客户端。
- 改动文件：
  - `Lab5/ChatServer/chatserver.cpp`
  - `Lab5/ChatServer/chatserver.h`
  - `Lab5/ChatServer/serverworker.cpp`
  - `Lab5/ChatServer/serverworker.h`
- 关键实现：
  - ServerWorker：解析 JSON、emit jsonReceived、新增 sendJson/sendMessage 与 userName/setUserName
  - ChatServer：连接 jsonReceived 信号；实现 broadcast 与按 type 分发的 jsonReceived
  - message 消息补上 sender 字段，广播给所有人；login 消息记录用户名并通知其他人
  - JSON 解析失败或不是对象时直接跳过
- 验证：
  - 构建通过
  - 客户端发 Hello，服务器日志出现收到的 JSON 以及 Sending to ... 的转发记录
  - 发送非法数据（如普通文本）服务器不崩溃、不转发
- 备注：客户端这一阶段仍把收到的 JSON 原样显示。

## 步骤 6 / 7：客户端 Json 数据解析及用户列表处理

- 目标：客户端按消息类型分别处理，聊天区显示可读内容，右侧用户栏由服务器下发的完整名单驱动。
- 改动文件：
  - `Lab5/ChatClent/chatclient.cpp`
  - `Lab5/ChatClent/chatclient.h`
  - `Lab5/ChatClent/mainwindow.cpp`
  - `Lab5/ChatClent/mainwindow.h`
  - `Lab5/ChatServer/chatserver.cpp`
  - `Lab5/ChatServer/chatserver.h`
- 关键实现：
  - ChatClient：emit jsonReceived(jsonDoc.object())
  - MainWindow：新增 jsonReceived、updateUserList；message 走 messageReceived 显示 sender : text
  - 服务器：新增 broadcastUserList，登录时调用，用户名去重后广播
  - newuser 只在聊天区提示，不再直接往用户列表追加
- 验证：
  - 构建通过
  - A 登录后用户栏显示 A；B 登录后 A、B 两端都显示 A 和 B
  - A 发消息，A、B 的聊天区都显示 alice : Hello
- 备注：此时用户退出后名单还不会消失，下一步处理。

## 步骤 7 / 7：处理客户退出及多客户端用户列表问题

- 目标：客户端退出后其他人的名单要同步消失，重新登录也不能出现重复名字。
- 改动文件：
  - `Lab5/ChatClent/chatclient.cpp`
  - `Lab5/ChatClent/chatclient.h`
  - `Lab5/ChatClent/mainwindow.cpp`
  - `Lab5/ChatClent/mainwindow.h`
  - `Lab5/ChatServer/chatserver.cpp`
  - `Lab5/ChatServer/chatserver.h`
  - `Lab5/ChatServer/serverworker.cpp`
  - `Lab5/ChatServer/serverworker.h`
- 关键实现：
  - ServerWorker：connect(socket::disconnected) → onDisconnected → emit disconnectedFromClient
  - ChatServer：连接该信号；userDisconnected 移除后广播新 userlist；stopServer 清理所有 worker
  - ChatClient：新增 disconnectFromServer；注销按钮调用它并清空 userListWidget
  - 客户端处理 userdisconnected，在聊天区提示「某某离开了聊天室」
- 验证：
  - 构建通过
  - A、B 登录 → B 名单 [alice,bob]；A 注销 → B 名单 [bob]
  - A 重新登录 → [bob,alice]；反复注销/登录不再出现重复名字
  - A 关闭客户端进程 → B 的名单同步去掉 A
- 备注：用户列表由服务器全量广播，客户端只负责重建，避免增量更新带来的不一致。
