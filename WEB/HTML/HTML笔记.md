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

`<img sarc="E:\Learning Materials\Lib for Graduate_Student\web前端\HTML入门\src\car.png" width="104" height="142"/>`

1. src属性,指图像的url属性
   
|路径|描述|
|----------------|----------------------|
|`<img src="img.png">`|图片位于当前网页相同的文件夹|
|`<img src="images/img.png">`|图片位于当前文件夹的images文件夹中|
|`<img src="/images/img.png">`|位于当前站点根目录的images文件夹中|
|`<img src="../img.png">`|位于当前文件夹的上一级文件夹中|
|`<img src="https://www.ctrip.com/images/img.png">`|位于绝对文件路径|
1. alt属性是替换文本属性，用来为图像定义一串预备的可替换的文本。当浏览器无法载入图片时，浏览器将显示替代文本，而不是图片。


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
&emsp;&emsp;CSS是一种描述HTML文档样式的语言。CSS描述应该如何显示HTML元素。**CSS样式写在head内，这样浏览器只需要渲染一次，要不然放在body底，就会先渲染浏览器默认样式，然后渲染自定义样式，效率低。**

1. 外部样式表
   
&emsp;&emsp;当样式需要被应用到很多页面的时候，外部样式表将是理想的选择。
```
//外部样式
<head>
    <link rel="stylesheet" type="text/css" href="mystyle.css">
</head>
```
2. 内部样式

&emsp;&emsp;当单个文件需要特别样式时，就可以使用内部样式表。
```
<head>
    <style type="text/css">
    body{background-color:red}
    p{margin-left:20px}
    </style>
</head>
```
1. 内联样式

&emsp;&emsp;当特殊的而央视需要应用到个别元素时，就可以使用内联样式。样式属性可以包含任何CSS属性。

`<p1 style="background-color: blue;color:white">This is heading1</p1>`

【注】标签属性“离得越近权力越高”，内联>内部>外联(行内样式>外部样式和内部样式表>浏览器默认样式)

### **HTML表格**
表格由`<table>`标签定义，每个表格均有若干行(由`<tr>`标签定义)，每行被分为若干个单元格(`<td>`标签定义)。字母td指表格数据（table data）。数据单元格可以包含文本、图像、列表、段落、表单、水平线、表格等。
```
 <table border="1">
            <tr>
                <td>rol1 cell1</td>
                <td>rol1 cell2</td>
            </tr>
            <tr>
                <td>rol2 cell1</td>
                <td>rol2 cell2</td>
            </tr>
        </table>
```
### **HTML列表**
1. 无序列表
&emsp;&emsp;无序列表使用`<ul>`标签，是一个项目的列表，使用**粗体圆点**进行标记。列表项使用`<li>`标签
```
<ul>
    <li>coffee</li>
    <li>tea</li>
</ul>
```
2. 有序列表
&emsp;&emsp;有序列表使用`<ol>`标签表示，每个列表项始于`<li>`标签。使用1234...进行标记。
```
<ol>
    <li>coffee</li>
    <li>tea</li>
</ol>
```
3. 自定义列表
&emsp;&emsp;自定义列表不仅仅是一列项目，而是项目和注释的组合，使用`<dl>`标签，每个自定义列表项使用`<dt>`开始。每个自定义类表项的定义以`<dd>`开始。

### **HTML表单**
`<form>`标签定义表单，用于搜集不同类型的用户输入。表单元素指的是不同类型的input元素，使用`<input>`标签，可以根据不同的type属性实现复选框、单选按钮、提交按钮等等。
|type|描述|
|-----|-----------|
|text|定义常规文本输入|
|radio|定义单选按钮输入|
|submit|定义提交按钮|

1. form的action属性
&emsp;&emsp;action属性定义提交表单时执行的动作。向服务器提交表单的通常做法是使用提交按钮。**action属性默会被设置到当前页面。**
2. 其他属性
&emsp;&emsp;[https://www.w3school.com.cn/tags/index.asp](属性查询)

【注】将input嵌套在label标签里面，就可以点击文字实现勾选。并且可以使用label的for属性跳转至指定id的input元素。
