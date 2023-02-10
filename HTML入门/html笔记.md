# **HTML入门**
## **HTML结构**

&emsp;&emsp;HTML标记标签通常被称为HTML标签，通常由尖括号包围的关键词，比如<html>，且通常成对出现。

&emsp;&emsp;标签对中的第一个标签是开始标签（开放标签），第二个是结束标签（闭合标签）。

&emsp;&emsp;存在自闭合标签如`<br/>`和`<img/>`

&emsp;&emsp;大多是html标签可以拥有属性

&emsp;&emsp;HTML标签对大小写不敏感：`<P>`和`<p>`一样。大部分网站都是用大写HTML标签。W3School使用的是小写标签。

```
<!DOCTYPE html> 声明为HTML5文档
<html>元素是html页面的根元素
<head>元素包含了文档的元(meta)数据，如<meat charset="utf-8">定义网页编码格式为utf-8
<title>元素描述了文档的标题，浏览器的标签名
<body>元素包含了可见的页面内容
<h1>定义标题
<p>定义定义正文
<!--内容-->注释内容
```
### **HTML标题**
&emsp;&emsp;标题通过`<h1>~<h6>`等标签进行定义，`<h1>`定义最大标题，且只能有一个。

### **HTML段落**
&emsp;&emsp;段落通过`<p>`标签定义，如果希望不产生一个新段落的情况下进行换行，可以使用空标签。
```
//类似于word中的一级标题，二级标题...
<p1>This is heading1</p1>
<p2>This is heading2</p2>
<p3>This is heading3</p3>
//不产生新段落
<p>This is<br /> a para <br /></p>
//
```
### **HTML超链接**
&emsp;&emsp;链接通过`<a>`标签进行定义

```
<a href = "https://www.ctrip.com">携程旅行网</a>
href(hypertext reference)
```
1. target属性

&emsp;&emsp;使用target属性可以定义被链接的文档在何处显示。
```
//下面这行会在新窗口打开文档
<a href="http://www.ctrip.com" target="_blank">携程旅游网</a>
```
|值|描述|
|----|---------------------|
|_blank|在新窗口中打开被链接的文档|
|_self|默认。在相同框架中打开被链接文档|
|_parent|在父框架集中打开被链接的文档|
|_top|在整个窗口中打开被链接文档|
|framname|在指定的框架中打开被链接文档|

2. id属性
&emsp;&emsp;id属性规定锚的名称，可以使用id属性创建HTML页面中的书签。使用id时，可以创建直接跳转至该锚的链接。使用者无需滚动页面寻找。

```
<a href="#p1">段落</a>
<p id="p1">This is heading3</p>
```

### **HTML图片**
&emsp;&emsp;通过`<img>`标签进行定义。
<img sarc="E:\Learning Materials\Lib for Graduate_Student\web前端\HTML入门\src\car.png" width="104" height="142"/>

### **`<br />`空标签**
&emsp;&emsp;可以用来换行

### **HTML的嵌套**
&emsp;&emsp;大多是html元素是可以嵌套的，thml文档由嵌套的html元素构成

### **空HTML元素**
&emsp;&emsp;没有内容的html元素被称为空元素。空元素是在开始标签中关闭的。在XHTML、XML以及未来的HTML中所有元素都必须是关闭的。

### **HTML元素属性**
&emsp;&emsp;元素属性一般在开始标签中，以键值对表。使用小写属性，属性始终用引号包围，通常使用双引号.
[https://www.w3school.com.cn/tags/index.asp](HTML参考手册)

#### **style属性**
&emsp;&emsp;style属性可以分为内部样式、内联样式、外联样式。

1. 内联样式是在元素标签内添加元素属性
2. 内部样式是直接使用style标签
3. 外联样式是使用独立的样式表（CSS文件）进行定义

### **HTML水平线**
&emsp;&emsp;使用闭合标签`<hr/>`

### **`<pre>`标签**
&emsp;&emsp;`<pre></pre>`标签严格按照输入格式展示，可以展示换行，但不论写多少空格只能显示一个空格。

## **HTML CSS**
&emsp;&emsp;CSS是一种描述HTML文档样式的语言。CSS描述应该如何显示HTML元素。
1. 外部样式表
   
&emsp;&emsp;当样式需要被应用到很多页面的时候，外部样式表将是理想的选择。
```
//外部样式
<head>
    <link rel="stylesheet" type="text/css" href="mystyle.css">
</head>
```
1. 内部样式

&emsp;&emsp;当单个文件需要特别样式时，就可以使用内部样式表。会改变整个页面的样式。
```
<head>
    <style type="text/css">
    body{background-color:red}
    p{margin-left:20px}
    </style>
</head>
```
3. 内联样式

&emsp;&emsp;当特殊的而央视需要应用到个别元素时，就可以使用内联样式。样式属性可以包含任何CSS属性。

【注】标签属性“离得越近权力越高”，内联>内部>外联

