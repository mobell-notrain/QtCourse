-- 实验三数据库结构（SQLite）
-- 与 database/test.sqlite 中实际建表语句一致

CREATE TABLE Department (
    ID   TEXT PRIMARY KEY NOT NULL,          -- 科室编号
    NAME TEXT NOT NULL                       -- 科室名称，如 '内科'
);

CREATE TABLE "User" (
    ID       TEXT PRIMARY KEY NOT NULL,      -- 用户编号
    FULLNAME TEXT,                           -- 真实姓名，如 '管理员'
    USERNAME TEXT,                           -- 登录账号，如 'admin'
    PASSWORD TEXT                            -- 登录密码
);

CREATE TABLE Doctor (
    ID            TEXT PRIMARY KEY NOT NULL, -- 医生编号
    EMPLOYEENO    TEXT NOT NULL,             -- 员工编号
    NAME          TEXT NOT NULL,             -- 医生姓名
    DEPARTMENT_ID TEXT NOT NULL,             -- 所属科室 -> Department.ID
    CONSTRAINT FK_Doctor_Department FOREIGN KEY (DEPARTMENT_ID)
        REFERENCES Department (ID)
);

CREATE TABLE Patient (
    ID               TEXT(32) PRIMARY KEY NOT NULL,  -- 患者编号
    ID_CARD          TEXT(20),                       -- 身份证号
    NAME             TEXT,                           -- 姓名
    SEX              INTEGER,                        -- 性别 0 男 / 1 女
    DOB              TEXT,                           -- 出生日期 '2000-01-01'
    HEIGHT           REAL,                           -- 身高
    WEIGHT           REAL,                           -- 体重
    MOBILEPHONE      TEXT,                           -- 手机号
    AGE              INTEGER,                        -- 年龄
    CREATEDTIMESTAMP TEXT                            -- 记录创建时间
);

CREATE TABLE History (
    ID        TEXT PRIMARY KEY NOT NULL,     -- 记录编号
    USER_ID   TEXT,                          -- 操作人 -> User.ID
    EVENT     TEXT,                          -- 操作事件，如 '登录系统'
    TIMESTAMP TEXT,                          -- 操作时间
    CONSTRAINT FK_History_User FOREIGN KEY (USER_ID)
        REFERENCES "User" (ID)
);
