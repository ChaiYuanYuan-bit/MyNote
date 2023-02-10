## 基础知识
DB(Database)：数据库，保存一组有组织的数据的容器
DBMS(Database Management System):MySQL、Oracle、DB2、SqlServer等。
SQL(Structer Query Language)：不是特定数据库供应商专有的语言、几乎所有DBMS都支持SQL。

### **mysql语法**
1）不区分大小写

2）每条命令最好用分号结尾

3）每条命令根据需要可以进行缩进或换行

4）注释，编译器会自动忽视：单行注释#  多行注释/**/


## MySQL登录
方式一：通过mysql自带的客户端，只限root用户

方式二：通过windows自带的客户端

```
mysql -h(主机名) -P(端口号) -u(用户名) -p(密码)
若是连接本机，可以省略掉前两个参数
```
## 常用语句
```
show databases; //查看当前所有的数据库
use + (数据库名称);//打开指定的库
show tables;//查看当前库的所有表
show tables from + (表名称);//查看指定库的所有表
create table 表名（ 列明 类型, 列名 类型，···）
desc + (表的名称);//查看表的结构
select * from + (表名称);//查看表内具体数据
select version;//查看服务器版本
```

## DQL(Data Query Language)语言
### 查询列
```
select 查询列表 from 表名;

i.  查询列表：可以是表中的字段、常量值、表达式、函数
ii. 查询的结果是一个虚拟的表格

1. 查询表中的单个字段
select 字段 from 表名;

2. 查询表中的多个字段
select 字段1,字段2,字段3 from 表名;

3.查询表中的所有字段
select * from 表名;

4.查询常量值
select 常量值;
如  select 100;
    select `john`;

5.查询函数
如：select version();
【注】：使用着重号何以表示所输入的是字段还是关键词如：`name`是字段，而name可能是关键词。

```
## **条件查询**

1. 检索不同的行

使用DISTINCT关键字select distinct 字段 from products;不能部分使用distincet关键字，如果给出SELECT DISTINCT vend_id, prod_price，除非指定的两个列都不同，否则所有行都将被检索出来。如
info:
<style>
.center 
{
  width: auto;
  display: table;
  margin-left: auto;
  margin-right: auto;
}
</style>

<div class="center">

|name |address|
|:-------:|:-------:|
|    张三 |   广东|
|   张三   | 广东|
|   张三  |  广西|
|    张三  |  河南|
</div>

```
sealect distinct name,adress from info;
```
&emsp;&emsp;得到：

<div class="center">

|name |address|
|:-------:|:-------:|
|张三 |    广东|
|    张三  |  广西|
|    张三   | 河南|

</div>
1. 限制结果

使用limit关键字只返回第一行或前几行。
```
//可指定要检索的行数
select 字段 from 表名 limit 行数;

//指定要检索的开始行和行数
select 字段 from 表名 limit 开始行数，行数;
```
&emsp;&emsp;【注】第一行是行0，所以limit 1,1是展示第二行

&emsp;&emsp;【注】行数不够时，mysql将只返回能返回的那么多行

3. 使用完全限定的表名
```
select 表名.字段 from 表名;
相当于
select 字段 from 表名;
```

### **排序查询**
SQL语句由子句构成，有些子句时必须的，如select语句的from子句。

用order by关键字有序的用select语句检索出数据。

1. 按单个列排序
```
select 字段 from 表名 order by 字段;

//first_name列以字母顺序排序，默认为A-Z。
select first_name from employes order by first_name;
```
2. 按多个列排序
经常需要按不止一个列进行数据排序。例如，如果要显示雇员清单，可能希望按姓和名排序（首先按姓排序，然后在每个姓中再按名排序）。如果多个雇员具有相同的姓，这样做很有用。
```
//检索3个列，并按其中两个列对结果进行排序，首先按价格，然后按名称排序。
select 字段1, 字段2,字段3 from 表名 order by 字段2,字段3;
```
&emsp;&emsp;【注】如果字段2中的所有值是唯一的，则不会按字段3排序

3. 按指定排序方向
order by子句默认以升序排序，但可以使用desc关键字实现降序排序。
```
select 字段 from 表名 order by 字段 desc;
```
与之相反，使用asc(ascending)关键字可以按升序。（一般默认就是asc）

4. 结合order by 和limit 
使用这样的组合可以找出一个列最高和最低的值
```
//如找最大值
select prod_price rom products order by desc limit 1;
```
【注】使用order by必须在from子句之后，limitt则必须在order by子句之后，注意子句的次序。

### **过滤数据**
只检索所需数据需要制定搜索条件，搜索条件也称为过滤条件。

**使用where子句**
```
select 字段 from 表名 where 字段 = __; 
例：
select prod_name, prod_price from products where prod_price = 2.5
```
【注】同时使用order by和where子句时，order by子句应该在where子句后面，否则产生错误。


<div class="center">
<p align="center"><font face="黑体" size=2.>表 where子句操作符</font></p>


|&emsp;&emsp;操作符&emsp;&emsp;|&emsp;&emsp;说明&emsp;&emsp;|
|:-------:|:-------:|
|=|等于|
|<>|不等于|
|<|小于|
|>|大于|
|<=|小于等于|
|>=|大于等于|
|beteen|在指定的两个值之间|

</div>

```
//检查单个值
SELECT prod_name,prod_price FROM products WHERE prod_name='fuses';

//检查不匹配值
SELECT prod_name,prod_price FROM products WHERE prod_price!=1000;

//检查范围值
SELECT prod_name,prod_price FROM products WHERE prod_price BETTEN 1000 AND 3000;

//空值检查
SELECT prod_name,prod_price FROM products WHERE prod_price IS NULL;
```
### **数据过滤**
WHERE子句与AND子或OR子句结合使用可以实现更强的过滤控制。
1. AND 操作符
```
SELECT 字段 FROM 表名 WHERE 条件1 AND 条件2
例：
SELECT prod_id, prod_price, prod_name FROM WHERE vend_id = 1003 AND prod_price <= 10;
```
2. OR 操作符
```
SELECT 字段 FROM 表名 WHERE 条件1 OR 条件2;
```
3. 计算次序
   
MySQL中AND的优先级高于OR，所以可以使用圆括号明确分组相应的操作符。
```
如：
SELECT prod_name, prod_price FROM products WHERE (vend_id=1002 OR vend_id=1003) AND prod_price>=10;

```
4. IN 操作符
   
IN操作符用来指定条件范围，范围中的每个条件都可以进行匹配。IN取合法值的由逗号分隔的清单，全都括在圆括号中。
```
SELECT 字段1, 字段2 FROM 表名 WHERE 字段 IN (条件1，条件2，条件3...);
如：
SELECT prod_name,prod_price FROM products WHERE vend_id IN (1002,1003,1004);
```
【注】IN和OR的功能相同，但IN具有如下优点：

&emsp;&emsp;(1) 在使用长的合法选项清单时，IN操作符的语法更清楚且直观。
&emsp;&emsp;(2) 在使用IN时，计算的次序更容易管理。
&emsp;&emsp;(3) IN操作符一般比OR操作符清单执行更快。
&emsp;&emsp;(4)IN的**最大优点**时可以包含其他SELECT语句，是的能够更动态地建立WHERE子句。

5. NOT 操作符

NOT否定跟他之后的条件。
```
如：
//找出锁头vend_id不等于1002，1003，1004的列。
SELECT prod_name,prod_price FROM products WHERE vend_id  NOT IN (1002,1003,1004);
```
### 分组函数
### 分组查询
### 连接查询
### 子查询
### 分页查询
### union联合查询

## DML(Data Manipulation Language)语言
### 插入语句
### 修改语句
### 删除语句

### DDL(Data Define Language)语言
### 库和表的管理
### 常见数据类型介绍
### 常见约束

## TCL(Trunsaction Control Language)
### 事务和事务的处理