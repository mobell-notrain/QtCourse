# Lab3 实验日志：QtSQL 数据库模块与 View-Model 结构

- 课程：Qt 应用程序开发（2026 年秋季）
- 实验：实验三 QtSQL 数据库模块与 View-Model 结构的使用（Lab3）
- 分支：`Lab3`
- 工程位置：`Lab3/`，数据库：`database/`

按实验报告“实验步骤及结果”列出的 7 个要点拆分：完成一个要点提交一次、记录一条日志，
提交顺序与要点顺序一致，每条日志对应本分支上的一次提交。

> 补录说明：实验过程中没有及时提交 Git 日志，本日志于 2026-12-04 依据最终工程与实验报告
> 按步骤拆分补录。每个提交只包含该步骤所需的代码，最后一步的代码与本地工程完全一致。

---

## 步骤 1 / 7：设计数据库：在 Navicat 中建表

- 目标：先把数据层定下来：按报告的表结构在 Navicat 里建库，字段长度、主键和外键都按参考设计确定。
- 改动文件：
  - `README.md`
  - `.gitignore`
  - `database/schema.sql`
  - `database/test.sqlite`
- 关键实现：
  - 在 Navicat 中新建 SQLite 数据库 test.sqlite，建 Department、Doctor、Patient、User、History 五张表
  - User 表用于登录：ID 主键，FULLNAME 存真实姓名，USERNAME/PASSWORD 存账号密码
  - Patient 表 10 个字段；Doctor.DEPARTMENT_ID、History.USER_ID 建外键约束
  - 把 DDL 导出为 database/schema.sql，并复制一份数据库文件到 database/test.sqlite
- 验证：
  - Navicat 中 5 张表均创建成功，表结构、字段类型与外键与报告一致
  - sqlite_master 中能查到 5 条 CREATE TABLE 语句，导出到 schema.sql
- 备注：本步只涉及数据库与文档，还没有工程代码。

## 步骤 2 / 7：设计初步 UI

- 目标：把报告里的界面参考图落成七个 .ui 表单，并把主窗口的公共框架（标题栏 + 页面容器）搭起来。
- 改动文件：
  - `Lab3/.gitignore`
  - `Lab3/CMakeLists.txt`
  - `Lab3/departmentview.cpp`
  - `Lab3/departmentview.h`
  - `Lab3/departmentview.ui`
  - `Lab3/doctorview.cpp`
  - `Lab3/doctorview.h`
  - `Lab3/doctorview.ui`
  - `Lab3/loginview.cpp`
  - `Lab3/loginview.h`
  - `Lab3/loginview.ui`
  - `Lab3/main.cpp`
  - `Lab3/masterview.cpp`
  - `Lab3/masterview.h`
  - `Lab3/masterview.ui`
  - `Lab3/patienteditview.cpp`
  - `Lab3/patienteditview.h`
  - `Lab3/patienteditview.ui`
  - `Lab3/patientview.cpp`
  - `Lab3/patientview.h`
  - `Lab3/patientview.ui`
  - `Lab3/welcomeview.cpp`
  - `Lab3/welcomeview.h`
  - `Lab3/welcomeview.ui`
- 关键实现：
  - CMake 工程：Widgets 模块 + AUTOUIC/AUTOMOC，配置 C++17
  - mainwindow 框架放在 MasterView：btBack / labelTitle / btLogout + stackedWidget
  - LoginView 用 上/下/左/右 四个 spacer 把登录卡片居中，输入框最小 240×30
  - PatientView 的 tableView 预留好列，PatientEditView 用 QGridLayout 排表单
  - DoctorView / DepartmentView 只建空表单，标题分别为“医生管理”“科室管理”
- 验证：
  - cmake 配置 + 构建通过
  - 运行后窗口出现标题栏与空白页面区，七个 .ui 都能在 Designer 里正常打开
- 备注：此时各 View 只有界面，没有导航和数据库逻辑。

## 步骤 3 / 7：实现界面切换

- 目标：让程序能在登录页、欢迎页、三个管理页之间来回切换，并且顶部两个按钮的状态始终正确。
- 改动文件：
  - `Lab3/loginview.cpp`
  - `Lab3/masterview.cpp`
  - `Lab3/masterview.h`
- 关键实现：
  - MasterView 增加 goXxxView 槽与 pushWidgetToStackView / goPreviousView 两个辅助函数
  - WelcomeView 按钮 emit 对应信号，MasterView 里 connect 到各自的切换槽
  - on_stackedWidget_currentChanged 按 qobject_cast 判断当前页：登录页两个键都禁用、欢迎页只开注销、管理页只开返回
  - 排错记录：原来先按 count>1 点亮返回键，导致注销回到登录页后返回键又变可点；改成按页面类型判断后解决
- 验证：
  - 构建通过
  - 登录 → 欢迎 → 医生/科室/患者 页面可进可退；连续点返回能回到登录页
  - 登录页两个按钮禁用；欢迎页只有注销可用；管理页只有返回可用
- 备注：此步登录按钮先直接发 loginSuccess，还没有校验。

## 步骤 4 / 7：添加数据库支持

- 目标：把 Qt SQL 模块接进工程，能稳定打开 Navicat 建的 test.sqlite，并让日志可见。
- 改动文件：
  - `Lab3/CMakeLists.txt`
  - `Lab3/idatabase.cpp`
  - `Lab3/idatabase.h`
  - `Lab3/main.cpp`
- 关键实现：
  - IDatabase 单例：delete 拷贝构造与赋值，避免多连接
  - ininDatabase()：setDatabaseName(正斜杠路径) + open()，失败打印错误
  - main() 中 qputenv(QT_FORCE_STDERR_LOGGING) + qInstallMessageHandler，把日志同时写 stderr 和 app.log
  - CMake 里 find_package 与 target_link_libraries 增加 Sql，并给 MSVC 加 /utf-8
- 验证：
  - 构建通过
  - 运行后应用程序输出/ app.log 出现“数据库打开成功 … 表: Patient, User, History, Department, Doctor”
- 备注：数据库文件用绝对路径，换机器需要改；后续可以改成配置项。

## 步骤 5 / 7：实现登录控制

- 目标：把登录按钮接到数据库校验，只有用户名密码都对才允许进入系统。
- 改动文件：
  - `Lab3/idatabase.cpp`
  - `Lab3/idatabase.h`
  - `Lab3/loginview.cpp`
- 关键实现：
  - userLogin()：prepare("select username,password from user where username = :USER")，bindValue 后 exec
  - 命中行后比较密码；三种情况各打一条 qDebug，便于在 app.log 里追溯
  - LoginView::on_btSignin_clicked 调用 userLogin，loginOK 才 emit loginSuccess
  - 测试数据：User 表插入 admin / 123456 用于验证
- 验证：
  - 正确账号 admin/123456 → 进入欢迎页
  - 不存在的用户名 → 停在登录页，日志“no such user”
  - 密码错误 → 停在登录页，日志“password mismatch”
- 备注：登录失败目前只有日志，界面还没有弹窗提示，后续可以补。

## 步骤 6 / 7：实现患者信息列表显示、查询、删除

- 目标：把患者列表接到数据库，完成查询、删除三个动作，并确认删除真的写回数据库。
- 改动文件：
  - `Lab3/idatabase.cpp`
  - `Lab3/idatabase.h`
  - `Lab3/patientview.cpp`
  - `Lab3/patientview.h`
- 关键实现：
  - initPatientModel() + 共享的 patientTabModel / thePatientSelection
  - PatientView 构造里设置选择行为并绑定模型
  - on_btSearch_clicked 拼过滤器；on_btDelete_clicked 走 deleteCurrentPatient()
  - 实测：删除前 [P002,P003,P999] → 删 P999 后 [P002,P003]，退出程序直接查 sqlite 仍是 [P002,P003]
- 验证：
  - 列表显示数据库里的患者，按姓名排序
  - 搜索“李”命中 1 行，清空搜索框恢复全部
  - 删除一条后列表少一行，重新查库确认已删除
- 备注：搜索字符串未转义，输入单引号会导致 SQL 报错；删除也没有确认框。

## 步骤 7 / 7：实现患者信息的添加和修改

- 目标：完成患者的新增与修改，并让保存、取消、返回三条路径都能正确回滚或落库。
- 改动文件：
  - `Lab3/idatabase.cpp`
  - `Lab3/idatabase.h`
  - `Lab3/main.cpp`
  - `Lab3/masterview.cpp`
  - `Lab3/masterview.h`
  - `Lab3/patienteditview.cpp`
  - `Lab3/patienteditview.h`
  - `Lab3/patientview.cpp`
  - `Lab3/patientview.h`
- 关键实现：
  - IDatabase 增加 addNewPatient / submitPatientEdit / revertPatientEdit
  - PatientEditView 构造里建 mapper（父对象 this）、逐字段 addMapping，再 setCurrentIndex(行号)
  - 保存按钮 submitPatientEdit() 成功后 emit goPreviousView()；取消按钮 revertAll() 后同样返回
  - MasterView 连接 PatientEditView::goPreviousView，并在退栈时用 deleteLater 避免删掉正在发信号的页面
  - patienteditview.ui 把身高上限改 250、体重上限改 300
- 验证：
  - 新增：填 P888 → 保存 → 回列表多一行，数据库里字段完整（HEIGHT=172 正确）
  - 修改：选中 P002 改姓名 → 保存 → 数据库更新，行数不变
  - 取消：新增取消不留下空行、修改取消不改数据库
- 备注：还有待完善：性别下拉没有选项、AGE 未映射、无必填与重复 ID 校验。
