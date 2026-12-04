# Qt 课程实验三：QtSQL 数据库模块与 View-Model 结构（Lab3）

Qt 应用程序开发（2026 年秋季）实验三的作业工程——一个简单的医院诊疗系统用户信息管理应用。
分支 `Lab3` 保存完整工程，以及按实验报告“实验步骤及结果”7 个要点拆分的提交日志。

## 环境

- Windows 10 / 11 64 位
- Qt 6.12.0（MinGW / MSVC 均可），需要 **Qt SQL** 模块与 QSQLITE 驱动
- CMake 3.16+ 与 Ninja / jom（或直接用 Qt Creator 打开 `Lab3/CMakeLists.txt`）

## 构建

```bash
cmake -S Lab3 -B build -G Ninja -DCMAKE_PREFIX_PATH=D:/Qt/6.12.0/mingw_64
cmake --build build
```

## 目录结构

```
.
├── Lab3/                 主工程
│   ├── CMakeLists.txt
│   ├── main.cpp          启动：装日志处理器、打开数据库、显示主窗口
│   ├── masterview.*      主框架：返回/注销 + QStackedWidget 页面容器
│   ├── loginview.*       登录页
│   ├── welcomeview.*     欢迎页（医生/科室/患者三个入口）
│   ├── patientview.*     患者列表：查询、添加、删除、修改
│   ├── patienteditview.* 患者表单：新增/修改 + 保存/取消
│   ├── doctorview.*      医生管理（选做，空表单）
│   ├── departmentview.*  科室管理（选做，空表单）
│   └── idatabase.*       数据库单例：连接、登录校验、患者 CRUD
├── database/
│   ├── schema.sql        五张表的建表语句
│   └── test.sqlite       实验用的 SQLite 数据库
└── docs/Lab3-实验日志.md   按步骤拆分的实验日志
```

## 提交与日志

实验报告“实验步骤及结果”共 7 个要点，本分支按同样顺序拆成 7 次提交，一次提交完成一个要点并追加一条日志
（目标、改动文件、关键实现、验证结果），见 [docs/Lab3-实验日志.md](docs/Lab3-实验日志.md)。

| # | 实验步骤 | 提交说明 |
|---|----------|----------|
| 1 | 设计数据库：在 Navicat 中建表 | feat: 设计实验数据库，建立用户/医生/科室/患者/操作记录五张表 |
| 2 | 设计初步 UI | feat: 用 Designer 完成七个界面表单与主窗口骨架 |
| 3 | 实现界面切换 | feat: 用 QStackedWidget 实现页面切换与返回/注销按钮状态 |
| 4 | 添加数据库支持 | feat: 引入 Qt SQL，单例封装 QSQLITE 连接并在启动时打开 |
| 5 | 实现登录控制 | feat: 用 QSqlQuery 校验用户名密码，登录成功才进入欢迎页 |
| 6 | 实现患者信息列表显示、查询、删除 | feat: QSqlTableModel 绑定患者表，支持列表、按姓名查询与删除 |
| 7 | 实现患者信息的添加和修改 | feat: QDataWidgetMapper 绑定表单，完成患者新增与修改保存 |

