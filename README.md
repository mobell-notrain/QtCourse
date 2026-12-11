# Qt 课程实验四：多线程程序设计（Lab5）

Qt 应用程序开发（2026 年秋季）实验四的作业工程——基于客户机/服务器模型的多用户聊天室。
分支 `Lab5` 保存完整工程，以及按实验报告“实验步骤及结果”7 个要点拆分的提交日志。

## 环境

- Windows 10 / 11 64 位
- Qt 6.12.0（MinGW / MSVC 均可），需要 **Qt Network** 模块（QTcpServer / QTcpSocket）
- qmake（或直接用 Qt Creator 打开 `Lab5/Lab5.pro`）

## 构建

```bash
qmake Lab5.pro
mingw32-make        # 会同时构建 ChatServer 和 ChatClent
```

两个程序分别启动：先开 `ChatServer` 点“启动服务器”（监听 0.0.0.0:1967），再开多个 `ChatClent` 连 `127.0.0.1` 登录。

## 目录结构

```
.
├── Lab5.pro              subdirs 工程
├── ChatServer/           服务器
│   ├── ChatServer.pro
│   ├── mainwindow.*      启动/停止按钮 + 日志框
│   ├── chatserver.*      QTcpServer 子类：接受连接、广播、用户列表
│   └── serverworker.*    每个客户端连接的收发与 JSON 解析
└── ChatClent/            客户端
    ├── ChatClent.pro
    ├── mainwindow.*      登录页 / 聊天页 / 用户列表
    └── chatclient.*      QTcpSocket 封装：连接、发送、接收解析
```

## 提交与日志

实验报告“实验步骤及结果”共 7 个要点，本分支按同样顺序拆成 7 次提交，一次提交完成一个要点并追加一条日志，
见 [docs/Lab5-实验日志.md](docs/Lab5-实验日志.md)。

| # | 实验步骤 | 提交说明 |
|---|----------|----------|
| 1 | 创建 subdirs 项目，完成界面设计 | feat: 用 subdirs 组织服务器与客户端工程，完成两边界面 |
| 2 | 实现基本的槽函数原型及辅助调试功能 | feat: 补齐界面槽函数与日志输出，先做无网络的交互演示 |
| 3 | 服务器端基本通讯实现 | feat: ChatServer 监听 1967，接受连接并记录到日志 |
| 4 | 客户端基本通讯实现 | feat: ChatClient 连接服务器并收发消息，完成最基本的客户端通讯 |
| 5 | 服务器端解析 Json 数据 | feat: 服务器解析 JSON，按 type 分发并广播消息 |
| 6 | 客户端 Json 数据解析及用户列表处理 | feat: 客户端解析 JSON，按 type 显示消息并维护用户列表 |
| 7 | 处理客户退出及多客户端用户列表问题 | feat: 处理客户端断开，退出后同步刷新用户列表 |

