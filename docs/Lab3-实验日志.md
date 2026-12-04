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
